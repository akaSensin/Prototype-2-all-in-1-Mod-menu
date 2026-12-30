#pragma once
#include <cstdint>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

namespace Mod {

struct Vec3 {
    float x, y, z;
};

struct PostcycleConfig {
    bool  enabled = false;
    float red = 1.0f;            // 0.0 .. 2.0
    float green = 1.0f;          // 0.0 .. 2.0
    float blue = 1.0f;           // 0.0 .. 2.0
    float brightness = 0.0f;     // -0.5 .. 0.5
    float contrast = 1.0f;       // 0.5 .. 2.0
    float saturation = 1.0f;     // 0.0 .. 2.0
    float vignette = 0.0f;       // 0.0 .. 1.0
    float engineExposure = 1.0f; // 0.2 .. 3.0
};

struct Config {
    bool  godMode = false;
    float jumpMultiplier = 1.0f;       // 1.0x .. 10.0x
    float punchMultiplier = 1.0f;      // 1.0x .. 25.0x
    bool  noPolice = false;
    bool  noVehicles = false;          // removes civil + army vehicles/tanks
    bool  noNPCs = false;              // disables ped ambient spawner + despawns peds cleanly
    bool  boostAllNpcDamage = false;

    // Time of Day controls
    float timeOfDay = 12.0f;           // 0.0 .. 24.0 hours
    bool  lockTime = false;
    float timeSpeed = 1.0f;            // 1.0x .. 60.0x

    bool  customFov = false;
    float fovDegrees = 70.0f;          // 45 .. 120 deg
    bool  unlockFps = true;            // remove 60fps VSync lock on startup
    int   fpsLimit = 120;              // smooth frame cap when UnlockFps is ON (0 = uncapped)
    float camOffsetX = 0.0f;           // -3.0 .. +3.0 m (Left / Right)
    bool  fpsCamera = false;           // First-person camera mode
    float fpsHeightOffset = 1.68f;     // 0.8 .. 2.5 m
    float fpsForwardOffset = 0.18f;    // -0.5 .. +1.0 m
    bool  pauseWorld = false;
    bool  hideHud = false;
    bool  photoMode = false;
    float photoCamSpeed = 18.0f;       // m/s

    PostcycleConfig post;

    float carMaxSpeed = 38.0f;         // m/s
    float tankMaxSpeed = 22.0f;        // m/s
    float vehicleAccel = 34.0f;        // m/s^2
    float vehicleTurnRate = 2.15f;     // rad/s
    float enterVehicleRadius = 15.0f;  // meters

    int   language = 0;                // I18n::Lang
    bool  menuOpen = false;
    int   activeTab = 0;               // 0=Player, 1=World, 2=Vehicle, 3=Camera, 4=Postcycle, 5=Update
    int   selectedIndex = 0;
};

struct VehicleStatus {
    bool     inVehicle = false;
    bool     isTank = false;
    uint32_t vehGOH = 0x0000FFFF;
    float    speed = 0.0f;
    bool     nearbyFound = false;
    bool     nearbyIsTank = false;
    float    nearbyDist = 0.0f;
    uint32_t nearbyGOH = 0x0000FFFF;
    int      activeVehiclesCount = 0;
    int      activePedsCount = 0;
    int      activeMilitaryCount = 0;
    bool     playerValid = false;
    bool     engineReady = false;
    bool     sendMsgHooked = false;
    bool     jumpHooked = false;
    bool     fovHooked = false;
    bool     todReady = false;
    bool     screenshotPending = false;
    int      screenshotsSaved = 0;
    float    playerPos[3] = { 0.0f, 0.0f, 0.0f };
    float    playerHp = 0.0f;
    float    playerMaxHp = 0.0f;
};

extern Config g_Cfg;
extern VehicleStatus g_Status;

bool InitEngineHooks(HMODULE engineMod);
void ShutdownEngineHooks();
void TickEngine(float dt, bool gameFocused);
void ToggleVehicleControl();
void ForceExitVehicle();
void ApplyLiveFOV();
void ApplyEngineExposure();
void ApplyTimeOfDay(float hours);
void ApplyLockTime(bool locked);
void ApplyPostcyclePreset(int presetIdx);
bool CopyPostcycleShareCode();
bool PastePostcycleShareCode();
void SetPauseWorld(bool paused);
void SetHideHud(bool hidden);
void SetPhotoMode(bool enabled);
void SetUnlockFps(bool unlock);
void SetFpsCamera(bool enabled);
void ResetCameraSettings();
void LoadSettings();
void SaveSettings();
void RequestScreenshot();
void NotifyStatus(const char* text, float seconds = 2.2f);
const char* GetNotification(float* outAlpha);

} // namespace Mod
