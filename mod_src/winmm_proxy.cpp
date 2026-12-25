#define WIN32_LEAN_AND_MEAN
#include <windows.h>

static HMODULE g_realWinmm = nullptr;

extern "C" FARPROC g_fp_CloseDriver = nullptr;
extern "C" FARPROC g_fp_DefDriverProc = nullptr;
extern "C" FARPROC g_fp_DriverCallback = nullptr;
extern "C" FARPROC g_fp_DrvGetModuleHandle = nullptr;
extern "C" FARPROC g_fp_GetDriverModuleHandle = nullptr;
extern "C" FARPROC g_fp_NotifyCallbackData = nullptr;
extern "C" FARPROC g_fp_OpenDriver = nullptr;
extern "C" FARPROC g_fp_PlaySound = nullptr;
extern "C" FARPROC g_fp_PlaySoundA = nullptr;
extern "C" FARPROC g_fp_PlaySoundW = nullptr;
extern "C" FARPROC g_fp_SendDriverMessage = nullptr;
extern "C" FARPROC g_fp_WOW32DriverCallback = nullptr;
extern "C" FARPROC g_fp_WOW32ResolveMultiMediaHandle = nullptr;
extern "C" FARPROC g_fp_WOWAppExit = nullptr;
extern "C" FARPROC g_fp_aux32Message = nullptr;
extern "C" FARPROC g_fp_auxGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_auxGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_auxGetNumDevs = nullptr;
extern "C" FARPROC g_fp_auxGetVolume = nullptr;
extern "C" FARPROC g_fp_auxOutMessage = nullptr;
extern "C" FARPROC g_fp_auxSetVolume = nullptr;
extern "C" FARPROC g_fp_joy32Message = nullptr;
extern "C" FARPROC g_fp_joyConfigChanged = nullptr;
extern "C" FARPROC g_fp_joyGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_joyGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_joyGetNumDevs = nullptr;
extern "C" FARPROC g_fp_joyGetPos = nullptr;
extern "C" FARPROC g_fp_joyGetPosEx = nullptr;
extern "C" FARPROC g_fp_joyGetThreshold = nullptr;
extern "C" FARPROC g_fp_joyReleaseCapture = nullptr;
extern "C" FARPROC g_fp_joySetCapture = nullptr;
extern "C" FARPROC g_fp_joySetThreshold = nullptr;
extern "C" FARPROC g_fp_mci32Message = nullptr;
extern "C" FARPROC g_fp_mciDriverNotify = nullptr;
extern "C" FARPROC g_fp_mciDriverYield = nullptr;
extern "C" FARPROC g_fp_mciExecute = nullptr;
extern "C" FARPROC g_fp_mciFreeCommandResource = nullptr;
extern "C" FARPROC g_fp_mciGetCreatorTask = nullptr;
extern "C" FARPROC g_fp_mciGetDeviceIDA = nullptr;
extern "C" FARPROC g_fp_mciGetDeviceIDFromElementIDA = nullptr;
extern "C" FARPROC g_fp_mciGetDeviceIDFromElementIDW = nullptr;
extern "C" FARPROC g_fp_mciGetDeviceIDW = nullptr;
extern "C" FARPROC g_fp_mciGetDriverData = nullptr;
extern "C" FARPROC g_fp_mciGetErrorStringA = nullptr;
extern "C" FARPROC g_fp_mciGetErrorStringW = nullptr;
extern "C" FARPROC g_fp_mciGetYieldProc = nullptr;
extern "C" FARPROC g_fp_mciLoadCommandResource = nullptr;
extern "C" FARPROC g_fp_mciSendCommandA = nullptr;
extern "C" FARPROC g_fp_mciSendCommandW = nullptr;
extern "C" FARPROC g_fp_mciSendStringA = nullptr;
extern "C" FARPROC g_fp_mciSendStringW = nullptr;
extern "C" FARPROC g_fp_mciSetDriverData = nullptr;
extern "C" FARPROC g_fp_mciSetYieldProc = nullptr;
extern "C" FARPROC g_fp_mid32Message = nullptr;
extern "C" FARPROC g_fp_midiConnect = nullptr;
extern "C" FARPROC g_fp_midiDisconnect = nullptr;
extern "C" FARPROC g_fp_midiInAddBuffer = nullptr;
extern "C" FARPROC g_fp_midiInClose = nullptr;
extern "C" FARPROC g_fp_midiInGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_midiInGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_midiInGetErrorTextA = nullptr;
extern "C" FARPROC g_fp_midiInGetErrorTextW = nullptr;
extern "C" FARPROC g_fp_midiInGetID = nullptr;
extern "C" FARPROC g_fp_midiInGetNumDevs = nullptr;
extern "C" FARPROC g_fp_midiInMessage = nullptr;
extern "C" FARPROC g_fp_midiInOpen = nullptr;
extern "C" FARPROC g_fp_midiInPrepareHeader = nullptr;
extern "C" FARPROC g_fp_midiInReset = nullptr;
extern "C" FARPROC g_fp_midiInStart = nullptr;
extern "C" FARPROC g_fp_midiInStop = nullptr;
extern "C" FARPROC g_fp_midiInUnprepareHeader = nullptr;
extern "C" FARPROC g_fp_midiOutCacheDrumPatches = nullptr;
extern "C" FARPROC g_fp_midiOutCachePatches = nullptr;
extern "C" FARPROC g_fp_midiOutClose = nullptr;
extern "C" FARPROC g_fp_midiOutGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_midiOutGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_midiOutGetErrorTextA = nullptr;
extern "C" FARPROC g_fp_midiOutGetErrorTextW = nullptr;
extern "C" FARPROC g_fp_midiOutGetID = nullptr;
extern "C" FARPROC g_fp_midiOutGetNumDevs = nullptr;
extern "C" FARPROC g_fp_midiOutGetVolume = nullptr;
extern "C" FARPROC g_fp_midiOutLongMsg = nullptr;
extern "C" FARPROC g_fp_midiOutMessage = nullptr;
extern "C" FARPROC g_fp_midiOutOpen = nullptr;
extern "C" FARPROC g_fp_midiOutPrepareHeader = nullptr;
extern "C" FARPROC g_fp_midiOutReset = nullptr;
extern "C" FARPROC g_fp_midiOutSetVolume = nullptr;
extern "C" FARPROC g_fp_midiOutShortMsg = nullptr;
extern "C" FARPROC g_fp_midiOutUnprepareHeader = nullptr;
extern "C" FARPROC g_fp_midiStreamClose = nullptr;
extern "C" FARPROC g_fp_midiStreamOpen = nullptr;
extern "C" FARPROC g_fp_midiStreamOut = nullptr;
extern "C" FARPROC g_fp_midiStreamPause = nullptr;
extern "C" FARPROC g_fp_midiStreamPosition = nullptr;
extern "C" FARPROC g_fp_midiStreamProperty = nullptr;
extern "C" FARPROC g_fp_midiStreamRestart = nullptr;
extern "C" FARPROC g_fp_midiStreamStop = nullptr;
extern "C" FARPROC g_fp_mixerClose = nullptr;
extern "C" FARPROC g_fp_mixerGetControlDetailsA = nullptr;
extern "C" FARPROC g_fp_mixerGetControlDetailsW = nullptr;
extern "C" FARPROC g_fp_mixerGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_mixerGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_mixerGetID = nullptr;
extern "C" FARPROC g_fp_mixerGetLineControlsA = nullptr;
extern "C" FARPROC g_fp_mixerGetLineControlsW = nullptr;
extern "C" FARPROC g_fp_mixerGetLineInfoA = nullptr;
extern "C" FARPROC g_fp_mixerGetLineInfoW = nullptr;
extern "C" FARPROC g_fp_mixerGetNumDevs = nullptr;
extern "C" FARPROC g_fp_mixerMessage = nullptr;
extern "C" FARPROC g_fp_mixerOpen = nullptr;
extern "C" FARPROC g_fp_mixerSetControlDetails = nullptr;
extern "C" FARPROC g_fp_mmDrvInstall = nullptr;
extern "C" FARPROC g_fp_mmGetCurrentTask = nullptr;
extern "C" FARPROC g_fp_mmTaskBlock = nullptr;
extern "C" FARPROC g_fp_mmTaskCreate = nullptr;
extern "C" FARPROC g_fp_mmTaskSignal = nullptr;
extern "C" FARPROC g_fp_mmTaskYield = nullptr;
extern "C" FARPROC g_fp_mmioAdvance = nullptr;
extern "C" FARPROC g_fp_mmioAscend = nullptr;
extern "C" FARPROC g_fp_mmioClose = nullptr;
extern "C" FARPROC g_fp_mmioCreateChunk = nullptr;
extern "C" FARPROC g_fp_mmioDescend = nullptr;
extern "C" FARPROC g_fp_mmioFlush = nullptr;
extern "C" FARPROC g_fp_mmioGetInfo = nullptr;
extern "C" FARPROC g_fp_mmioInstallIOProcA = nullptr;
extern "C" FARPROC g_fp_mmioInstallIOProcW = nullptr;
extern "C" FARPROC g_fp_mmioOpenA = nullptr;
extern "C" FARPROC g_fp_mmioOpenW = nullptr;
extern "C" FARPROC g_fp_mmioRead = nullptr;
extern "C" FARPROC g_fp_mmioRenameA = nullptr;
extern "C" FARPROC g_fp_mmioRenameW = nullptr;
extern "C" FARPROC g_fp_mmioSeek = nullptr;
extern "C" FARPROC g_fp_mmioSendMessage = nullptr;
extern "C" FARPROC g_fp_mmioSetBuffer = nullptr;
extern "C" FARPROC g_fp_mmioSetInfo = nullptr;
extern "C" FARPROC g_fp_mmioStringToFOURCCA = nullptr;
extern "C" FARPROC g_fp_mmioStringToFOURCCW = nullptr;
extern "C" FARPROC g_fp_mmioWrite = nullptr;
extern "C" FARPROC g_fp_mmsystemGetVersion = nullptr;
extern "C" FARPROC g_fp_mod32Message = nullptr;
extern "C" FARPROC g_fp_mxd32Message = nullptr;
extern "C" FARPROC g_fp_sndPlaySoundA = nullptr;
extern "C" FARPROC g_fp_sndPlaySoundW = nullptr;
extern "C" FARPROC g_fp_tid32Message = nullptr;
extern "C" FARPROC g_fp_timeBeginPeriod = nullptr;
extern "C" FARPROC g_fp_timeEndPeriod = nullptr;
extern "C" FARPROC g_fp_timeGetDevCaps = nullptr;
extern "C" FARPROC g_fp_timeGetSystemTime = nullptr;
extern "C" FARPROC g_fp_timeGetTime = nullptr;
extern "C" FARPROC g_fp_timeKillEvent = nullptr;
extern "C" FARPROC g_fp_timeSetEvent = nullptr;
extern "C" FARPROC g_fp_waveInAddBuffer = nullptr;
extern "C" FARPROC g_fp_waveInClose = nullptr;
extern "C" FARPROC g_fp_waveInGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_waveInGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_waveInGetErrorTextA = nullptr;
extern "C" FARPROC g_fp_waveInGetErrorTextW = nullptr;
extern "C" FARPROC g_fp_waveInGetID = nullptr;
extern "C" FARPROC g_fp_waveInGetNumDevs = nullptr;
extern "C" FARPROC g_fp_waveInGetPosition = nullptr;
extern "C" FARPROC g_fp_waveInMessage = nullptr;
extern "C" FARPROC g_fp_waveInOpen = nullptr;
extern "C" FARPROC g_fp_waveInPrepareHeader = nullptr;
extern "C" FARPROC g_fp_waveInReset = nullptr;
extern "C" FARPROC g_fp_waveInStart = nullptr;
extern "C" FARPROC g_fp_waveInStop = nullptr;
extern "C" FARPROC g_fp_waveInUnprepareHeader = nullptr;
extern "C" FARPROC g_fp_waveOutBreakLoop = nullptr;
extern "C" FARPROC g_fp_waveOutClose = nullptr;
extern "C" FARPROC g_fp_waveOutGetDevCapsA = nullptr;
extern "C" FARPROC g_fp_waveOutGetDevCapsW = nullptr;
extern "C" FARPROC g_fp_waveOutGetErrorTextA = nullptr;
extern "C" FARPROC g_fp_waveOutGetErrorTextW = nullptr;
extern "C" FARPROC g_fp_waveOutGetID = nullptr;
extern "C" FARPROC g_fp_waveOutGetNumDevs = nullptr;
extern "C" FARPROC g_fp_waveOutGetPitch = nullptr;
extern "C" FARPROC g_fp_waveOutGetPlaybackRate = nullptr;
extern "C" FARPROC g_fp_waveOutGetPosition = nullptr;
extern "C" FARPROC g_fp_waveOutGetVolume = nullptr;
extern "C" FARPROC g_fp_waveOutMessage = nullptr;
extern "C" FARPROC g_fp_waveOutOpen = nullptr;
extern "C" FARPROC g_fp_waveOutPause = nullptr;
extern "C" FARPROC g_fp_waveOutPrepareHeader = nullptr;
extern "C" FARPROC g_fp_waveOutReset = nullptr;
extern "C" FARPROC g_fp_waveOutRestart = nullptr;
extern "C" FARPROC g_fp_waveOutSetPitch = nullptr;
extern "C" FARPROC g_fp_waveOutSetPlaybackRate = nullptr;
extern "C" FARPROC g_fp_waveOutSetVolume = nullptr;
extern "C" FARPROC g_fp_waveOutUnprepareHeader = nullptr;
extern "C" FARPROC g_fp_waveOutWrite = nullptr;
extern "C" FARPROC g_fp_wid32Message = nullptr;
extern "C" FARPROC g_fp_wod32Message = nullptr;

void InitWinmmProxy() {
    if (g_realWinmm) return;
    wchar_t sysDir[MAX_PATH] = {};
    GetSystemDirectoryW(sysDir, MAX_PATH);
    wchar_t path[MAX_PATH] = {};
    wsprintfW(path, L"%s\\winmm.dll", sysDir);
    g_realWinmm = LoadLibraryW(path);
    if (!g_realWinmm) return;
    g_fp_CloseDriver = GetProcAddress(g_realWinmm, "CloseDriver");
    g_fp_DefDriverProc = GetProcAddress(g_realWinmm, "DefDriverProc");
    g_fp_DriverCallback = GetProcAddress(g_realWinmm, "DriverCallback");
    g_fp_DrvGetModuleHandle = GetProcAddress(g_realWinmm, "DrvGetModuleHandle");
    g_fp_GetDriverModuleHandle = GetProcAddress(g_realWinmm, "GetDriverModuleHandle");
    g_fp_NotifyCallbackData = GetProcAddress(g_realWinmm, "NotifyCallbackData");
    g_fp_OpenDriver = GetProcAddress(g_realWinmm, "OpenDriver");
    g_fp_PlaySound = GetProcAddress(g_realWinmm, "PlaySound");
    g_fp_PlaySoundA = GetProcAddress(g_realWinmm, "PlaySoundA");
    g_fp_PlaySoundW = GetProcAddress(g_realWinmm, "PlaySoundW");
    g_fp_SendDriverMessage = GetProcAddress(g_realWinmm, "SendDriverMessage");
    g_fp_WOW32DriverCallback = GetProcAddress(g_realWinmm, "WOW32DriverCallback");
    g_fp_WOW32ResolveMultiMediaHandle = GetProcAddress(g_realWinmm, "WOW32ResolveMultiMediaHandle");
    g_fp_WOWAppExit = GetProcAddress(g_realWinmm, "WOWAppExit");
    g_fp_aux32Message = GetProcAddress(g_realWinmm, "aux32Message");
    g_fp_auxGetDevCapsA = GetProcAddress(g_realWinmm, "auxGetDevCapsA");
    g_fp_auxGetDevCapsW = GetProcAddress(g_realWinmm, "auxGetDevCapsW");
    g_fp_auxGetNumDevs = GetProcAddress(g_realWinmm, "auxGetNumDevs");
    g_fp_auxGetVolume = GetProcAddress(g_realWinmm, "auxGetVolume");
    g_fp_auxOutMessage = GetProcAddress(g_realWinmm, "auxOutMessage");
    g_fp_auxSetVolume = GetProcAddress(g_realWinmm, "auxSetVolume");
    g_fp_joy32Message = GetProcAddress(g_realWinmm, "joy32Message");
    g_fp_joyConfigChanged = GetProcAddress(g_realWinmm, "joyConfigChanged");
    g_fp_joyGetDevCapsA = GetProcAddress(g_realWinmm, "joyGetDevCapsA");
    g_fp_joyGetDevCapsW = GetProcAddress(g_realWinmm, "joyGetDevCapsW");
    g_fp_joyGetNumDevs = GetProcAddress(g_realWinmm, "joyGetNumDevs");
    g_fp_joyGetPos = GetProcAddress(g_realWinmm, "joyGetPos");
    g_fp_joyGetPosEx = GetProcAddress(g_realWinmm, "joyGetPosEx");
    g_fp_joyGetThreshold = GetProcAddress(g_realWinmm, "joyGetThreshold");
    g_fp_joyReleaseCapture = GetProcAddress(g_realWinmm, "joyReleaseCapture");
    g_fp_joySetCapture = GetProcAddress(g_realWinmm, "joySetCapture");
    g_fp_joySetThreshold = GetProcAddress(g_realWinmm, "joySetThreshold");
    g_fp_mci32Message = GetProcAddress(g_realWinmm, "mci32Message");
    g_fp_mciDriverNotify = GetProcAddress(g_realWinmm, "mciDriverNotify");
    g_fp_mciDriverYield = GetProcAddress(g_realWinmm, "mciDriverYield");
    g_fp_mciExecute = GetProcAddress(g_realWinmm, "mciExecute");
    g_fp_mciFreeCommandResource = GetProcAddress(g_realWinmm, "mciFreeCommandResource");
    g_fp_mciGetCreatorTask = GetProcAddress(g_realWinmm, "mciGetCreatorTask");
    g_fp_mciGetDeviceIDA = GetProcAddress(g_realWinmm, "mciGetDeviceIDA");
    g_fp_mciGetDeviceIDFromElementIDA = GetProcAddress(g_realWinmm, "mciGetDeviceIDFromElementIDA");
    g_fp_mciGetDeviceIDFromElementIDW = GetProcAddress(g_realWinmm, "mciGetDeviceIDFromElementIDW");
    g_fp_mciGetDeviceIDW = GetProcAddress(g_realWinmm, "mciGetDeviceIDW");
    g_fp_mciGetDriverData = GetProcAddress(g_realWinmm, "mciGetDriverData");
    g_fp_mciGetErrorStringA = GetProcAddress(g_realWinmm, "mciGetErrorStringA");
    g_fp_mciGetErrorStringW = GetProcAddress(g_realWinmm, "mciGetErrorStringW");
    g_fp_mciGetYieldProc = GetProcAddress(g_realWinmm, "mciGetYieldProc");
    g_fp_mciLoadCommandResource = GetProcAddress(g_realWinmm, "mciLoadCommandResource");
    g_fp_mciSendCommandA = GetProcAddress(g_realWinmm, "mciSendCommandA");
    g_fp_mciSendCommandW = GetProcAddress(g_realWinmm, "mciSendCommandW");
    g_fp_mciSendStringA = GetProcAddress(g_realWinmm, "mciSendStringA");
    g_fp_mciSendStringW = GetProcAddress(g_realWinmm, "mciSendStringW");
    g_fp_mciSetDriverData = GetProcAddress(g_realWinmm, "mciSetDriverData");
    g_fp_mciSetYieldProc = GetProcAddress(g_realWinmm, "mciSetYieldProc");
    g_fp_mid32Message = GetProcAddress(g_realWinmm, "mid32Message");
    g_fp_midiConnect = GetProcAddress(g_realWinmm, "midiConnect");
    g_fp_midiDisconnect = GetProcAddress(g_realWinmm, "midiDisconnect");
    g_fp_midiInAddBuffer = GetProcAddress(g_realWinmm, "midiInAddBuffer");
    g_fp_midiInClose = GetProcAddress(g_realWinmm, "midiInClose");
    g_fp_midiInGetDevCapsA = GetProcAddress(g_realWinmm, "midiInGetDevCapsA");
    g_fp_midiInGetDevCapsW = GetProcAddress(g_realWinmm, "midiInGetDevCapsW");
    g_fp_midiInGetErrorTextA = GetProcAddress(g_realWinmm, "midiInGetErrorTextA");
    g_fp_midiInGetErrorTextW = GetProcAddress(g_realWinmm, "midiInGetErrorTextW");
    g_fp_midiInGetID = GetProcAddress(g_realWinmm, "midiInGetID");
    g_fp_midiInGetNumDevs = GetProcAddress(g_realWinmm, "midiInGetNumDevs");
    g_fp_midiInMessage = GetProcAddress(g_realWinmm, "midiInMessage");
    g_fp_midiInOpen = GetProcAddress(g_realWinmm, "midiInOpen");
    g_fp_midiInPrepareHeader = GetProcAddress(g_realWinmm, "midiInPrepareHeader");
    g_fp_midiInReset = GetProcAddress(g_realWinmm, "midiInReset");
    g_fp_midiInStart = GetProcAddress(g_realWinmm, "midiInStart");
    g_fp_midiInStop = GetProcAddress(g_realWinmm, "midiInStop");
    g_fp_midiInUnprepareHeader = GetProcAddress(g_realWinmm, "midiInUnprepareHeader");
    g_fp_midiOutCacheDrumPatches = GetProcAddress(g_realWinmm, "midiOutCacheDrumPatches");
    g_fp_midiOutCachePatches = GetProcAddress(g_realWinmm, "midiOutCachePatches");
    g_fp_midiOutClose = GetProcAddress(g_realWinmm, "midiOutClose");
    g_fp_midiOutGetDevCapsA = GetProcAddress(g_realWinmm, "midiOutGetDevCapsA");
    g_fp_midiOutGetDevCapsW = GetProcAddress(g_realWinmm, "midiOutGetDevCapsW");
    g_fp_midiOutGetErrorTextA = GetProcAddress(g_realWinmm, "midiOutGetErrorTextA");
    g_fp_midiOutGetErrorTextW = GetProcAddress(g_realWinmm, "midiOutGetErrorTextW");
    g_fp_midiOutGetID = GetProcAddress(g_realWinmm, "midiOutGetID");
    g_fp_midiOutGetNumDevs = GetProcAddress(g_realWinmm, "midiOutGetNumDevs");
    g_fp_midiOutGetVolume = GetProcAddress(g_realWinmm, "midiOutGetVolume");
    g_fp_midiOutLongMsg = GetProcAddress(g_realWinmm, "midiOutLongMsg");
    g_fp_midiOutMessage = GetProcAddress(g_realWinmm, "midiOutMessage");
    g_fp_midiOutOpen = GetProcAddress(g_realWinmm, "midiOutOpen");
    g_fp_midiOutPrepareHeader = GetProcAddress(g_realWinmm, "midiOutPrepareHeader");
    g_fp_midiOutReset = GetProcAddress(g_realWinmm, "midiOutReset");
    g_fp_midiOutSetVolume = GetProcAddress(g_realWinmm, "midiOutSetVolume");
    g_fp_midiOutShortMsg = GetProcAddress(g_realWinmm, "midiOutShortMsg");
    g_fp_midiOutUnprepareHeader = GetProcAddress(g_realWinmm, "midiOutUnprepareHeader");
    g_fp_midiStreamClose = GetProcAddress(g_realWinmm, "midiStreamClose");
    g_fp_midiStreamOpen = GetProcAddress(g_realWinmm, "midiStreamOpen");
    g_fp_midiStreamOut = GetProcAddress(g_realWinmm, "midiStreamOut");
    g_fp_midiStreamPause = GetProcAddress(g_realWinmm, "midiStreamPause");
    g_fp_midiStreamPosition = GetProcAddress(g_realWinmm, "midiStreamPosition");
    g_fp_midiStreamProperty = GetProcAddress(g_realWinmm, "midiStreamProperty");
    g_fp_midiStreamRestart = GetProcAddress(g_realWinmm, "midiStreamRestart");
    g_fp_midiStreamStop = GetProcAddress(g_realWinmm, "midiStreamStop");
    g_fp_mixerClose = GetProcAddress(g_realWinmm, "mixerClose");
    g_fp_mixerGetControlDetailsA = GetProcAddress(g_realWinmm, "mixerGetControlDetailsA");
    g_fp_mixerGetControlDetailsW = GetProcAddress(g_realWinmm, "mixerGetControlDetailsW");
    g_fp_mixerGetDevCapsA = GetProcAddress(g_realWinmm, "mixerGetDevCapsA");
    g_fp_mixerGetDevCapsW = GetProcAddress(g_realWinmm, "mixerGetDevCapsW");
    g_fp_mixerGetID = GetProcAddress(g_realWinmm, "mixerGetID");
    g_fp_mixerGetLineControlsA = GetProcAddress(g_realWinmm, "mixerGetLineControlsA");
    g_fp_mixerGetLineControlsW = GetProcAddress(g_realWinmm, "mixerGetLineControlsW");
    g_fp_mixerGetLineInfoA = GetProcAddress(g_realWinmm, "mixerGetLineInfoA");
    g_fp_mixerGetLineInfoW = GetProcAddress(g_realWinmm, "mixerGetLineInfoW");
    g_fp_mixerGetNumDevs = GetProcAddress(g_realWinmm, "mixerGetNumDevs");
    g_fp_mixerMessage = GetProcAddress(g_realWinmm, "mixerMessage");
    g_fp_mixerOpen = GetProcAddress(g_realWinmm, "mixerOpen");
    g_fp_mixerSetControlDetails = GetProcAddress(g_realWinmm, "mixerSetControlDetails");
    g_fp_mmDrvInstall = GetProcAddress(g_realWinmm, "mmDrvInstall");
    g_fp_mmGetCurrentTask = GetProcAddress(g_realWinmm, "mmGetCurrentTask");
    g_fp_mmTaskBlock = GetProcAddress(g_realWinmm, "mmTaskBlock");
    g_fp_mmTaskCreate = GetProcAddress(g_realWinmm, "mmTaskCreate");
    g_fp_mmTaskSignal = GetProcAddress(g_realWinmm, "mmTaskSignal");
    g_fp_mmTaskYield = GetProcAddress(g_realWinmm, "mmTaskYield");
    g_fp_mmioAdvance = GetProcAddress(g_realWinmm, "mmioAdvance");
    g_fp_mmioAscend = GetProcAddress(g_realWinmm, "mmioAscend");
    g_fp_mmioClose = GetProcAddress(g_realWinmm, "mmioClose");
    g_fp_mmioCreateChunk = GetProcAddress(g_realWinmm, "mmioCreateChunk");
    g_fp_mmioDescend = GetProcAddress(g_realWinmm, "mmioDescend");
    g_fp_mmioFlush = GetProcAddress(g_realWinmm, "mmioFlush");
    g_fp_mmioGetInfo = GetProcAddress(g_realWinmm, "mmioGetInfo");
    g_fp_mmioInstallIOProcA = GetProcAddress(g_realWinmm, "mmioInstallIOProcA");
    g_fp_mmioInstallIOProcW = GetProcAddress(g_realWinmm, "mmioInstallIOProcW");
    g_fp_mmioOpenA = GetProcAddress(g_realWinmm, "mmioOpenA");
    g_fp_mmioOpenW = GetProcAddress(g_realWinmm, "mmioOpenW");
    g_fp_mmioRead = GetProcAddress(g_realWinmm, "mmioRead");
    g_fp_mmioRenameA = GetProcAddress(g_realWinmm, "mmioRenameA");
    g_fp_mmioRenameW = GetProcAddress(g_realWinmm, "mmioRenameW");
    g_fp_mmioSeek = GetProcAddress(g_realWinmm, "mmioSeek");
    g_fp_mmioSendMessage = GetProcAddress(g_realWinmm, "mmioSendMessage");
    g_fp_mmioSetBuffer = GetProcAddress(g_realWinmm, "mmioSetBuffer");
    g_fp_mmioSetInfo = GetProcAddress(g_realWinmm, "mmioSetInfo");
    g_fp_mmioStringToFOURCCA = GetProcAddress(g_realWinmm, "mmioStringToFOURCCA");
    g_fp_mmioStringToFOURCCW = GetProcAddress(g_realWinmm, "mmioStringToFOURCCW");
    g_fp_mmioWrite = GetProcAddress(g_realWinmm, "mmioWrite");
    g_fp_mmsystemGetVersion = GetProcAddress(g_realWinmm, "mmsystemGetVersion");
    g_fp_mod32Message = GetProcAddress(g_realWinmm, "mod32Message");
    g_fp_mxd32Message = GetProcAddress(g_realWinmm, "mxd32Message");
    g_fp_sndPlaySoundA = GetProcAddress(g_realWinmm, "sndPlaySoundA");
    g_fp_sndPlaySoundW = GetProcAddress(g_realWinmm, "sndPlaySoundW");
    g_fp_tid32Message = GetProcAddress(g_realWinmm, "tid32Message");
    g_fp_timeBeginPeriod = GetProcAddress(g_realWinmm, "timeBeginPeriod");
    g_fp_timeEndPeriod = GetProcAddress(g_realWinmm, "timeEndPeriod");
    g_fp_timeGetDevCaps = GetProcAddress(g_realWinmm, "timeGetDevCaps");
    g_fp_timeGetSystemTime = GetProcAddress(g_realWinmm, "timeGetSystemTime");
    g_fp_timeGetTime = GetProcAddress(g_realWinmm, "timeGetTime");
    g_fp_timeKillEvent = GetProcAddress(g_realWinmm, "timeKillEvent");
    g_fp_timeSetEvent = GetProcAddress(g_realWinmm, "timeSetEvent");
    g_fp_waveInAddBuffer = GetProcAddress(g_realWinmm, "waveInAddBuffer");
    g_fp_waveInClose = GetProcAddress(g_realWinmm, "waveInClose");
    g_fp_waveInGetDevCapsA = GetProcAddress(g_realWinmm, "waveInGetDevCapsA");
    g_fp_waveInGetDevCapsW = GetProcAddress(g_realWinmm, "waveInGetDevCapsW");
    g_fp_waveInGetErrorTextA = GetProcAddress(g_realWinmm, "waveInGetErrorTextA");
    g_fp_waveInGetErrorTextW = GetProcAddress(g_realWinmm, "waveInGetErrorTextW");
    g_fp_waveInGetID = GetProcAddress(g_realWinmm, "waveInGetID");
    g_fp_waveInGetNumDevs = GetProcAddress(g_realWinmm, "waveInGetNumDevs");
    g_fp_waveInGetPosition = GetProcAddress(g_realWinmm, "waveInGetPosition");
    g_fp_waveInMessage = GetProcAddress(g_realWinmm, "waveInMessage");
    g_fp_waveInOpen = GetProcAddress(g_realWinmm, "waveInOpen");
    g_fp_waveInPrepareHeader = GetProcAddress(g_realWinmm, "waveInPrepareHeader");
    g_fp_waveInReset = GetProcAddress(g_realWinmm, "waveInReset");
    g_fp_waveInStart = GetProcAddress(g_realWinmm, "waveInStart");
    g_fp_waveInStop = GetProcAddress(g_realWinmm, "waveInStop");
    g_fp_waveInUnprepareHeader = GetProcAddress(g_realWinmm, "waveInUnprepareHeader");
    g_fp_waveOutBreakLoop = GetProcAddress(g_realWinmm, "waveOutBreakLoop");
    g_fp_waveOutClose = GetProcAddress(g_realWinmm, "waveOutClose");
    g_fp_waveOutGetDevCapsA = GetProcAddress(g_realWinmm, "waveOutGetDevCapsA");
    g_fp_waveOutGetDevCapsW = GetProcAddress(g_realWinmm, "waveOutGetDevCapsW");
    g_fp_waveOutGetErrorTextA = GetProcAddress(g_realWinmm, "waveOutGetErrorTextA");
    g_fp_waveOutGetErrorTextW = GetProcAddress(g_realWinmm, "waveOutGetErrorTextW");
    g_fp_waveOutGetID = GetProcAddress(g_realWinmm, "waveOutGetID");
    g_fp_waveOutGetNumDevs = GetProcAddress(g_realWinmm, "waveOutGetNumDevs");
    g_fp_waveOutGetPitch = GetProcAddress(g_realWinmm, "waveOutGetPitch");
    g_fp_waveOutGetPlaybackRate = GetProcAddress(g_realWinmm, "waveOutGetPlaybackRate");
    g_fp_waveOutGetPosition = GetProcAddress(g_realWinmm, "waveOutGetPosition");
    g_fp_waveOutGetVolume = GetProcAddress(g_realWinmm, "waveOutGetVolume");
    g_fp_waveOutMessage = GetProcAddress(g_realWinmm, "waveOutMessage");
    g_fp_waveOutOpen = GetProcAddress(g_realWinmm, "waveOutOpen");
    g_fp_waveOutPause = GetProcAddress(g_realWinmm, "waveOutPause");
    g_fp_waveOutPrepareHeader = GetProcAddress(g_realWinmm, "waveOutPrepareHeader");
    g_fp_waveOutReset = GetProcAddress(g_realWinmm, "waveOutReset");
    g_fp_waveOutRestart = GetProcAddress(g_realWinmm, "waveOutRestart");
    g_fp_waveOutSetPitch = GetProcAddress(g_realWinmm, "waveOutSetPitch");
    g_fp_waveOutSetPlaybackRate = GetProcAddress(g_realWinmm, "waveOutSetPlaybackRate");
    g_fp_waveOutSetVolume = GetProcAddress(g_realWinmm, "waveOutSetVolume");
    g_fp_waveOutUnprepareHeader = GetProcAddress(g_realWinmm, "waveOutUnprepareHeader");
    g_fp_waveOutWrite = GetProcAddress(g_realWinmm, "waveOutWrite");
    g_fp_wid32Message = GetProcAddress(g_realWinmm, "wid32Message");
    g_fp_wod32Message = GetProcAddress(g_realWinmm, "wod32Message");
}

void FreeWinmmProxy() {
    if (g_realWinmm) { FreeLibrary(g_realWinmm); g_realWinmm = nullptr; }
}

extern "C" __declspec(naked) void _p2proxy_CloseDriver() { __asm { jmp dword ptr [g_fp_CloseDriver] } }
extern "C" __declspec(naked) void _p2proxy_DefDriverProc() { __asm { jmp dword ptr [g_fp_DefDriverProc] } }
extern "C" __declspec(naked) void _p2proxy_DriverCallback() { __asm { jmp dword ptr [g_fp_DriverCallback] } }
extern "C" __declspec(naked) void _p2proxy_DrvGetModuleHandle() { __asm { jmp dword ptr [g_fp_DrvGetModuleHandle] } }
extern "C" __declspec(naked) void _p2proxy_GetDriverModuleHandle() { __asm { jmp dword ptr [g_fp_GetDriverModuleHandle] } }
extern "C" __declspec(naked) void _p2proxy_NotifyCallbackData() { __asm { jmp dword ptr [g_fp_NotifyCallbackData] } }
extern "C" __declspec(naked) void _p2proxy_OpenDriver() { __asm { jmp dword ptr [g_fp_OpenDriver] } }
extern "C" __declspec(naked) void _p2proxy_PlaySound() { __asm { jmp dword ptr [g_fp_PlaySound] } }
extern "C" __declspec(naked) void _p2proxy_PlaySoundA() { __asm { jmp dword ptr [g_fp_PlaySoundA] } }
extern "C" __declspec(naked) void _p2proxy_PlaySoundW() { __asm { jmp dword ptr [g_fp_PlaySoundW] } }
extern "C" __declspec(naked) void _p2proxy_SendDriverMessage() { __asm { jmp dword ptr [g_fp_SendDriverMessage] } }
extern "C" __declspec(naked) void _p2proxy_WOW32DriverCallback() { __asm { jmp dword ptr [g_fp_WOW32DriverCallback] } }
extern "C" __declspec(naked) void _p2proxy_WOW32ResolveMultiMediaHandle() { __asm { jmp dword ptr [g_fp_WOW32ResolveMultiMediaHandle] } }
extern "C" __declspec(naked) void _p2proxy_WOWAppExit() { __asm { jmp dword ptr [g_fp_WOWAppExit] } }
extern "C" __declspec(naked) void _p2proxy_aux32Message() { __asm { jmp dword ptr [g_fp_aux32Message] } }
extern "C" __declspec(naked) void _p2proxy_auxGetDevCapsA() { __asm { jmp dword ptr [g_fp_auxGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_auxGetDevCapsW() { __asm { jmp dword ptr [g_fp_auxGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_auxGetNumDevs() { __asm { jmp dword ptr [g_fp_auxGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_auxGetVolume() { __asm { jmp dword ptr [g_fp_auxGetVolume] } }
extern "C" __declspec(naked) void _p2proxy_auxOutMessage() { __asm { jmp dword ptr [g_fp_auxOutMessage] } }
extern "C" __declspec(naked) void _p2proxy_auxSetVolume() { __asm { jmp dword ptr [g_fp_auxSetVolume] } }
extern "C" __declspec(naked) void _p2proxy_joy32Message() { __asm { jmp dword ptr [g_fp_joy32Message] } }
extern "C" __declspec(naked) void _p2proxy_joyConfigChanged() { __asm { jmp dword ptr [g_fp_joyConfigChanged] } }
extern "C" __declspec(naked) void _p2proxy_joyGetDevCapsA() { __asm { jmp dword ptr [g_fp_joyGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_joyGetDevCapsW() { __asm { jmp dword ptr [g_fp_joyGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_joyGetNumDevs() { __asm { jmp dword ptr [g_fp_joyGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_joyGetPos() { __asm { jmp dword ptr [g_fp_joyGetPos] } }
extern "C" __declspec(naked) void _p2proxy_joyGetPosEx() { __asm { jmp dword ptr [g_fp_joyGetPosEx] } }
extern "C" __declspec(naked) void _p2proxy_joyGetThreshold() { __asm { jmp dword ptr [g_fp_joyGetThreshold] } }
extern "C" __declspec(naked) void _p2proxy_joyReleaseCapture() { __asm { jmp dword ptr [g_fp_joyReleaseCapture] } }
extern "C" __declspec(naked) void _p2proxy_joySetCapture() { __asm { jmp dword ptr [g_fp_joySetCapture] } }
extern "C" __declspec(naked) void _p2proxy_joySetThreshold() { __asm { jmp dword ptr [g_fp_joySetThreshold] } }
extern "C" __declspec(naked) void _p2proxy_mci32Message() { __asm { jmp dword ptr [g_fp_mci32Message] } }
extern "C" __declspec(naked) void _p2proxy_mciDriverNotify() { __asm { jmp dword ptr [g_fp_mciDriverNotify] } }
extern "C" __declspec(naked) void _p2proxy_mciDriverYield() { __asm { jmp dword ptr [g_fp_mciDriverYield] } }
extern "C" __declspec(naked) void _p2proxy_mciExecute() { __asm { jmp dword ptr [g_fp_mciExecute] } }
extern "C" __declspec(naked) void _p2proxy_mciFreeCommandResource() { __asm { jmp dword ptr [g_fp_mciFreeCommandResource] } }
extern "C" __declspec(naked) void _p2proxy_mciGetCreatorTask() { __asm { jmp dword ptr [g_fp_mciGetCreatorTask] } }
extern "C" __declspec(naked) void _p2proxy_mciGetDeviceIDA() { __asm { jmp dword ptr [g_fp_mciGetDeviceIDA] } }
extern "C" __declspec(naked) void _p2proxy_mciGetDeviceIDFromElementIDA() { __asm { jmp dword ptr [g_fp_mciGetDeviceIDFromElementIDA] } }
extern "C" __declspec(naked) void _p2proxy_mciGetDeviceIDFromElementIDW() { __asm { jmp dword ptr [g_fp_mciGetDeviceIDFromElementIDW] } }
extern "C" __declspec(naked) void _p2proxy_mciGetDeviceIDW() { __asm { jmp dword ptr [g_fp_mciGetDeviceIDW] } }
extern "C" __declspec(naked) void _p2proxy_mciGetDriverData() { __asm { jmp dword ptr [g_fp_mciGetDriverData] } }
extern "C" __declspec(naked) void _p2proxy_mciGetErrorStringA() { __asm { jmp dword ptr [g_fp_mciGetErrorStringA] } }
extern "C" __declspec(naked) void _p2proxy_mciGetErrorStringW() { __asm { jmp dword ptr [g_fp_mciGetErrorStringW] } }
extern "C" __declspec(naked) void _p2proxy_mciGetYieldProc() { __asm { jmp dword ptr [g_fp_mciGetYieldProc] } }
extern "C" __declspec(naked) void _p2proxy_mciLoadCommandResource() { __asm { jmp dword ptr [g_fp_mciLoadCommandResource] } }
extern "C" __declspec(naked) void _p2proxy_mciSendCommandA() { __asm { jmp dword ptr [g_fp_mciSendCommandA] } }
extern "C" __declspec(naked) void _p2proxy_mciSendCommandW() { __asm { jmp dword ptr [g_fp_mciSendCommandW] } }
extern "C" __declspec(naked) void _p2proxy_mciSendStringA() { __asm { jmp dword ptr [g_fp_mciSendStringA] } }
extern "C" __declspec(naked) void _p2proxy_mciSendStringW() { __asm { jmp dword ptr [g_fp_mciSendStringW] } }
extern "C" __declspec(naked) void _p2proxy_mciSetDriverData() { __asm { jmp dword ptr [g_fp_mciSetDriverData] } }
extern "C" __declspec(naked) void _p2proxy_mciSetYieldProc() { __asm { jmp dword ptr [g_fp_mciSetYieldProc] } }
extern "C" __declspec(naked) void _p2proxy_mid32Message() { __asm { jmp dword ptr [g_fp_mid32Message] } }
extern "C" __declspec(naked) void _p2proxy_midiConnect() { __asm { jmp dword ptr [g_fp_midiConnect] } }
extern "C" __declspec(naked) void _p2proxy_midiDisconnect() { __asm { jmp dword ptr [g_fp_midiDisconnect] } }
extern "C" __declspec(naked) void _p2proxy_midiInAddBuffer() { __asm { jmp dword ptr [g_fp_midiInAddBuffer] } }
extern "C" __declspec(naked) void _p2proxy_midiInClose() { __asm { jmp dword ptr [g_fp_midiInClose] } }
extern "C" __declspec(naked) void _p2proxy_midiInGetDevCapsA() { __asm { jmp dword ptr [g_fp_midiInGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_midiInGetDevCapsW() { __asm { jmp dword ptr [g_fp_midiInGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_midiInGetErrorTextA() { __asm { jmp dword ptr [g_fp_midiInGetErrorTextA] } }
extern "C" __declspec(naked) void _p2proxy_midiInGetErrorTextW() { __asm { jmp dword ptr [g_fp_midiInGetErrorTextW] } }
extern "C" __declspec(naked) void _p2proxy_midiInGetID() { __asm { jmp dword ptr [g_fp_midiInGetID] } }
extern "C" __declspec(naked) void _p2proxy_midiInGetNumDevs() { __asm { jmp dword ptr [g_fp_midiInGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_midiInMessage() { __asm { jmp dword ptr [g_fp_midiInMessage] } }
extern "C" __declspec(naked) void _p2proxy_midiInOpen() { __asm { jmp dword ptr [g_fp_midiInOpen] } }
extern "C" __declspec(naked) void _p2proxy_midiInPrepareHeader() { __asm { jmp dword ptr [g_fp_midiInPrepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_midiInReset() { __asm { jmp dword ptr [g_fp_midiInReset] } }
extern "C" __declspec(naked) void _p2proxy_midiInStart() { __asm { jmp dword ptr [g_fp_midiInStart] } }
extern "C" __declspec(naked) void _p2proxy_midiInStop() { __asm { jmp dword ptr [g_fp_midiInStop] } }
extern "C" __declspec(naked) void _p2proxy_midiInUnprepareHeader() { __asm { jmp dword ptr [g_fp_midiInUnprepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_midiOutCacheDrumPatches() { __asm { jmp dword ptr [g_fp_midiOutCacheDrumPatches] } }
extern "C" __declspec(naked) void _p2proxy_midiOutCachePatches() { __asm { jmp dword ptr [g_fp_midiOutCachePatches] } }
extern "C" __declspec(naked) void _p2proxy_midiOutClose() { __asm { jmp dword ptr [g_fp_midiOutClose] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetDevCapsA() { __asm { jmp dword ptr [g_fp_midiOutGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetDevCapsW() { __asm { jmp dword ptr [g_fp_midiOutGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetErrorTextA() { __asm { jmp dword ptr [g_fp_midiOutGetErrorTextA] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetErrorTextW() { __asm { jmp dword ptr [g_fp_midiOutGetErrorTextW] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetID() { __asm { jmp dword ptr [g_fp_midiOutGetID] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetNumDevs() { __asm { jmp dword ptr [g_fp_midiOutGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_midiOutGetVolume() { __asm { jmp dword ptr [g_fp_midiOutGetVolume] } }
extern "C" __declspec(naked) void _p2proxy_midiOutLongMsg() { __asm { jmp dword ptr [g_fp_midiOutLongMsg] } }
extern "C" __declspec(naked) void _p2proxy_midiOutMessage() { __asm { jmp dword ptr [g_fp_midiOutMessage] } }
extern "C" __declspec(naked) void _p2proxy_midiOutOpen() { __asm { jmp dword ptr [g_fp_midiOutOpen] } }
extern "C" __declspec(naked) void _p2proxy_midiOutPrepareHeader() { __asm { jmp dword ptr [g_fp_midiOutPrepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_midiOutReset() { __asm { jmp dword ptr [g_fp_midiOutReset] } }
extern "C" __declspec(naked) void _p2proxy_midiOutSetVolume() { __asm { jmp dword ptr [g_fp_midiOutSetVolume] } }
extern "C" __declspec(naked) void _p2proxy_midiOutShortMsg() { __asm { jmp dword ptr [g_fp_midiOutShortMsg] } }
extern "C" __declspec(naked) void _p2proxy_midiOutUnprepareHeader() { __asm { jmp dword ptr [g_fp_midiOutUnprepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamClose() { __asm { jmp dword ptr [g_fp_midiStreamClose] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamOpen() { __asm { jmp dword ptr [g_fp_midiStreamOpen] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamOut() { __asm { jmp dword ptr [g_fp_midiStreamOut] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamPause() { __asm { jmp dword ptr [g_fp_midiStreamPause] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamPosition() { __asm { jmp dword ptr [g_fp_midiStreamPosition] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamProperty() { __asm { jmp dword ptr [g_fp_midiStreamProperty] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamRestart() { __asm { jmp dword ptr [g_fp_midiStreamRestart] } }
extern "C" __declspec(naked) void _p2proxy_midiStreamStop() { __asm { jmp dword ptr [g_fp_midiStreamStop] } }
extern "C" __declspec(naked) void _p2proxy_mixerClose() { __asm { jmp dword ptr [g_fp_mixerClose] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetControlDetailsA() { __asm { jmp dword ptr [g_fp_mixerGetControlDetailsA] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetControlDetailsW() { __asm { jmp dword ptr [g_fp_mixerGetControlDetailsW] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetDevCapsA() { __asm { jmp dword ptr [g_fp_mixerGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetDevCapsW() { __asm { jmp dword ptr [g_fp_mixerGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetID() { __asm { jmp dword ptr [g_fp_mixerGetID] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetLineControlsA() { __asm { jmp dword ptr [g_fp_mixerGetLineControlsA] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetLineControlsW() { __asm { jmp dword ptr [g_fp_mixerGetLineControlsW] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetLineInfoA() { __asm { jmp dword ptr [g_fp_mixerGetLineInfoA] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetLineInfoW() { __asm { jmp dword ptr [g_fp_mixerGetLineInfoW] } }
extern "C" __declspec(naked) void _p2proxy_mixerGetNumDevs() { __asm { jmp dword ptr [g_fp_mixerGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_mixerMessage() { __asm { jmp dword ptr [g_fp_mixerMessage] } }
extern "C" __declspec(naked) void _p2proxy_mixerOpen() { __asm { jmp dword ptr [g_fp_mixerOpen] } }
extern "C" __declspec(naked) void _p2proxy_mixerSetControlDetails() { __asm { jmp dword ptr [g_fp_mixerSetControlDetails] } }
extern "C" __declspec(naked) void _p2proxy_mmDrvInstall() { __asm { jmp dword ptr [g_fp_mmDrvInstall] } }
extern "C" __declspec(naked) void _p2proxy_mmGetCurrentTask() { __asm { jmp dword ptr [g_fp_mmGetCurrentTask] } }
extern "C" __declspec(naked) void _p2proxy_mmTaskBlock() { __asm { jmp dword ptr [g_fp_mmTaskBlock] } }
extern "C" __declspec(naked) void _p2proxy_mmTaskCreate() { __asm { jmp dword ptr [g_fp_mmTaskCreate] } }
extern "C" __declspec(naked) void _p2proxy_mmTaskSignal() { __asm { jmp dword ptr [g_fp_mmTaskSignal] } }
extern "C" __declspec(naked) void _p2proxy_mmTaskYield() { __asm { jmp dword ptr [g_fp_mmTaskYield] } }
extern "C" __declspec(naked) void _p2proxy_mmioAdvance() { __asm { jmp dword ptr [g_fp_mmioAdvance] } }
extern "C" __declspec(naked) void _p2proxy_mmioAscend() { __asm { jmp dword ptr [g_fp_mmioAscend] } }
extern "C" __declspec(naked) void _p2proxy_mmioClose() { __asm { jmp dword ptr [g_fp_mmioClose] } }
extern "C" __declspec(naked) void _p2proxy_mmioCreateChunk() { __asm { jmp dword ptr [g_fp_mmioCreateChunk] } }
extern "C" __declspec(naked) void _p2proxy_mmioDescend() { __asm { jmp dword ptr [g_fp_mmioDescend] } }
extern "C" __declspec(naked) void _p2proxy_mmioFlush() { __asm { jmp dword ptr [g_fp_mmioFlush] } }
extern "C" __declspec(naked) void _p2proxy_mmioGetInfo() { __asm { jmp dword ptr [g_fp_mmioGetInfo] } }
extern "C" __declspec(naked) void _p2proxy_mmioInstallIOProcA() { __asm { jmp dword ptr [g_fp_mmioInstallIOProcA] } }
extern "C" __declspec(naked) void _p2proxy_mmioInstallIOProcW() { __asm { jmp dword ptr [g_fp_mmioInstallIOProcW] } }
extern "C" __declspec(naked) void _p2proxy_mmioOpenA() { __asm { jmp dword ptr [g_fp_mmioOpenA] } }
extern "C" __declspec(naked) void _p2proxy_mmioOpenW() { __asm { jmp dword ptr [g_fp_mmioOpenW] } }
extern "C" __declspec(naked) void _p2proxy_mmioRead() { __asm { jmp dword ptr [g_fp_mmioRead] } }
extern "C" __declspec(naked) void _p2proxy_mmioRenameA() { __asm { jmp dword ptr [g_fp_mmioRenameA] } }
extern "C" __declspec(naked) void _p2proxy_mmioRenameW() { __asm { jmp dword ptr [g_fp_mmioRenameW] } }
extern "C" __declspec(naked) void _p2proxy_mmioSeek() { __asm { jmp dword ptr [g_fp_mmioSeek] } }
extern "C" __declspec(naked) void _p2proxy_mmioSendMessage() { __asm { jmp dword ptr [g_fp_mmioSendMessage] } }
extern "C" __declspec(naked) void _p2proxy_mmioSetBuffer() { __asm { jmp dword ptr [g_fp_mmioSetBuffer] } }
extern "C" __declspec(naked) void _p2proxy_mmioSetInfo() { __asm { jmp dword ptr [g_fp_mmioSetInfo] } }
extern "C" __declspec(naked) void _p2proxy_mmioStringToFOURCCA() { __asm { jmp dword ptr [g_fp_mmioStringToFOURCCA] } }
extern "C" __declspec(naked) void _p2proxy_mmioStringToFOURCCW() { __asm { jmp dword ptr [g_fp_mmioStringToFOURCCW] } }
extern "C" __declspec(naked) void _p2proxy_mmioWrite() { __asm { jmp dword ptr [g_fp_mmioWrite] } }
extern "C" __declspec(naked) void _p2proxy_mmsystemGetVersion() { __asm { jmp dword ptr [g_fp_mmsystemGetVersion] } }
extern "C" __declspec(naked) void _p2proxy_mod32Message() { __asm { jmp dword ptr [g_fp_mod32Message] } }
extern "C" __declspec(naked) void _p2proxy_mxd32Message() { __asm { jmp dword ptr [g_fp_mxd32Message] } }
extern "C" __declspec(naked) void _p2proxy_sndPlaySoundA() { __asm { jmp dword ptr [g_fp_sndPlaySoundA] } }
extern "C" __declspec(naked) void _p2proxy_sndPlaySoundW() { __asm { jmp dword ptr [g_fp_sndPlaySoundW] } }
extern "C" __declspec(naked) void _p2proxy_tid32Message() { __asm { jmp dword ptr [g_fp_tid32Message] } }
extern "C" __declspec(naked) void _p2proxy_timeBeginPeriod() { __asm { jmp dword ptr [g_fp_timeBeginPeriod] } }
extern "C" __declspec(naked) void _p2proxy_timeEndPeriod() { __asm { jmp dword ptr [g_fp_timeEndPeriod] } }
extern "C" __declspec(naked) void _p2proxy_timeGetDevCaps() { __asm { jmp dword ptr [g_fp_timeGetDevCaps] } }
extern "C" __declspec(naked) void _p2proxy_timeGetSystemTime() { __asm { jmp dword ptr [g_fp_timeGetSystemTime] } }
extern "C" __declspec(naked) void _p2proxy_timeGetTime() { __asm { jmp dword ptr [g_fp_timeGetTime] } }
extern "C" __declspec(naked) void _p2proxy_timeKillEvent() { __asm { jmp dword ptr [g_fp_timeKillEvent] } }
extern "C" __declspec(naked) void _p2proxy_timeSetEvent() { __asm { jmp dword ptr [g_fp_timeSetEvent] } }
extern "C" __declspec(naked) void _p2proxy_waveInAddBuffer() { __asm { jmp dword ptr [g_fp_waveInAddBuffer] } }
extern "C" __declspec(naked) void _p2proxy_waveInClose() { __asm { jmp dword ptr [g_fp_waveInClose] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetDevCapsA() { __asm { jmp dword ptr [g_fp_waveInGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetDevCapsW() { __asm { jmp dword ptr [g_fp_waveInGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetErrorTextA() { __asm { jmp dword ptr [g_fp_waveInGetErrorTextA] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetErrorTextW() { __asm { jmp dword ptr [g_fp_waveInGetErrorTextW] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetID() { __asm { jmp dword ptr [g_fp_waveInGetID] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetNumDevs() { __asm { jmp dword ptr [g_fp_waveInGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_waveInGetPosition() { __asm { jmp dword ptr [g_fp_waveInGetPosition] } }
extern "C" __declspec(naked) void _p2proxy_waveInMessage() { __asm { jmp dword ptr [g_fp_waveInMessage] } }
extern "C" __declspec(naked) void _p2proxy_waveInOpen() { __asm { jmp dword ptr [g_fp_waveInOpen] } }
extern "C" __declspec(naked) void _p2proxy_waveInPrepareHeader() { __asm { jmp dword ptr [g_fp_waveInPrepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_waveInReset() { __asm { jmp dword ptr [g_fp_waveInReset] } }
extern "C" __declspec(naked) void _p2proxy_waveInStart() { __asm { jmp dword ptr [g_fp_waveInStart] } }
extern "C" __declspec(naked) void _p2proxy_waveInStop() { __asm { jmp dword ptr [g_fp_waveInStop] } }
extern "C" __declspec(naked) void _p2proxy_waveInUnprepareHeader() { __asm { jmp dword ptr [g_fp_waveInUnprepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_waveOutBreakLoop() { __asm { jmp dword ptr [g_fp_waveOutBreakLoop] } }
extern "C" __declspec(naked) void _p2proxy_waveOutClose() { __asm { jmp dword ptr [g_fp_waveOutClose] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetDevCapsA() { __asm { jmp dword ptr [g_fp_waveOutGetDevCapsA] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetDevCapsW() { __asm { jmp dword ptr [g_fp_waveOutGetDevCapsW] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetErrorTextA() { __asm { jmp dword ptr [g_fp_waveOutGetErrorTextA] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetErrorTextW() { __asm { jmp dword ptr [g_fp_waveOutGetErrorTextW] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetID() { __asm { jmp dword ptr [g_fp_waveOutGetID] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetNumDevs() { __asm { jmp dword ptr [g_fp_waveOutGetNumDevs] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetPitch() { __asm { jmp dword ptr [g_fp_waveOutGetPitch] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetPlaybackRate() { __asm { jmp dword ptr [g_fp_waveOutGetPlaybackRate] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetPosition() { __asm { jmp dword ptr [g_fp_waveOutGetPosition] } }
extern "C" __declspec(naked) void _p2proxy_waveOutGetVolume() { __asm { jmp dword ptr [g_fp_waveOutGetVolume] } }
extern "C" __declspec(naked) void _p2proxy_waveOutMessage() { __asm { jmp dword ptr [g_fp_waveOutMessage] } }
extern "C" __declspec(naked) void _p2proxy_waveOutOpen() { __asm { jmp dword ptr [g_fp_waveOutOpen] } }
extern "C" __declspec(naked) void _p2proxy_waveOutPause() { __asm { jmp dword ptr [g_fp_waveOutPause] } }
extern "C" __declspec(naked) void _p2proxy_waveOutPrepareHeader() { __asm { jmp dword ptr [g_fp_waveOutPrepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_waveOutReset() { __asm { jmp dword ptr [g_fp_waveOutReset] } }
extern "C" __declspec(naked) void _p2proxy_waveOutRestart() { __asm { jmp dword ptr [g_fp_waveOutRestart] } }
extern "C" __declspec(naked) void _p2proxy_waveOutSetPitch() { __asm { jmp dword ptr [g_fp_waveOutSetPitch] } }
extern "C" __declspec(naked) void _p2proxy_waveOutSetPlaybackRate() { __asm { jmp dword ptr [g_fp_waveOutSetPlaybackRate] } }
extern "C" __declspec(naked) void _p2proxy_waveOutSetVolume() { __asm { jmp dword ptr [g_fp_waveOutSetVolume] } }
extern "C" __declspec(naked) void _p2proxy_waveOutUnprepareHeader() { __asm { jmp dword ptr [g_fp_waveOutUnprepareHeader] } }
extern "C" __declspec(naked) void _p2proxy_waveOutWrite() { __asm { jmp dword ptr [g_fp_waveOutWrite] } }
extern "C" __declspec(naked) void _p2proxy_wid32Message() { __asm { jmp dword ptr [g_fp_wid32Message] } }
extern "C" __declspec(naked) void _p2proxy_wod32Message() { __asm { jmp dword ptr [g_fp_wod32Message] } }
