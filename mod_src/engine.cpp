#include "engine.h"
#include "log.h"
#include <cmath>
#include <cstdio>
#include <cstring>

namespace Mod {

Config g_Cfg;
VehicleStatus g_Status;

// Verified RVAs for prototype2engine.dll (ImageBase 0x10000000, Timestamp 0x4F871222)
static constexpr uintptr_t kRVA_GOM                    = 0x00FAC92C;
static constexpr uintptr_t kRVA_PlayerGOH              = 0x00F911D0;
static constexpr uintptr_t kRVA_AIManager              = 0x00F786E0;
static constexpr uintptr_t kRVA_AmbientManager         = 0x00F7A280;
static constexpr uintptr_t kRVA_CameraManager          = 0x00FB09D0;
static constexpr uintptr_t kRVA_FEHudRoot              = 0x00F8A548;
static constexpr uintptr_t kRVA_HideHudByte            = 0x00FCB55C;

// Behaviour RTTI vtable RVAs
static constexpr uintptr_t kRVA_VT_Vehicle             = 0x00BBED14;
static constexpr uintptr_t kRVA_VT_VehicleAmbient      = 0x00BBEF2C;
static constexpr uintptr_t kRVA_VT_CarPhysics          = 0x00C7AFD4;
static constexpr uintptr_t kRVA_VT_TankMovement        = 0x00BBD964;
static constexpr uintptr_t kRVA_VT_TankSolver          = 0x00BE1DE0;
static constexpr uintptr_t kRVA_VT_DrivableHealth      = 0x00BC3AB8;
static constexpr uintptr_t kRVA_VT_Health              = 0x00BC3B04;
static constexpr uintptr_t kRVA_VT_ProtoHealth         = 0x00BC3C5C;

static constexpr uintptr_t kRVA_VT_Ped                 = 0x00BBEA84;
static constexpr uintptr_t kRVA_VT_InfectedPed         = 0x00BBE784;
static constexpr uintptr_t kRVA_VT_SoldierPed          = 0x00BBEB4C;
static constexpr uintptr_t kRVA_VT_CharInfPed          = 0x00BBE834;
static constexpr uintptr_t kRVA_VT_CharSoldierPed      = 0x00BBEC04;
static constexpr uintptr_t kRVA_VT_AmbientPkgUse       = 0x00BC2318;
static constexpr uintptr_t kRVA_VT_RandomAmbPkgUse     = 0x00BC2348;

static constexpr uintptr_t kRVA_VT_JumpAction          = 0x00BC6BE4; // slot 8 = 0x35C1B0

// Function RVAs
static constexpr uintptr_t kRVA_SendMessage            = 0x00699610;
static constexpr uintptr_t kRVA_P3DCam_SetHFOV         = 0x0085ECA0;
static constexpr uintptr_t kRVA_P3DCam_SetVFOV         = 0x0085ED30;
static constexpr uintptr_t kRVA_TOD_Register           = 0x000E9D90; // captures TimeOfDayManager*

static constexpr uintptr_t kRVA_go_SetHealth           = 0x006FC400;
static constexpr uintptr_t kRVA_go_GetHealth           = 0x006FC5B0;
static constexpr uintptr_t kRVA_go_GetMaxHealth        = 0x006FC6F0;
static constexpr uintptr_t kRVA_go_SetDamageable       = 0x006FCA00;
static constexpr uintptr_t kRVA_go_SetDamageScale      = 0x006FC8D0;
static constexpr uintptr_t kRVA_go_GetVelocity         = 0x006FCA90;
static constexpr uintptr_t kRVA_go_SetVisibility       = 0x00549570;
static constexpr uintptr_t kRVA_go_SetHiddenByTank     = 0x00548FF0;
static constexpr uintptr_t kRVA_go_IsFactionMilitary   = 0x00547190;
static constexpr uintptr_t kRVA_go_DeleteObject        = 0x00549FF0;
static constexpr uintptr_t kRVA_go_SetNoPushback       = 0x00323360;
static constexpr uintptr_t kRVA_go_SlowMotion          = 0x0045FF70;
static constexpr uintptr_t kRVA_go_SetTimeScale        = 0x0054C980;

static constexpr uintptr_t kRVA_phys_SetLinVel         = 0x006FD440;
static constexpr uintptr_t kRVA_phys_SetAngVel         = 0x006FD4F0;
static constexpr uintptr_t kRVA_phys_EnablePhysics     = 0x006FD260;
static constexpr uintptr_t kRVA_phys_SetKeyframed      = 0x006FD370;

static constexpr uintptr_t kRVA_ai_EnableStrikeTeams   = 0x005309F0;
static constexpr uintptr_t kRVA_ai_SetStrikeTeamsAvail = 0x00530A30;
static constexpr uintptr_t kRVA_ai_SetAutoSpawnStrike  = 0x00530510;
static constexpr uintptr_t kRVA_ai_ClearStrikeTeams    = 0x00530A20;
static constexpr uintptr_t kRVA_ai_SetPlayerInvisible  = 0x00538EA0;
static constexpr uintptr_t kRVA_ai_SetHostileMilitary  = 0x005359B0;
static constexpr uintptr_t kRVA_ai_SetAllyMilitary     = 0x00535A90;
static constexpr uintptr_t kRVA_ai_SetCharAIEnabled    = 0x00535260;
static constexpr uintptr_t kRVA_ai_VehiclePowerOn      = 0x00534AA0;
static constexpr uintptr_t kRVA_ai_LockOutTankMove     = 0x00539250;
static constexpr uintptr_t kRVA_ai_FindGroundHeight    = 0x00531040;

static constexpr uintptr_t kRVA_amb_SetMaxMovingVeh    = 0x00270EF0;
static constexpr uintptr_t kRVA_amb_SetMinPeds         = 0x002A9020;
static constexpr uintptr_t kRVA_amb_SetMaxChars        = 0x007A4270;
static constexpr uintptr_t kRVA_amb_Pause              = 0x0018AC10;
static constexpr uintptr_t kRVA_amb_EnablePedSub       = 0x00517D80; // __thiscall (ambMgr + 0x98, bool)
static constexpr uintptr_t kRVA_amb_DespawnPeds        = 0x0013E6B0; // __thiscall (ambMgr + 0x98, int)
static constexpr uintptr_t kRVA_amb_ReducePedPop       = 0x000F00E0; // __thiscall (ambMgr + 0x98, float, float)
static constexpr uintptr_t kRVA_amb_EnableVehSub       = 0x00311A70; // __thiscall (ambMgr + 0x470, bool)

static constexpr uintptr_t kRVA_GetCamCtrl             = 0x006BD010;
static constexpr uintptr_t kRVA_fe_ShowHUD             = 0x0013AE40;
static constexpr uintptr_t kRVA_tod_ExposureScaler     = 0x001B72D0;
static constexpr uintptr_t kRVA_tod_SetTimeOfDay       = 0x00427F90;
static constexpr uintptr_t kRVA_tod_EnableUpdate       = 0x004A5410;

static constexpr uint32_t kInvalidGOH     = 0x0000FFFF;
static constexpr uint32_t kMsgCatHealth   = 0x00400000;
static constexpr uint16_t kMsgSetHealth   = 0x0000;
static constexpr uint16_t kMsgApplyDamage = 0x000C;
static constexpr float    kDegToRad       = 0.017453292519943295f;

struct GOMSlot {
    void* obj;
    uint16_t gen;
    uint16_t flags;
};

struct GOMTable {
    GOMSlot* begin;
    GOMSlot* cur;
    GOMSlot* end;
};

// Function pointer typedefs
using FnSendMessage        = int(__thiscall*)(void* obj, void* msg);
using FnJumpActionUpdate   = bool(__thiscall*)(void* action, void* a1, void* a2);
using FnP3DCamSetFOV       = void(__thiscall*)(void* p3dCam, float fovRad);
using FnTodRegister        = void(__thiscall*)(void* todMgr);
using FnSetHealth          = void(__cdecl*)(uint32_t goh, float hp);
using FnGetHealth          = float(__cdecl*)(uint32_t goh);
using FnGetMaxHealth       = float(__cdecl*)(uint32_t goh);
using FnSetDamageable      = void(__cdecl*)(uint32_t goh, bool damageable);
using FnSetDamageScale     = void(__cdecl*)(uint32_t goh, float scale);
using FnGetVec3            = void(__cdecl*)(float* out3, uint32_t goh);
using FnSetVisibility      = void(__cdecl*)(uint32_t goh, bool visible, bool recurse);
using FnSetHiddenByTank    = void(__cdecl*)(bool hidden);
using FnIsBoolGOH          = bool(__cdecl*)(uint32_t goh);
using FnDeleteObject       = void(__cdecl*)(uint32_t goh);
using FnSetBoolGOH         = void(__cdecl*)(uint32_t goh, bool val);
using FnSetFloatGOH        = void(__cdecl*)(uint32_t goh, float val);
using FnSetPhysVec         = void(__cdecl*)(uint32_t goh, float x, float y, float z, int flag);
using FnSetGlobalBool      = void(__cdecl*)(bool val);
using FnVoid               = void(__cdecl*)();
using FnSlowMotion         = float(__cdecl*)(float scale);
using FnFindGroundHeight   = float(__cdecl*)(float* pos3, float maxDrop);
using FnAmbSetInt          = void(__thiscall*)(void* mgr, int val);
using FnAmbSetBool         = void(__thiscall*)(void* mgr, bool val);
using FnAmbReducePop       = bool(__thiscall*)(void* sub, float a, float b);
using FnGetCamCtrl         = void*(__thiscall*)(void* camMgr, int slot, int sub);
using FnFeShowHUD          = void(__thiscall*)(void* hudObj, bool visible, uint32_t mask);
using FnTodSetFloat        = void(__thiscall*)(void* todMgr, float val);
using FnTodSetBool         = void(__thiscall*)(void* todMgr, bool val);

static uintptr_t g_base = 0;

// Hook state
static FnSendMessage      g_origSendMessage = nullptr;
static uint8_t*           g_sendMsgTarget = nullptr;
static uint8_t            g_sendMsgOrigBytes[5] = {};
static uint8_t*           g_sendMsgTrampoline = nullptr;

static FnJumpActionUpdate g_origJumpActionUpdate = nullptr;
static void**             g_jumpVtSlot = nullptr;
static bool               g_loggedFirstJump = false;

static FnP3DCamSetFOV     g_origP3DCamSetHFOV = nullptr;
static uint8_t*           g_hfovTarget = nullptr;
static uint8_t            g_hfovOrigBytes[6] = {};
static uint8_t*           g_hfovTrampoline = nullptr;

static FnP3DCamSetFOV     g_origP3DCamSetVFOV = nullptr;
static uint8_t*           g_vfovTarget = nullptr;
static uint8_t            g_vfovOrigBytes[6] = {};
static uint8_t*           g_vfovTrampoline = nullptr;

static FnTodRegister      g_origTodRegister = nullptr;
static uint8_t*           g_todRegTarget = nullptr;
static uint8_t            g_todRegOrigBytes[9] = {};
static uint8_t*           g_todRegTrampoline = nullptr;
static void*              g_todMgr = nullptr;

static void*              g_perspCams[8] = {};
static float              g_defaultHFovRad = 70.0f * kDegToRad;
static float              g_defaultVFovRad = 45.0f * kDegToRad;

// Engine pointers
static FnSetHealth        fnSetHealth = nullptr;
static FnGetHealth        fnGetHealth = nullptr;
static FnGetMaxHealth     fnGetMaxHealth = nullptr;
static FnSetDamageable    fnSetDamageable = nullptr;
static FnSetDamageScale   fnSetDamageScale = nullptr;
static FnGetVec3          fnGetVelocity = nullptr;
static FnSetVisibility    fnSetVisibility = nullptr;
static FnSetHiddenByTank  fnSetHiddenByTank = nullptr;
static FnIsBoolGOH        fnIsFactionMilitary = nullptr;
static FnDeleteObject     fnDeleteObject = nullptr;
static FnSetBoolGOH       fnSetNoPushback = nullptr;
static FnSlowMotion       fnSlowMotion = nullptr;
static FnSetFloatGOH      fnSetGoTimeScale = nullptr;
static FnFindGroundHeight fnFindGroundHeight = nullptr;
static FnSetPhysVec       fnPhysSetLinVel = nullptr;
static FnSetPhysVec       fnPhysSetAngVel = nullptr;
static FnSetBoolGOH       fnPhysEnable = nullptr;
static FnSetBoolGOH       fnPhysSetKeyframed = nullptr;
static FnSetGlobalBool    fnAiEnableStrikeTeams = nullptr;
static FnSetGlobalBool    fnAiSetStrikeTeamsAvail = nullptr;
static FnSetGlobalBool    fnAiSetAutoSpawnStrike = nullptr;
static FnVoid             fnAiClearStrikeTeams = nullptr;
static FnSetBoolGOH       fnAiSetPlayerInvisible = nullptr;
static FnSetBoolGOH       fnAiSetHostileMilitary = nullptr;
static FnSetBoolGOH       fnAiSetAllyMilitary = nullptr;
static FnSetBoolGOH       fnAiSetCharAIEnabled = nullptr;
static FnSetBoolGOH       fnAiVehiclePowerOn = nullptr;
static FnSetBoolGOH       fnAiLockOutTankMove = nullptr;
static FnAmbSetInt        fnAmbSetMaxMovingVeh = nullptr;
static FnAmbSetInt        fnAmbSetMinPeds = nullptr;
static FnAmbSetInt        fnAmbSetMaxChars = nullptr;
static FnAmbSetBool       fnAmbPause = nullptr;
static FnAmbSetBool       fnAmbEnablePedSub = nullptr;
static FnAmbSetInt        fnAmbDespawnPeds = nullptr;
static FnAmbReducePop     fnAmbReducePedPop = nullptr;
static FnAmbSetBool       fnAmbEnableVehSub = nullptr;
static FnGetCamCtrl       fnGetCamCtrl = nullptr;
static FnFeShowHUD        fnFeShowHUD = nullptr;
static FnTodSetFloat      fnTodExposureScaler = nullptr;
static FnTodSetFloat      fnTodSetTimeOfDay = nullptr;
static FnTodSetBool       fnTodEnableUpdate = nullptr;

// Runtime state
static volatile void*    g_playerObj = nullptr;
static volatile uint32_t g_playerGOH = kInvalidGOH;
static volatile void*    g_drivenVehObj = nullptr;
static volatile uint32_t g_drivenVehGOH = kInvalidGOH;

static float    g_vehYaw = 0.0f;
static float    g_vehSpeed = 0.0f;
static float    g_lastVehPos[3] = { 0.0f, 0.0f, 0.0f };
static float    g_worldScanTimer = 0.0f;
static float    g_policeTimer = 0.0f;
static float    g_hpPollTimer = 0.0f;
static float    g_playerSettleTimer = 0.0f;
static bool     g_loggedPlayerSeen = false;
static bool     g_loggedSettled = false;
static bool     g_loggedFirstScan = false;
static uint32_t g_lastPlayerGOHSeen = kInvalidGOH;

static float    g_savedTrafficDensity = 1.0f;
static bool     g_hasSavedTrafficDensity = false;
static float    g_savedPedDensity = 1.0f;
static bool     g_hasSavedPedDensity = false;
static bool     g_prevGodMode = false;
static bool     g_prevNoPolice = false;
static bool     g_prevNoVehicles = false;
static bool     g_prevNoNPCs = false;
static bool     g_prevCustomFov = false;
static bool     g_prevPauseWorld = false;
static bool     g_prevHideHud = false;
static bool     g_savedPauseBeforePhoto = false;
static bool     g_savedHudBeforePhoto = false;
static bool     g_ambPausedByUs = false;

// Photo Mode Free Camera state
static bool     g_photoCamInit = false;
static float    g_photoPos[3] = { 0.0f, 0.0f, 0.0f };
static float    g_photoYaw = 0.0f;
static float    g_photoPitch = 0.0f;
static bool     g_photoRmbDown = false;
static POINT    g_photoLastMouse = { 0, 0 };

static char     g_notifText[128] = {};
static float    g_notifTimer = 0.0f;

void NotifyStatus(const char* text, float seconds) {
    if (!text) return;
    strncpy_s(g_notifText, sizeof(g_notifText), text, _TRUNCATE);
    g_notifTimer = seconds;
}

const char* GetNotification(float* outAlpha) {
    if (g_notifTimer <= 0.0f || g_notifText[0] == '\0') {
        if (outAlpha) *outAlpha = 0.0f;
        return nullptr;
    }
    if (outAlpha) {
        float a = 1.0f;
        if (g_notifTimer < 0.45f) a = g_notifTimer / 0.45f;
        if (a < 0.0f) a = 0.0f;
        if (a > 1.0f) a = 1.0f;
        *outAlpha = a;
    }
    return g_notifText;
}

void RequestScreenshot() {
    g_Status.screenshotPending = true;
}

static bool IsValidGOH(uint32_t goh) {
    return (goh & 0xFFFFu) != 0xFFFFu;
}

static void* SafeResolveGOH(uint32_t goh) {
    if (!g_base || !IsValidGOH(goh)) return nullptr;
    __try {
        GOMTable* gom = *(GOMTable**)(g_base + kRVA_GOM);
        if (!gom || !gom->begin || !gom->end || gom->end <= gom->begin) return nullptr;
        uint32_t count = (uint32_t)(gom->end - gom->begin);
        if (count > 16384) return nullptr;
        uint16_t idx = (uint16_t)(goh & 0xFFFFu);
        uint16_t gen = (uint16_t)((goh >> 16) & 0xFFFFu);
        if (idx >= count || idx == 0xFFFFu) return nullptr;
        GOMSlot& slot = gom->begin[idx];
        if (!slot.obj || slot.gen != gen) return nullptr;
        return slot.obj;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

static uint32_t SafeGetPlayerGOH() {
    if (!g_base) return kInvalidGOH;
    __try {
        uint32_t goh = *(uint32_t*)(g_base + kRVA_PlayerGOH);
        if (!IsValidGOH(goh)) return kInvalidGOH;
        if (!SafeResolveGOH(goh)) return kInvalidGOH;
        return goh;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return kInvalidGOH;
    }
}

static bool SafeReadTransformMatrix(void* obj, float outMat[16]) {
    if (!obj) return false;
    __try {
        uint8_t* tr = *(uint8_t**)((uint8_t*)obj + 0x1C);
        if (!tr) return false;
        memcpy(outMat, tr + 0x04, sizeof(float) * 16);
        for (int i = 0; i < 16; ++i) {
            if (!std::isfinite(outMat[i])) return false;
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static bool SafeWriteTransformPos(void* obj, float x, float y, float z) {
    if (!obj) return false;
    __try {
        uint8_t* tr = *(uint8_t**)((uint8_t*)obj + 0x1C);
        if (!tr) return false;
        float* m = (float*)(tr + 0x04);
        m[12] = x;
        m[13] = y;
        m[14] = z;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static int SafeClassifyObject(void* obj, bool* outHasHealth, bool* outIsPed) {
    if (outHasHealth) *outHasHealth = false;
    if (outIsPed) *outIsPed = false;
    if (!obj || !g_base) return 0;

    const uintptr_t vtVeh      = g_base + kRVA_VT_Vehicle;
    const uintptr_t vtVehAmb   = g_base + kRVA_VT_VehicleAmbient;
    const uintptr_t vtCar      = g_base + kRVA_VT_CarPhysics;
    const uintptr_t vtTankMv   = g_base + kRVA_VT_TankMovement;
    const uintptr_t vtTankSv   = g_base + kRVA_VT_TankSolver;
    const uintptr_t vtDrivHp   = g_base + kRVA_VT_DrivableHealth;
    const uintptr_t vtHealth   = g_base + kRVA_VT_Health;
    const uintptr_t vtProtoHp  = g_base + kRVA_VT_ProtoHealth;

    const uintptr_t vtPed      = g_base + kRVA_VT_Ped;
    const uintptr_t vtInfPed   = g_base + kRVA_VT_InfectedPed;
    const uintptr_t vtSoldPed  = g_base + kRVA_VT_SoldierPed;
    const uintptr_t vtCharInf  = g_base + kRVA_VT_CharInfPed;
    const uintptr_t vtCharSold = g_base + kRVA_VT_CharSoldierPed;
    const uintptr_t vtAmbPkg   = g_base + kRVA_VT_AmbientPkgUse;
    const uintptr_t vtRandAmb  = g_base + kRVA_VT_RandomAmbPkgUse;

    int vehKind = 0;
    bool hasHp = false;
    bool isPed = false;

    __try {
        uint8_t* bm = *(uint8_t**)((uint8_t*)obj + 0x18);
        if (bm) {
            uintptr_t* bBegin = *(uintptr_t**)(bm + 0x20);
            uintptr_t* bEnd   = *(uintptr_t**)(bm + 0x24);
            if (bBegin && bEnd && bEnd > bBegin) {
                uintptr_t count = (uintptr_t)(bEnd - bBegin);
                if (count > 128) count = 128;
                for (uintptr_t i = 0; i < count; ++i) {
                    uintptr_t beh = bBegin[i];
                    if (!beh) continue;
                    uintptr_t vt = *(uintptr_t*)beh;
                    if (vt == vtTankMv || vt == vtTankSv) {
                        vehKind = 2;
                    } else if (vehKind == 0 && (vt == vtVeh || vt == vtVehAmb || vt == vtCar || vt == vtDrivHp)) {
                        vehKind = 1;
                    } else if (vt == vtHealth || vt == vtProtoHp) {
                        hasHp = true;
                    } else if (vt == vtPed || vt == vtInfPed || vt == vtSoldPed ||
                               vt == vtCharInf || vt == vtCharSold ||
                               vt == vtAmbPkg || vt == vtRandAmb) {
                        isPed = true;
                    }
                }
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0;
    }

    if (outHasHealth) *outHasHealth = hasHp;
    if (outIsPed) *outIsPed = isPed;
    return vehKind;
}

static bool SafeIsMilitary(uint32_t goh) {
    if (!fnIsFactionMilitary || !IsValidGOH(goh)) return false;
    __try { return fnIsFactionMilitary(goh); } __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static void SafeSetTrafficEnabled(bool enabled) {
    if (!g_base) return;
    __try {
        uint8_t* ambMgr = *(uint8_t**)(g_base + kRVA_AmbientManager);
        if (!ambMgr) return;
        float* pDensity = (float*)(ambMgr + 0x670);
        if (!g_hasSavedTrafficDensity && *pDensity > 0.01f && *pDensity <= 10.0f) {
            g_savedTrafficDensity = *pDensity;
            g_hasSavedTrafficDensity = true;
        }
        *pDensity = enabled ? g_savedTrafficDensity : 0.0f;
        if (fnAmbSetMaxMovingVeh) fnAmbSetMaxMovingVeh(ambMgr, enabled ? 24 : 0);
        if (fnAmbEnableVehSub) fnAmbEnableVehSub(ambMgr + 0x470, enabled);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

// Called on state transition (not every frame!) so peds despawn cleanly and stay disabled without respawn flicker
static void SafeApplyPedsDisabledState(bool disablePeds, bool forceDespawnNow) {
    if (!g_base) return;
    __try {
        uint8_t* ambMgr = *(uint8_t**)(g_base + kRVA_AmbientManager);
        if (!ambMgr) return;
        uint8_t* pedSub = ambMgr + 0x98;
        float* pDensity = (float*)(ambMgr + 0x3D0);
        if (!g_hasSavedPedDensity && *pDensity > 0.01f && *pDensity <= 10.0f) {
            g_savedPedDensity = *pDensity;
            g_hasSavedPedDensity = true;
        }
        if (disablePeds) {
            *pDensity = 0.0f;
            if (fnAmbSetMinPeds) fnAmbSetMinPeds(ambMgr, 0);
            if (fnAmbSetMaxChars) fnAmbSetMaxChars(ambMgr, 0);
            if (fnAmbReducePedPop) fnAmbReducePedPop(pedSub, 0.0f, 0.0f);
            if (fnAmbEnablePedSub) fnAmbEnablePedSub(pedSub, false);
            *(uint8_t*)(pedSub + 0x354) = 0; // keep ambient ped spawner OFF
            if (forceDespawnNow && fnAmbDespawnPeds) {
                fnAmbDespawnPeds(pedSub, 0);
            }
        } else {
            *pDensity = g_savedPedDensity;
            if (fnAmbSetMinPeds) fnAmbSetMinPeds(ambMgr, 8);
            if (fnAmbSetMaxChars) fnAmbSetMaxChars(ambMgr, 48);
            if (fnAmbReducePedPop) fnAmbReducePedPop(pedSub, 1.0f, 1.0f);
            if (fnAmbEnablePedSub) fnAmbEnablePedSub(pedSub, true);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeSetAmbientPaused(bool paused) {
    if (!g_base || !fnAmbPause) return;
    if (g_ambPausedByUs == paused) return;
    __try {
        void* ambMgr = *(void**)(g_base + kRVA_AmbientManager);
        if (ambMgr) {
            fnAmbPause(ambMgr, paused);
            g_ambPausedByUs = paused;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeSetTimeScale(float scale) {
    if (!fnSlowMotion) return;
    __try { fnSlowMotion(scale); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeApplyStrikeTeamState(bool enabled) {
    __try {
        if (fnAiEnableStrikeTeams)   fnAiEnableStrikeTeams(enabled);
        if (fnAiSetStrikeTeamsAvail) fnAiSetStrikeTeamsAvail(enabled);
        if (fnAiSetAutoSpawnStrike)  fnAiSetAutoSpawnStrike(enabled);
        if (!enabled && fnAiClearStrikeTeams) fnAiClearStrikeTeams();
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetHealth(uint32_t goh, float hp) {
    if (!fnSetHealth || !IsValidGOH(goh)) return;
    __try { fnSetHealth(goh, hp); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static float SafeCallGetHealth(uint32_t goh) {
    if (!fnGetHealth || !IsValidGOH(goh)) return 0.0f;
    __try { return fnGetHealth(goh); } __except (EXCEPTION_EXECUTE_HANDLER) { return 0.0f; }
}

static float SafeCallGetMaxHealth(uint32_t goh) {
    if (!fnGetMaxHealth || !IsValidGOH(goh)) return 0.0f;
    __try { return fnGetMaxHealth(goh); } __except (EXCEPTION_EXECUTE_HANDLER) { return 0.0f; }
}

static void SafeCallSetDamageable(uint32_t goh, bool val) {
    if (!fnSetDamageable || !IsValidGOH(goh)) return;
    __try { fnSetDamageable(goh, val); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetDamageScale(uint32_t goh, float scale) {
    if (!fnSetDamageScale || !IsValidGOH(goh)) return;
    __try { fnSetDamageScale(goh, scale); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallGetVelocity(uint32_t goh, float out[3]) {
    out[0] = out[1] = out[2] = 0.0f;
    if (!fnGetVelocity || !IsValidGOH(goh)) return;
    __try { fnGetVelocity(out, goh); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetVisibility(uint32_t goh, bool visible) {
    if (!fnSetVisibility || !IsValidGOH(goh)) return;
    __try { fnSetVisibility(goh, visible, true); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetHiddenByTank(bool hidden) {
    if (!fnSetHiddenByTank) return;
    __try { fnSetHiddenByTank(hidden); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetLinVel(uint32_t goh, float x, float y, float z) {
    if (!fnPhysSetLinVel || !IsValidGOH(goh)) return;
    __try { fnPhysSetLinVel(goh, x, y, z, 0); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetAngVel(uint32_t goh, float x, float y, float z) {
    if (!fnPhysSetAngVel || !IsValidGOH(goh)) return;
    __try { fnPhysSetAngVel(goh, x, y, z, 0); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetBool(FnSetBoolGOH fn, uint32_t goh, bool val) {
    if (!fn || !IsValidGOH(goh)) return;
    __try { fn(goh, val); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallSetGoTimeScale(uint32_t goh, float scale) {
    if (!fnSetGoTimeScale || !IsValidGOH(goh)) return;
    __try { fnSetGoTimeScale(goh, scale); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void SafeCallDeleteObject(uint32_t goh) {
    if (!fnDeleteObject || !IsValidGOH(goh)) return;
    __try { fnDeleteObject(goh); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static float SafeFindGroundY(float x, float yStart, float z, float fallbackY) {
    if (!fnFindGroundHeight) return fallbackY;
    __try {
        float pos[3] = { x, yStart, z };
        float gy = fnFindGroundHeight(pos, 40.0f);
        if (std::isfinite(gy) && gy > -200.0f && gy < 1000.0f) return gy;
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    return fallbackY;
}

static void* SafeGetCamCtrl() {
    if (!g_base || !fnGetCamCtrl) return nullptr;
    __try {
        void* camMgr = *(void**)(g_base + kRVA_CameraManager);
        if (!camMgr) return nullptr;
        return fnGetCamCtrl(camMgr, 0, 0);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

static void TrackPerspCam(void* cam) {
    if (!cam) return;
    for (int i = 0; i < 8; ++i) if (g_perspCams[i] == cam) return;
    for (int i = 7; i > 0; --i) g_perspCams[i] = g_perspCams[i - 1];
    g_perspCams[0] = cam;
}

static bool IsPerspective3DCam(void* p3dCam, float* outAspect = nullptr) {
    if (!p3dCam) return false;
    __try {
        uint8_t isOrtho = *(uint8_t*)((uint8_t*)p3dCam + 0x08);
        float aspect = *(float*)((uint8_t*)p3dCam + 0x14);
        if (outAspect) *outAspect = aspect;
        return (isOrtho == 0) && std::isfinite(aspect) && aspect > 1.05f && aspect < 4.0f;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static float HFovToVFov(float hfovRad, float aspect) {
    if (aspect < 0.5f) aspect = 1.777f;
    float v = 2.0f * atanf(tanf(hfovRad * 0.5f) / aspect);
    if (v < 0.25f) v = 0.25f;
    if (v > 2.20f) v = 2.20f;
    return v;
}

static void ForceSetCamFOV(void* p3dCam, float hfovRad) {
    if (!p3dCam) return;
    float aspect = 1.777f;
    if (!IsPerspective3DCam(p3dCam, &aspect)) return;
    __try {
        if (g_origP3DCamSetVFOV) {
            float vfovRad = HFovToVFov(hfovRad, aspect);
            *(float*)((uint8_t*)p3dCam + 0x10) = 0.0f; // clear cached VFOV so ucomiss never early-outs
            g_origP3DCamSetVFOV(p3dCam, vfovRad);
        }
        if (g_origP3DCamSetHFOV) {
            *(float*)((uint8_t*)p3dCam + 0x0C) = 0.0f; // clear cached HFOV
            g_origP3DCamSetHFOV(p3dCam, hfovRad);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

void ApplyLiveFOV() {
    float hfovRad = g_Cfg.customFov ? (g_Cfg.fovDegrees * kDegToRad) : g_defaultHFovRad;
    if (hfovRad < 0.40f) hfovRad = 0.40f;
    if (hfovRad > 2.35f) hfovRad = 2.35f;

    void* camCtrl = SafeGetCamCtrl();
    if (camCtrl) {
        __try {
            uint8_t* renderCam = *(uint8_t**)((uint8_t*)camCtrl + 0x48);
            if (renderCam) {
                void* p3d = *(void**)(renderCam + 0x1C);
                if (p3d) ForceSetCamFOV(p3d, hfovRad);
            }
            uint8_t* gameCam = *(uint8_t**)((uint8_t*)camCtrl + 0x40);
            if (gameCam) {
                void* p3d2 = *(void**)(gameCam + 0x1C);
                if (p3d2) ForceSetCamFOV(p3d2, hfovRad);
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {}
    }

    for (int i = 0; i < 8; ++i) {
        if (g_perspCams[i]) ForceSetCamFOV(g_perspCams[i], hfovRad);
    }
}

void ApplyEngineExposure() {
    if (!fnTodExposureScaler) return;
    float v = g_Cfg.post.enabled ? g_Cfg.post.engineExposure : 1.0f;
    __try { fnTodExposureScaler(nullptr, v); } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

void ApplyTimeOfDay(float hours) {
    while (hours < 0.0f) hours += 24.0f;
    while (hours >= 24.0f) hours -= 24.0f;
    g_Cfg.timeOfDay = hours;
    if (!g_todMgr || !fnTodSetTimeOfDay) return;
    __try {
        // Ensure lock byte at +0x29 doesn't block SetTimeOfDay
        *(uint8_t*)((uint8_t*)g_todMgr + 0x29) = 0;
        fnTodSetTimeOfDay(g_todMgr, hours);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

void ApplyLockTime(bool locked) {
    g_Cfg.lockTime = locked;
    if (!g_todMgr || !fnTodEnableUpdate) return;
    __try {
        fnTodEnableUpdate(g_todMgr, !locked);
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

void ApplyPostcyclePreset(int presetIdx) {
    auto& p = g_Cfg.post;
    p.enabled = (presetIdx != 0);
    if (presetIdx == 0) {
        p.red = 1.0f; p.green = 1.0f; p.blue = 1.0f;
        p.brightness = 0.0f; p.contrast = 1.0f; p.saturation = 1.0f; p.vignette = 0.0f; p.engineExposure = 1.0f;
    } else if (presetIdx == 1) {
        p.red = 1.18f; p.green = 1.02f; p.blue = 0.84f;
        p.brightness = 0.02f; p.contrast = 1.10f; p.saturation = 1.25f; p.vignette = 0.22f; p.engineExposure = 1.05f;
    } else if (presetIdx == 2) {
        p.red = 1.0f; p.green = 1.0f; p.blue = 1.05f;
        p.brightness = -0.02f; p.contrast = 1.35f; p.saturation = 0.05f; p.vignette = 0.45f; p.engineExposure = 1.0f;
    } else if (presetIdx == 3) {
        p.red = 0.86f; p.green = 0.98f; p.blue = 1.18f;
        p.brightness = 0.0f; p.contrast = 1.12f; p.saturation = 0.92f; p.vignette = 0.25f; p.engineExposure = 1.0f;
    } else if (presetIdx == 4) {
        p.red = 1.28f; p.green = 0.85f; p.blue = 0.82f;
        p.brightness = -0.02f; p.contrast = 1.18f; p.saturation = 1.20f; p.vignette = 0.38f; p.engineExposure = 0.95f;
    } else if (presetIdx == 5) {
        p.red = 1.04f; p.green = 1.03f; p.blue = 1.04f;
        p.brightness = 0.03f; p.contrast = 1.16f; p.saturation = 1.45f; p.vignette = 0.12f; p.engineExposure = 1.08f;
    }
    ApplyEngineExposure();
}

bool CopyPostcycleShareCode() {
    const auto& p = g_Cfg.post;
    char code[128] = {};
    sprintf_s(code, "P2PC1:%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f",
        p.red, p.green, p.blue, p.brightness, p.contrast, p.saturation, p.vignette, p.engineExposure);

    if (!OpenClipboard(nullptr)) {
        NotifyStatus("Clipboard busy", 1.8f);
        return false;
    }
    EmptyClipboard();
    size_t len = strlen(code) + 1;
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, len);
    if (mem) {
        void* dst = GlobalLock(mem);
        if (dst) {
            memcpy(dst, code, len);
            GlobalUnlock(mem);
            SetClipboardData(CF_TEXT, mem);
        } else {
            GlobalFree(mem);
        }
    }
    CloseClipboard();
    ModLog("Copied Postcycle share code: %s", code);
    NotifyStatus("Copied Postcycle share code to clipboard", 2.2f);
    return true;
}

bool PastePostcycleShareCode() {
    if (!OpenClipboard(nullptr)) {
        NotifyStatus("Clipboard busy", 1.8f);
        return false;
    }
    HANDLE hData = GetClipboardData(CF_TEXT);
    char buf[160] = {};
    if (hData) {
        const char* txt = (const char*)GlobalLock(hData);
        if (txt) {
            strncpy_s(buf, sizeof(buf), txt, _TRUNCATE);
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();

    float r, g, b, br, co, sa, vi, ex;
    if (sscanf_s(buf, "P2PC1:%f,%f,%f,%f,%f,%f,%f,%f", &r, &g, &b, &br, &co, &sa, &vi, &ex) == 8) {
        auto clamp = [](float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); };
        auto& p = g_Cfg.post;
        p.enabled = true;
        p.red = clamp(r, 0.0f, 2.0f);
        p.green = clamp(g, 0.0f, 2.0f);
        p.blue = clamp(b, 0.0f, 2.0f);
        p.brightness = clamp(br, -0.5f, 0.5f);
        p.contrast = clamp(co, 0.5f, 2.0f);
        p.saturation = clamp(sa, 0.0f, 2.0f);
        p.vignette = clamp(vi, 0.0f, 1.0f);
        p.engineExposure = clamp(ex, 0.2f, 3.0f);
        ApplyEngineExposure();
        ModLog("Applied Postcycle share code: %s", buf);
        NotifyStatus("Applied Postcycle share code!", 2.2f);
        return true;
    }
    NotifyStatus("Invalid Postcycle code in clipboard", 2.2f);
    return false;
}

void SetPauseWorld(bool paused) {
    g_Cfg.pauseWorld = paused;
    SafeSetTimeScale(paused ? 0.0001f : 1.0f);
    SafeSetAmbientPaused(paused);
    g_prevPauseWorld = paused;
}

void SetHideHud(bool hidden) {
    g_Cfg.hideHud = hidden;
    if (!g_base) return;
    __try {
        *(uint8_t*)(g_base + kRVA_HideHudByte) = hidden ? 1 : 0;
        uint8_t* hudRoot = *(uint8_t**)(g_base + kRVA_FEHudRoot);
        if (hudRoot && fnFeShowHUD) {
            void* hudObj = *(void**)(hudRoot + 0x10);
            if (hudObj) fnFeShowHUD(hudObj, !hidden, 0xFFFFFFFFu);
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
    g_prevHideHud = hidden;
}

static void InitPhotoCamFromCurrent() {
    g_photoCamInit = false;
    void* camCtrl = SafeGetCamCtrl();
    if (!camCtrl) return;
    __try {
        uint8_t* renderCam = *(uint8_t**)((uint8_t*)camCtrl + 0x48);
        if (!renderCam) renderCam = *(uint8_t**)((uint8_t*)camCtrl + 0x40);
        if (!renderCam) return;
        const float* m = (const float*)(renderCam + 0x88);
        if (std::isfinite(m[12]) && std::isfinite(m[13]) && std::isfinite(m[14])) {
            g_photoPos[0] = m[12];
            g_photoPos[1] = m[13];
            g_photoPos[2] = m[14];
            float fx = m[8], fy = m[9], fz = m[10];
            float horiz = sqrtf(fx * fx + fz * fz);
            g_photoYaw = atan2f(fx, fz);
            g_photoPitch = atan2f(fy, horiz > 0.001f ? horiz : 0.001f);
            g_photoCamInit = true;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

static void TickPhotoCam(float dt, bool gameFocused) {
    if (!g_photoCamInit) InitPhotoCamFromCurrent();
    if (!g_photoCamInit) return;

    if (gameFocused && !g_Cfg.menuOpen) {
        bool rmb = (GetAsyncKeyState(VK_RBUTTON) & 0x8000) != 0;
        POINT cur = {};
        GetCursorPos(&cur);
        if (rmb) {
            if (g_photoRmbDown) {
                float dx = (float)(cur.x - g_photoLastMouse.x);
                float dy = (float)(cur.y - g_photoLastMouse.y);
                g_photoYaw += dx * 0.0045f;
                g_photoPitch -= dy * 0.0045f;
            }
            g_photoLastMouse = cur;
        }
        g_photoRmbDown = rmb;

        float keyRot = 1.65f * dt;
        if (GetAsyncKeyState(VK_LEFT) & 0x8000)  g_photoYaw -= keyRot;
        if (GetAsyncKeyState(VK_RIGHT) & 0x8000) g_photoYaw += keyRot;
        if (GetAsyncKeyState(VK_UP) & 0x8000)    g_photoPitch += keyRot;
        if (GetAsyncKeyState(VK_DOWN) & 0x8000)  g_photoPitch -= keyRot;

        if (g_photoPitch > 1.48f)  g_photoPitch = 1.48f;
        if (g_photoPitch < -1.48f) g_photoPitch = -1.48f;

        float cp = cosf(g_photoPitch), sp = sinf(g_photoPitch);
        float cy = cosf(g_photoYaw),   sy = sinf(g_photoYaw);
        float fx = sy * cp, fy = sp, fz = cy * cp;
        float rx = cy, ry = 0.0f, rz = -sy;

        float spd = g_Cfg.photoCamSpeed;
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000) spd *= 2.8f;
        if (GetAsyncKeyState(VK_MENU) & 0x8000)  spd *= 0.25f;

        float fwd = 0.0f, right = 0.0f, up = 0.0f;
        if (GetAsyncKeyState('W') & 0x8000) fwd += 1.0f;
        if (GetAsyncKeyState('S') & 0x8000) fwd -= 1.0f;
        if (GetAsyncKeyState('D') & 0x8000) right += 1.0f;
        if (GetAsyncKeyState('A') & 0x8000) right -= 1.0f;
        if ((GetAsyncKeyState(VK_SPACE) & 0x8000) || (GetAsyncKeyState('E') & 0x8000)) up += 1.0f;
        if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) || (GetAsyncKeyState('Q') & 0x8000)) up -= 1.0f;

        g_photoPos[0] += (fx * fwd + rx * right) * spd * dt;
        g_photoPos[1] += (fy * fwd + ry * right + up) * spd * dt;
        g_photoPos[2] += (fz * fwd + rz * right) * spd * dt;
    } else {
        g_photoRmbDown = false;
    }

    float cp = cosf(g_photoPitch), sp = sinf(g_photoPitch);
    float cy = cosf(g_photoYaw),   sy = sinf(g_photoYaw);
    float fx = sy * cp, fy = sp, fz = cy * cp;
    float rx = cy,      ry = 0.0f, rz = -sy;
    float ux = fy * rz - fz * ry;
    float uy = fz * rx - fx * rz;
    float uz = fx * ry - fy * rx;

    void* camCtrl = SafeGetCamCtrl();
    if (!camCtrl) return;
    __try {
        uint8_t* cams[2] = {
            *(uint8_t**)((uint8_t*)camCtrl + 0x48),
            *(uint8_t**)((uint8_t*)camCtrl + 0x40),
        };
        for (int c = 0; c < 2; ++c) {
            if (!cams[c]) continue;
            float* m = (float*)(cams[c] + 0x88);
            m[0] = rx; m[1] = ry; m[2] = rz; m[3] = 0.0f;
            m[4] = ux; m[5] = uy; m[6] = uz; m[7] = 0.0f;
            m[8] = fx; m[9] = fy; m[10] = fz; m[11] = 0.0f;
            m[12] = g_photoPos[0]; m[13] = g_photoPos[1]; m[14] = g_photoPos[2]; m[15] = 1.0f;
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}
}

void SetPhotoMode(bool enabled) {
    if (enabled == g_Cfg.photoMode) return;
    g_Cfg.photoMode = enabled;
    if (enabled) {
        g_savedPauseBeforePhoto = g_Cfg.pauseWorld;
        g_savedHudBeforePhoto = g_Cfg.hideHud;
        InitPhotoCamFromCurrent();
        SetPauseWorld(true);
        SetHideHud(true);
        ModLog("Photo Mode ON");
        NotifyStatus("Photo Mode ON | WASD+Space/Ctrl Move | RMB/Arrows Look | F12 PNG", 3.2f);
    } else {
        g_photoCamInit = false;
        g_photoRmbDown = false;
        SetPauseWorld(g_savedPauseBeforePhoto);
        SetHideHud(g_savedHudBeforePhoto);
        ModLog("Photo Mode OFF");
        NotifyStatus("Photo Mode: OFF", 1.8f);
    }
}

static int __fastcall Hook_SendMessage(void* self, void* /*edx*/, void* msg) {
    bool drop = false;
    if (self && msg) {
        __try {
            uint32_t catLo = *(uint32_t*)msg;
            uint32_t catHi = *((uint32_t*)msg + 1);
            if (catLo == kMsgCatHealth && catHi == 0) {
                uint16_t msgId = *(uint16_t*)((uint8_t*)msg + 8);
                void* playerPtr = const_cast<void*>(g_playerObj);
                void* vehPtr = const_cast<void*>(g_drivenVehObj);
                uint32_t pGOH = g_playerGOH;
                uint32_t vGOH = g_drivenVehGOH;

                if (msgId == kMsgApplyDamage) {
                    if (g_Cfg.godMode && (self == playerPtr || (vehPtr && self == vehPtr))) {
                        drop = true;
                    } else if (g_Cfg.punchMultiplier > 1.001f && self != playerPtr && self != vehPtr) {
                        uint32_t originator = *(uint32_t*)((uint8_t*)msg + 0x2C);
                        uint32_t inflictor  = *(uint32_t*)((uint8_t*)msg + 0x30);
                        bool fromPlayer = false;
                        if (IsValidGOH(pGOH) && (originator == pGOH || inflictor == pGOH)) fromPlayer = true;
                        else if (IsValidGOH(vGOH) && (originator == vGOH || inflictor == vGOH)) fromPlayer = true;
                        else if (g_Cfg.boostAllNpcDamage) fromPlayer = true;
                        if (fromPlayer) {
                            float* dmg = (float*)((uint8_t*)msg + 0x10);
                            if (std::isfinite(*dmg) && *dmg > 0.0f) *dmg *= g_Cfg.punchMultiplier;
                        }
                    }
                } else if (msgId == kMsgSetHealth && g_Cfg.godMode && self == playerPtr) {
                    float newHp = *(float*)((uint8_t*)msg + 0x10);
                    float maxHp = g_Status.playerMaxHp;
                    if (maxHp > 1.0f && std::isfinite(newHp) && newHp < maxHp) {
                        *(float*)((uint8_t*)msg + 0x10) = maxHp;
                    }
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {}
    }

    if (drop) return 1;
    if (g_origSendMessage) return g_origSendMessage(self, msg);
    return 0;
}

static bool __fastcall Hook_JumpActionUpdate(void* action, void* /*edx*/, void* a1, void* a2) {
    if (action && a1 == nullptr && g_Cfg.jumpMultiplier > 1.01f) {
        __try {
            uint8_t started = *(uint8_t*)((uint8_t*)action + 0x48);
            uint32_t goh = *(uint32_t*)((uint8_t*)action + 0x2C);
            if (started == 0 && IsValidGOH(g_playerGOH) && goh == g_playerGOH) {
                float* pVy = (float*)((uint8_t*)action + 0x40);
                float origVy = *pVy;
                if (std::isfinite(origVy) && origVy > 0.1f) {
                    float newVy = origVy * g_Cfg.jumpMultiplier;
                    if (newVy > 180.0f) newVy = 180.0f;
                    *pVy = newVy;
                    if (!g_loggedFirstJump) {
                        g_loggedFirstJump = true;
                        ModLog("JumpAction boosted: vy %.2f -> %.2f (mult=%.2f)", origVy, newVy, g_Cfg.jumpMultiplier);
                    }
                }
            }
        } __except (EXCEPTION_EXECUTE_HANDLER) {}
    }
    if (g_origJumpActionUpdate) return g_origJumpActionUpdate(action, a1, a2);
    return false;
}

static void __fastcall Hook_P3DCamSetHFOV(void* p3dCam, void* /*edx*/, float fovRad) {
    if (IsPerspective3DCam(p3dCam)) {
        TrackPerspCam(p3dCam);
        if (!g_Cfg.customFov && std::isfinite(fovRad) && fovRad > 0.35f && fovRad < 2.40f) {
            g_defaultHFovRad = fovRad;
        }
        if (g_Cfg.customFov) {
            fovRad = g_Cfg.fovDegrees * kDegToRad;
            if (fovRad < 0.40f) fovRad = 0.40f;
            if (fovRad > 2.35f) fovRad = 2.35f;
        }
    }
    if (g_origP3DCamSetHFOV) g_origP3DCamSetHFOV(p3dCam, fovRad);
}

static void __fastcall Hook_P3DCamSetVFOV(void* p3dCam, void* /*edx*/, float vfovRad) {
    float aspect = 1.777f;
    if (IsPerspective3DCam(p3dCam, &aspect)) {
        TrackPerspCam(p3dCam);
        if (!g_Cfg.customFov && std::isfinite(vfovRad) && vfovRad > 0.25f && vfovRad < 2.20f) {
            g_defaultVFovRad = vfovRad;
        }
        if (g_Cfg.customFov) {
            float hfovRad = g_Cfg.fovDegrees * kDegToRad;
            vfovRad = HFovToVFov(hfovRad, aspect);
        }
    }
    if (g_origP3DCamSetVFOV) g_origP3DCamSetVFOV(p3dCam, vfovRad);
}

static void __fastcall Hook_TodRegister(void* todMgr, void* /*edx*/) {
    if (todMgr && !g_todMgr) {
        g_todMgr = todMgr;
        g_Status.todReady = true;
        ModLog("Captured TimeOfDayManager* at %p", todMgr);
    }
    if (g_origTodRegister) g_origTodRegister(todMgr);
}

static bool InstallTrampolineN(uint8_t* target, const uint8_t* expected, size_t len, void* hookFn, uint8_t* origOut, uint8_t** trampOut, const char* name) {
    if (memcmp(target, expected, len) != 0) {
        ModLog("%s prologue mismatch at %p", name, target);
        return false;
    }
    uint8_t* tramp = (uint8_t*)VirtualAlloc(nullptr, 24, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!tramp) return false;
    memcpy(tramp, target, len);
    tramp[len] = 0xE9;
    *(int32_t*)(tramp + len + 1) = (int32_t)((target + len) - (tramp + len + 5));

    DWORD oldProt = 0;
    if (!VirtualProtect(target, len, PAGE_EXECUTE_READWRITE, &oldProt)) {
        VirtualFree(tramp, 0, MEM_RELEASE);
        return false;
    }
    memcpy(origOut, target, len);
    target[0] = 0xE9;
    *(int32_t*)(target + 1) = (int32_t)((uint8_t*)hookFn - (target + 5));
    for (size_t i = 5; i < len; ++i) target[i] = 0x90;
    VirtualProtect(target, len, oldProt, &oldProt);
    FlushInstructionCache(GetCurrentProcess(), target, len);
    FlushInstructionCache(GetCurrentProcess(), tramp, 24);
    *trampOut = tramp;
    ModLog("Installed %s hook at %p -> tramp %p", name, target, tramp);
    return true;
}

static void RemoveTrampoline(uint8_t*& target, uint8_t* origBytes, size_t len, uint8_t*& tramp) {
    if (target) {
        DWORD oldProt = 0;
        if (VirtualProtect(target, len, PAGE_EXECUTE_READWRITE, &oldProt)) {
            memcpy(target, origBytes, len);
            VirtualProtect(target, len, oldProt, &oldProt);
            FlushInstructionCache(GetCurrentProcess(), target, len);
        }
        target = nullptr;
    }
    if (tramp) {
        VirtualFree(tramp, 0, MEM_RELEASE);
        tramp = nullptr;
    }
}

static bool InstallJumpActionVTableHook() {
    void** vtbl = (void**)(g_base + kRVA_VT_JumpAction);
    void** slot = &vtbl[8];
    uintptr_t expected = g_base + 0x0035C1B0;
    if ((uintptr_t)*slot != expected) {
        ModLog("JumpAction vtable[8] mismatch");
        return false;
    }
    DWORD oldProt = 0;
    if (!VirtualProtect(slot, sizeof(void*), PAGE_READWRITE, &oldProt)) return false;
    g_origJumpActionUpdate = (FnJumpActionUpdate)*slot;
    *slot = (void*)Hook_JumpActionUpdate;
    VirtualProtect(slot, sizeof(void*), oldProt, &oldProt);
    g_jumpVtSlot = slot;
    g_Status.jumpHooked = true;
    ModLog("Hooked JumpAction::vtable[8] at %p", slot);
    return true;
}

static void RemoveJumpActionVTableHook() {
    if (g_jumpVtSlot && g_origJumpActionUpdate) {
        DWORD oldProt = 0;
        if (VirtualProtect(g_jumpVtSlot, sizeof(void*), PAGE_READWRITE, &oldProt)) {
            *g_jumpVtSlot = (void*)g_origJumpActionUpdate;
            VirtualProtect(g_jumpVtSlot, sizeof(void*), oldProt, &oldProt);
        }
    }
    g_jumpVtSlot = nullptr;
    g_origJumpActionUpdate = nullptr;
    g_Status.jumpHooked = false;
}

bool InitEngineHooks(HMODULE engineMod) {
    if (!engineMod) return false;
    g_base = (uintptr_t)engineMod;

    fnSetHealth             = (FnSetHealth)(g_base + kRVA_go_SetHealth);
    fnGetHealth             = (FnGetHealth)(g_base + kRVA_go_GetHealth);
    fnGetMaxHealth          = (FnGetMaxHealth)(g_base + kRVA_go_GetMaxHealth);
    fnSetDamageable         = (FnSetDamageable)(g_base + kRVA_go_SetDamageable);
    fnSetDamageScale        = (FnSetDamageScale)(g_base + kRVA_go_SetDamageScale);
    fnGetVelocity           = (FnGetVec3)(g_base + kRVA_go_GetVelocity);
    fnSetVisibility         = (FnSetVisibility)(g_base + kRVA_go_SetVisibility);
    fnSetHiddenByTank       = (FnSetHiddenByTank)(g_base + kRVA_go_SetHiddenByTank);
    fnIsFactionMilitary     = (FnIsBoolGOH)(g_base + kRVA_go_IsFactionMilitary);
    fnDeleteObject          = (FnDeleteObject)(g_base + kRVA_go_DeleteObject);
    fnSetNoPushback         = (FnSetBoolGOH)(g_base + kRVA_go_SetNoPushback);
    fnSlowMotion            = (FnSlowMotion)(g_base + kRVA_go_SlowMotion);
    fnSetGoTimeScale        = (FnSetFloatGOH)(g_base + kRVA_go_SetTimeScale);
    fnFindGroundHeight      = (FnFindGroundHeight)(g_base + kRVA_ai_FindGroundHeight);
    fnPhysSetLinVel         = (FnSetPhysVec)(g_base + kRVA_phys_SetLinVel);
    fnPhysSetAngVel         = (FnSetPhysVec)(g_base + kRVA_phys_SetAngVel);
    fnPhysEnable            = (FnSetBoolGOH)(g_base + kRVA_phys_EnablePhysics);
    fnPhysSetKeyframed      = (FnSetBoolGOH)(g_base + kRVA_phys_SetKeyframed);
    fnAiEnableStrikeTeams   = (FnSetGlobalBool)(g_base + kRVA_ai_EnableStrikeTeams);
    fnAiSetStrikeTeamsAvail = (FnSetGlobalBool)(g_base + kRVA_ai_SetStrikeTeamsAvail);
    fnAiSetAutoSpawnStrike  = (FnSetGlobalBool)(g_base + kRVA_ai_SetAutoSpawnStrike);
    fnAiClearStrikeTeams    = (FnVoid)(g_base + kRVA_ai_ClearStrikeTeams);
    fnAiSetPlayerInvisible  = (FnSetBoolGOH)(g_base + kRVA_ai_SetPlayerInvisible);
    fnAiSetHostileMilitary  = (FnSetBoolGOH)(g_base + kRVA_ai_SetHostileMilitary);
    fnAiSetAllyMilitary     = (FnSetBoolGOH)(g_base + kRVA_ai_SetAllyMilitary);
    fnAiSetCharAIEnabled    = (FnSetBoolGOH)(g_base + kRVA_ai_SetCharAIEnabled);
    fnAiVehiclePowerOn      = (FnSetBoolGOH)(g_base + kRVA_ai_VehiclePowerOn);
    fnAiLockOutTankMove     = (FnSetBoolGOH)(g_base + kRVA_ai_LockOutTankMove);
    fnAmbSetMaxMovingVeh    = (FnAmbSetInt)(g_base + kRVA_amb_SetMaxMovingVeh);
    fnAmbSetMinPeds         = (FnAmbSetInt)(g_base + kRVA_amb_SetMinPeds);
    fnAmbSetMaxChars        = (FnAmbSetInt)(g_base + kRVA_amb_SetMaxChars);
    fnAmbPause              = (FnAmbSetBool)(g_base + kRVA_amb_Pause);
    fnAmbEnablePedSub       = (FnAmbSetBool)(g_base + kRVA_amb_EnablePedSub);
    fnAmbDespawnPeds        = (FnAmbSetInt)(g_base + kRVA_amb_DespawnPeds);
    fnAmbReducePedPop       = (FnAmbReducePop)(g_base + kRVA_amb_ReducePedPop);
    fnAmbEnableVehSub       = (FnAmbSetBool)(g_base + kRVA_amb_EnableVehSub);
    fnGetCamCtrl            = (FnGetCamCtrl)(g_base + kRVA_GetCamCtrl);
    fnFeShowHUD             = (FnFeShowHUD)(g_base + kRVA_fe_ShowHUD);
    fnTodExposureScaler     = (FnTodSetFloat)(g_base + kRVA_tod_ExposureScaler);
    fnTodSetTimeOfDay       = (FnTodSetFloat)(g_base + kRVA_tod_SetTimeOfDay);
    fnTodEnableUpdate       = (FnTodSetBool)(g_base + kRVA_tod_EnableUpdate);

    const uint8_t sendMsgExp[5] = { 0x83, 0xEC, 0x14, 0x53, 0x55 };
    if (InstallTrampolineN((uint8_t*)(g_base + kRVA_SendMessage), sendMsgExp, 5, (void*)Hook_SendMessage,
                           g_sendMsgOrigBytes, &g_sendMsgTrampoline, "SendMessage")) {
        g_sendMsgTarget = (uint8_t*)(g_base + kRVA_SendMessage);
        g_origSendMessage = (FnSendMessage)g_sendMsgTrampoline;
        g_Status.sendMsgHooked = true;
    }

    InstallJumpActionVTableHook();

    const uint8_t fovExp[6] = { 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04 };
    bool hOk = InstallTrampolineN((uint8_t*)(g_base + kRVA_P3DCam_SetHFOV), fovExp, 6, (void*)Hook_P3DCamSetHFOV,
                                  g_hfovOrigBytes, &g_hfovTrampoline, "P3DCam::SetHFOV");
    if (hOk) {
        g_hfovTarget = (uint8_t*)(g_base + kRVA_P3DCam_SetHFOV);
        g_origP3DCamSetHFOV = (FnP3DCamSetFOV)g_hfovTrampoline;
    }
    bool vOk = InstallTrampolineN((uint8_t*)(g_base + kRVA_P3DCam_SetVFOV), fovExp, 6, (void*)Hook_P3DCamSetVFOV,
                                  g_vfovOrigBytes, &g_vfovTrampoline, "P3DCam::SetVFOV");
    if (vOk) {
        g_vfovTarget = (uint8_t*)(g_base + kRVA_P3DCam_SetVFOV);
        g_origP3DCamSetVFOV = (FnP3DCamSetFOV)g_vfovTrampoline;
    }
    g_Status.fovHooked = (hOk || vOk);

    // Hook tod_Register (0x100E9D90: 53 56 57 8B 3D B0 ED FA 10) to capture TimeOfDayManager*
    uint8_t todExp[9] = { 0x53, 0x56, 0x57, 0x8B, 0x3D, 0x00, 0x00, 0x00, 0x00 };
    *(uint32_t*)(todExp + 5) = (uint32_t)(g_base + 0x00FAEDB0);
    if (InstallTrampolineN((uint8_t*)(g_base + kRVA_TOD_Register), todExp, 9, (void*)Hook_TodRegister,
                           g_todRegOrigBytes, &g_todRegTrampoline, "TOD::Register")) {
        g_todRegTarget = (uint8_t*)(g_base + kRVA_TOD_Register);
        g_origTodRegister = (FnTodRegister)g_todRegTrampoline;
    }

    g_Status.engineReady = true;
    ModLog("Engine hooks ready (base=%p)", (void*)g_base);
    return true;
}

void ShutdownEngineHooks() {
    if (g_Cfg.photoMode) SetPhotoMode(false);
    if (g_prevPauseWorld) SetPauseWorld(false);
    if (g_prevHideHud) SetHideHud(false);
    if (g_Cfg.lockTime) ApplyLockTime(false);
    if (g_Cfg.post.enabled) { g_Cfg.post.enabled = false; ApplyEngineExposure(); }
    if (g_Status.inVehicle) ForceExitVehicle();
    if (g_prevNoVehicles) SafeSetTrafficEnabled(true);
    if (g_prevNoNPCs) SafeApplyPedsDisabledState(false, false);
    if (g_prevNoPolice) SafeApplyStrikeTeamState(true);
    RemoveJumpActionVTableHook();
    RemoveTrampoline(g_todRegTarget, g_todRegOrigBytes, 9, g_todRegTrampoline);
    g_origTodRegister = nullptr;
    RemoveTrampoline(g_vfovTarget, g_vfovOrigBytes, 6, g_vfovTrampoline);
    g_origP3DCamSetVFOV = nullptr;
    RemoveTrampoline(g_hfovTarget, g_hfovOrigBytes, 6, g_hfovTrampoline);
    g_origP3DCamSetHFOV = nullptr;
    g_Status.fovHooked = false;
    RemoveTrampoline(g_sendMsgTarget, g_sendMsgOrigBytes, 5, g_sendMsgTrampoline);
    g_origSendMessage = nullptr;
    g_Status.sendMsgHooked = false;
    g_Status.engineReady = false;
}

static void EnterVehicle(uint32_t vehGOH, void* vehObj, bool isTank) {
    uint32_t pGOH = g_playerGOH;
    void* pObj = const_cast<void*>(g_playerObj);
    if (!IsValidGOH(pGOH) || !pObj || !vehObj) return;

    float vMat[16] = {};
    if (!SafeReadTransformMatrix(vehObj, vMat)) return;

    g_vehYaw = atan2f(vMat[8], vMat[10]);
    g_vehSpeed = 0.0f;
    g_lastVehPos[0] = vMat[12];
    g_lastVehPos[1] = vMat[13];
    g_lastVehPos[2] = vMat[14];

    g_drivenVehGOH = vehGOH;
    g_drivenVehObj = vehObj;
    g_Status.inVehicle = true;
    g_Status.isTank = isTank;
    g_Status.vehGOH = vehGOH;
    g_Status.speed = 0.0f;

    // Hide & silence player cleanly (timeScale=0 freezes footsteps/falling grunts, phys off avoids collision!)
    SafeCallSetVisibility(pGOH, false);
    SafeCallSetGoTimeScale(pGOH, 0.0f);
    SafeCallSetDamageable(pGOH, false);
    SafeCallSetBool(fnAiSetPlayerInvisible, pGOH, true);
    SafeCallSetBool(fnPhysEnable, pGOH, false);
    SafeCallSetBool(fnPhysSetKeyframed, pGOH, true);

    // Take over vehicle from AI while preserving natural gravity & ground contact
    SafeCallSetBool(fnAiSetCharAIEnabled, vehGOH, false);
    SafeCallSetBool(fnAiVehiclePowerOn, vehGOH, true);
    if (isTank) SafeCallSetBool(fnAiLockOutTankMove, vehGOH, false);
    SafeCallSetBool(fnPhysEnable, vehGOH, true);
    SafeCallSetBool(fnPhysSetKeyframed, vehGOH, false);

    float roofOffset = isTank ? 2.4f : 1.75f;
    SafeWriteTransformPos(pObj, vMat[12], vMat[13] + roofOffset, vMat[14]);
    SafeCallSetLinVel(pGOH, 0.0f, 0.0f, 0.0f);

    ModLog("Entered %s (GOH=0x%08X) at (%.2f, %.2f, %.2f)",
        isTank ? "Tank" : "Car", vehGOH, vMat[12], vMat[13], vMat[14]);
    NotifyStatus(isTank ? "Entered Tank  [F7] Exit" : "Entered Car  [F7] Exit", 2.2f);
}

void ForceExitVehicle() {
    if (!g_Status.inVehicle) return;

    uint32_t pGOH = g_playerGOH;
    void* pObj = const_cast<void*>(g_playerObj);
    uint32_t vGOH = g_drivenVehGOH;
    void* vObj = SafeResolveGOH(vGOH);

    float exitX = g_lastVehPos[0];
    float exitY = g_lastVehPos[1];
    float exitZ = g_lastVehPos[2];

    if (vObj) {
        float vMat[16] = {};
        if (SafeReadTransformMatrix(vObj, vMat)) {
            float rx = vMat[0], rz = vMat[2];
            float len = sqrtf(rx * rx + rz * rz);
            if (len > 0.01f) { rx /= len; rz /= len; }
            else { rx = 1.0f; rz = 0.0f; }
            float sideDist = g_Status.isTank ? 4.2f : 3.2f;
            exitX = vMat[12] - rx * sideDist;
            exitY = vMat[13];
            exitZ = vMat[14] - rz * sideDist;
        }
        SafeCallSetAngVel(vGOH, 0.0f, 0.0f, 0.0f);
    }

    float groundY = SafeFindGroundY(exitX, exitY + 4.0f, exitZ, exitY);
    float safeY = (groundY > exitY ? groundY : exitY) + 1.45f;

    if (IsValidGOH(pGOH) && pObj) {
        SafeWriteTransformPos(pObj, exitX, safeY, exitZ);
        SafeCallSetBool(fnPhysSetKeyframed, pGOH, false);
        SafeCallSetBool(fnPhysEnable, pGOH, true);
        SafeCallSetLinVel(pGOH, 0.0f, 0.0f, 0.0f);
        SafeCallSetGoTimeScale(pGOH, 1.0f);
        SafeCallSetVisibility(pGOH, true);
        SafeCallSetHiddenByTank(false);
        SafeCallSetDamageable(pGOH, !g_Cfg.godMode);
        SafeCallSetBool(fnAiSetPlayerInvisible, pGOH, g_Cfg.noPolice);
    }

    ModLog("Exited %s safely at (%.2f, %.2f, %.2f) [groundY=%.2f]",
        g_Status.isTank ? "Tank" : "Car", exitX, safeY, exitZ, groundY);
    g_drivenVehGOH = kInvalidGOH;
    g_drivenVehObj = nullptr;
    g_Status.inVehicle = false;
    g_Status.isTank = false;
    g_Status.vehGOH = kInvalidGOH;
    g_Status.speed = 0.0f;
    g_vehSpeed = 0.0f;
    NotifyStatus("Exited Vehicle", 1.8f);
}

void ToggleVehicleControl() {
    if (!g_Status.engineReady || !g_Status.playerValid) {
        NotifyStatus("Player not ready", 1.6f);
        return;
    }
    if (g_Status.inVehicle) {
        ForceExitVehicle();
        return;
    }
    if (!g_Status.nearbyFound || !IsValidGOH(g_Status.nearbyGOH)) {
        NotifyStatus("No car or tank nearby", 1.8f);
        return;
    }
    void* vObj = SafeResolveGOH(g_Status.nearbyGOH);
    if (!vObj) {
        NotifyStatus("Target vehicle vanished", 1.8f);
        return;
    }
    EnterVehicle(g_Status.nearbyGOH, vObj, g_Status.nearbyIsTank);
}

static void ScanWorld(float pPos[3]) {
    if (!g_base) return;
    bool bestFound = false;
    bool bestIsTank = false;
    float bestDist = g_Cfg.enterVehicleRadius;
    uint32_t bestGOH = kInvalidGOH;
    int vehCount = 0;
    int pedCount = 0;
    int milCount = 0;

    uint32_t pGOH = g_playerGOH;
    uint32_t vGOH = g_drivenVehGOH;

    uint32_t vehToDelete[48] = {};
    int vehDelCount = 0;
    uint32_t milToDisable[64] = {};
    int milDisCount = 0;

    __try {
        GOMTable* gom = *(GOMTable**)(g_base + kRVA_GOM);
        if (!gom || !gom->begin || !gom->end || gom->end <= gom->begin) return;
        uint32_t count = (uint32_t)(gom->end - gom->begin);
        if (count > 16384) count = 16384;
        for (uint32_t i = 0; i < count; ++i) {
            GOMSlot& s = gom->begin[i];
            if (!s.obj) continue;
            uint32_t goh = i | ((uint32_t)s.gen << 16);
            if (goh == pGOH || goh == vGOH) continue;

            bool hasHp = false;
            bool isPed = false;
            int vehKind = SafeClassifyObject(s.obj, &hasHp, &isPed);

            if (vehKind > 0) {
                ++vehCount;
                if (g_Cfg.noVehicles && vehDelCount < 48) {
                    vehToDelete[vehDelCount++] = goh;
                    continue;
                }
                if (!g_Status.inVehicle) {
                    float m[16] = {};
                    if (SafeReadTransformMatrix(s.obj, m)) {
                        float dx = m[12] - pPos[0];
                        float dy = m[13] - pPos[1];
                        float dz = m[14] - pPos[2];
                        float dist = sqrtf(dx * dx + dy * dy + dz * dz);
                        if (dist < bestDist) {
                            bestDist = dist;
                            bestFound = true;
                            bestIsTank = (vehKind == 2);
                            bestGOH = goh;
                        }
                    }
                }
            } else if (isPed || hasHp) {
                if (isPed) ++pedCount;
                if (hasHp && g_Cfg.noPolice && SafeIsMilitary(goh)) {
                    ++milCount;
                    if (milDisCount < 64) milToDisable[milDisCount++] = goh;
                }
            }
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {}

    for (int i = 0; i < vehDelCount; ++i) SafeCallDeleteObject(vehToDelete[i]);
    for (int i = 0; i < milDisCount; ++i) SafeCallSetBool(fnAiSetCharAIEnabled, milToDisable[i], false);

    g_Status.nearbyFound = bestFound;
    g_Status.nearbyIsTank = bestIsTank;
    g_Status.nearbyDist = bestFound ? bestDist : 0.0f;
    g_Status.nearbyGOH = bestFound ? bestGOH : kInvalidGOH;
    g_Status.activeVehiclesCount = vehCount;
    g_Status.activePedsCount = pedCount;
    g_Status.activeMilitaryCount = milCount;
}

static void TickDriving(float dt, bool gameFocused) {
    uint32_t vGOH = g_drivenVehGOH;
    void* vObj = SafeResolveGOH(vGOH);
    uint32_t pGOH = g_playerGOH;
    void* pObj = const_cast<void*>(g_playerObj);

    if (!vObj || !pObj || !IsValidGOH(pGOH)) {
        ForceExitVehicle();
        return;
    }

    float vMat[16] = {};
    if (!SafeReadTransformMatrix(vObj, vMat)) {
        ForceExitVehicle();
        return;
    }

    g_lastVehPos[0] = vMat[12];
    g_lastVehPos[1] = vMat[13];
    g_lastVehPos[2] = vMat[14];

    float fx = vMat[8], fz = vMat[10];
    float flen = sqrtf(fx * fx + fz * fz);
    if (flen > 0.01f) {
        fx /= flen; fz /= flen;
        g_vehYaw = atan2f(fx, fz);
    } else {
        fx = sinf(g_vehYaw);
        fz = cosf(g_vehYaw);
    }

    float throttle = 0.0f;
    float steer = 0.0f;
    bool brake = false;
    bool boost = false;

    if (gameFocused && !g_Cfg.menuOpen && !g_Cfg.photoMode) {
        if (GetAsyncKeyState('W') & 0x8000) throttle += 1.0f;
        if (GetAsyncKeyState('S') & 0x8000) throttle -= 1.0f;
        if (GetAsyncKeyState('D') & 0x8000) steer += 1.0f;
        if (GetAsyncKeyState('A') & 0x8000) steer -= 1.0f;
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) brake = true;
        if (GetAsyncKeyState(VK_SHIFT) & 0x8000) boost = true;
    }

    float maxSpd = g_Status.isTank ? g_Cfg.tankMaxSpeed : g_Cfg.carMaxSpeed;
    if (boost) maxSpd *= 1.45f;
    float accel = g_Status.isTank ? g_Cfg.vehicleAccel * 0.72f : g_Cfg.vehicleAccel;
    if (boost) accel *= 1.45f;

    if (brake) {
        float damp = 1.0f - dt * 5.5f;
        if (damp < 0.0f) damp = 0.0f;
        g_vehSpeed *= damp;
        if (fabsf(g_vehSpeed) < 0.15f) g_vehSpeed = 0.0f;
    } else if (fabsf(throttle) > 0.01f) {
        g_vehSpeed += throttle * accel * dt;
        float revMax = -maxSpd * 0.45f;
        if (g_vehSpeed > maxSpd) g_vehSpeed = maxSpd;
        if (g_vehSpeed < revMax) g_vehSpeed = revMax;
    } else {
        float drag = 1.0f - dt * 2.1f;
        if (drag < 0.0f) drag = 0.0f;
        g_vehSpeed *= drag;
        if (fabsf(g_vehSpeed) < 0.08f) g_vehSpeed = 0.0f;
    }

    float turnFactor = 1.0f;
    if (g_Status.isTank) {
        turnFactor = 0.75f;
    } else {
        float absSpd = fabsf(g_vehSpeed);
        if (absSpd < 0.4f) turnFactor = 0.0f;
        else {
            turnFactor = absSpd / 10.0f;
            if (turnFactor > 1.0f) turnFactor = 1.0f;
            if (g_vehSpeed < 0.0f) turnFactor = -turnFactor;
        }
    }

    float yawRate = steer * g_Cfg.vehicleTurnRate * turnFactor;

    float curVel[3] = {};
    SafeCallGetVelocity(vGOH, curVel);
    float vy = curVel[1];
    if (vy > 2.5f) vy = 2.5f;

    if (fabsf(g_vehSpeed) > 0.05f || fabsf(throttle) > 0.01f || brake) {
        SafeCallSetLinVel(vGOH, fx * g_vehSpeed, vy, fz * g_vehSpeed);
    }
    SafeCallSetAngVel(vGOH, 0.0f, yawRate, 0.0f);
    SafeCallSetBool(fnAiSetCharAIEnabled, vGOH, false);

    float roofOffset = g_Status.isTank ? 2.4f : 1.75f;
    SafeCallSetBool(fnPhysEnable, pGOH, false);
    SafeWriteTransformPos(pObj, vMat[12], vMat[13] + roofOffset, vMat[14]);
    SafeCallSetVisibility(pGOH, false);
    SafeCallSetGoTimeScale(pGOH, 0.0f);

    g_Status.speed = fabsf(g_vehSpeed);
}

void TickEngine(float dt, bool gameFocused) {
    if (dt < 0.0001f) dt = 0.0001f;
    if (dt > 0.1f) dt = 0.1f;

    if (g_notifTimer > 0.0f) {
        g_notifTimer -= dt;
        if (g_notifTimer < 0.0f) g_notifTimer = 0.0f;
    }

    if (!g_Status.engineReady) return;

    if (g_Cfg.pauseWorld != g_prevPauseWorld) SetPauseWorld(g_Cfg.pauseWorld);
    if (g_Cfg.hideHud != g_prevHideHud) SetHideHud(g_Cfg.hideHud);
    if (g_Cfg.customFov != g_prevCustomFov) {
        ApplyLiveFOV();
        g_prevCustomFov = g_Cfg.customFov;
    }

    if (g_Cfg.photoMode) {
        TickPhotoCam(dt, gameFocused);
    }

    // Time of Day progression when Time Speed Multiplier > 1x (and not locked/paused)
    if (g_todMgr && !g_Cfg.pauseWorld) {
        if (g_Cfg.lockTime) {
            ApplyLockTime(true);
        } else if (g_Cfg.timeSpeed > 1.05f) {
            float curT = g_Cfg.timeOfDay;
            __try {
                float engineT = *(float*)((uint8_t*)g_todMgr + 0x08);
                if (std::isfinite(engineT) && engineT >= 0.0f && engineT <= 24.0f) curT = engineT;
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
            curT += dt * (g_Cfg.timeSpeed * 0.025f);
            ApplyTimeOfDay(curT);
        } else {
            __try {
                float engineT = *(float*)((uint8_t*)g_todMgr + 0x08);
                if (std::isfinite(engineT) && engineT >= 0.0f && engineT <= 24.0f) g_Cfg.timeOfDay = engineT;
            } __except (EXCEPTION_EXECUTE_HANDLER) {}
        }
    }

    uint32_t pGOH = SafeGetPlayerGOH();
    void* pObj = SafeResolveGOH(pGOH);
    g_playerGOH = pGOH;
    g_playerObj = pObj;

    if (!pObj || !IsValidGOH(pGOH)) {
        g_Status.playerValid = false;
        g_Status.nearbyFound = false;
        g_playerSettleTimer = 0.0f;
        g_loggedPlayerSeen = false;
        g_loggedSettled = false;
        g_lastPlayerGOHSeen = kInvalidGOH;
        if (g_Status.inVehicle) {
            g_drivenVehGOH = kInvalidGOH;
            g_drivenVehObj = nullptr;
            g_Status.inVehicle = false;
            g_Status.isTank = false;
        }
        return;
    }

    if (pGOH != g_lastPlayerGOHSeen) {
        g_lastPlayerGOHSeen = pGOH;
        g_playerSettleTimer = 0.0f;
        g_loggedSettled = false;
        g_loggedFirstScan = false;
        if (!g_loggedPlayerSeen) {
            ModLog("Player detected (GOH=0x%08X obj=%p) - waiting for load to settle...", pGOH, pObj);
            g_loggedPlayerSeen = true;
        }
    }

    g_Status.playerValid = true;

    float pMat[16] = {};
    if (SafeReadTransformMatrix(pObj, pMat)) {
        g_Status.playerPos[0] = pMat[12];
        g_Status.playerPos[1] = pMat[13];
        g_Status.playerPos[2] = pMat[14];
    } else {
        g_playerSettleTimer = 0.0f;
        return;
    }

    if (g_playerSettleTimer < 2.0f) {
        g_playerSettleTimer += dt;
        return;
    }
    if (!g_loggedSettled) {
        g_loggedSettled = true;
        ModLog("Player settled at (%.1f, %.1f, %.1f) - activating live features",
            g_Status.playerPos[0], g_Status.playerPos[1], g_Status.playerPos[2]);
    }

    if (g_Cfg.customFov) {
        ApplyLiveFOV();
    }

    g_hpPollTimer -= dt;
    if (g_hpPollTimer <= 0.0f) {
        g_Status.playerHp = SafeCallGetHealth(pGOH);
        g_Status.playerMaxHp = SafeCallGetMaxHealth(pGOH);
        g_hpPollTimer = 0.25f;
    }
    float hp = g_Status.playerHp;
    float maxHp = g_Status.playerMaxHp;

    // God Mode
    if (g_Cfg.godMode) {
        if (!g_prevGodMode) {
            SafeCallSetDamageable(pGOH, false);
            SafeCallSetDamageScale(pGOH, 0.0f);
            SafeCallSetBool(fnSetNoPushback, pGOH, true);
        }
        if (maxHp > 1.0f && hp < maxHp) SafeCallSetHealth(pGOH, maxHp);
    } else if (g_prevGodMode) {
        SafeCallSetDamageable(pGOH, g_Status.inVehicle ? false : true);
        SafeCallSetDamageScale(pGOH, 1.0f);
        SafeCallSetBool(fnSetNoPushback, pGOH, false);
    }
    g_prevGodMode = g_Cfg.godMode;

    // No Police / Disable Army
    if (g_Cfg.noPolice) {
        g_policeTimer -= dt;
        if (!g_prevNoPolice || g_policeTimer <= 0.0f) {
            SafeApplyStrikeTeamState(false);
            SafeCallSetBool(fnAiSetPlayerInvisible, pGOH, true);
            SafeCallSetBool(fnAiSetHostileMilitary, pGOH, false);
            SafeCallSetBool(fnAiSetAllyMilitary, pGOH, true);
            g_policeTimer = 0.75f;
        }
    } else if (g_prevNoPolice) {
        SafeApplyStrikeTeamState(true);
        if (!g_Status.inVehicle) SafeCallSetBool(fnAiSetPlayerInvisible, pGOH, false);
        SafeCallSetBool(fnAiSetAllyMilitary, pGOH, false);
    }
    g_prevNoPolice = g_Cfg.noPolice;

    // No Vehicles (Civilian + Army + Tanks)
    if (g_Cfg.noVehicles) {
        SafeSetTrafficEnabled(false);
    } else if (g_prevNoVehicles) {
        SafeSetTrafficEnabled(true);
    }
    g_prevNoVehicles = g_Cfg.noVehicles;

    // No NPCs / Pedestrians temporarily disabled (engine respawns peds after 3-4 attempts)
    g_Cfg.noNPCs = false;
    g_prevNoNPCs = false;

    if (g_Status.inVehicle && !g_Cfg.pauseWorld) {
        TickDriving(dt, gameFocused);
    }

    g_worldScanTimer -= dt;
    if (g_worldScanTimer <= 0.0f) {
        ScanWorld(g_Status.playerPos);
        if (!g_loggedFirstScan) {
            g_loggedFirstScan = true;
            ModLog("First ScanWorld completed (vehicles=%d, peds=%d, nearby=%d)",
                g_Status.activeVehiclesCount, g_Status.activePedsCount, g_Status.nearbyFound ? 1 : 0);
        }
        g_worldScanTimer = g_Status.inVehicle ? 0.50f : 0.25f;
    }
}

} // namespace Mod
