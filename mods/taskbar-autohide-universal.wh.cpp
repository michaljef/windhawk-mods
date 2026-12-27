    top,
    bottom,
    any,
};

struct DeadZone {
    Side side;
    int sizePx;
    DeadZoneCondition condition;
    std::unordered_set<std::wstring> programs;  // Empty means any.
};

struct {
    std::vector<DeadZone> deadZones;
    int hideDelayMs;
    int showDelayMs;
    int edgeSize;
    int thresholdPx;
    bool allDesktops;
    std::vector<std::pair<std::wstring, Overrides>> monitors;
    std::unordered_set<std::wstring> profilePrograms;
    std::unordered_map<std::wstring, Overrides> profiles;
    std::atomic<ToggleReset> toggleReset;
    std::atomic<PeekKey> peekKey;
    std::atomic<bool> toggle;
    std::atomic<DWORD> holdDelayMs;
    Mode mode;
    bool foregroundWindowOnly;
    std::unordered_set<std::wstring> excludedPrograms;
    bool primaryMonitorOnly;
    std::atomic<bool> timedNotifications;
    std::atomic<DWORD> notificationDelayMs;
    std::unordered_set<std::wstring> keepShownPrograms;
    std::atomic<bool> customAnimation;
    std::atomic<int> showSpeedup;
    std::atomic<int> hideSpeedup;
    std::atomic<int> frameRate;
} g_settings;

// Windows that are flashing and weren't activated yet.
struct FlashingWindow {
    DWORD since;
    DWORD lastFlash;
    bool important;
};
std::mutex g_flashMutex;
std::unordered_map<HWND, FlashingWindow> g_flashing;
std::atomic<bool> g_hideRetryPending;
std::atomic<DWORD> g_lastFlashTick;

enum class WinVersion {
    Unsupported,
    Win10,
    Win11,
    Win11_24H2,
};

WinVersion g_winVersion;

bool g_wasAutoHideProcessed;
bool g_wasAutoHideDisabled;
std::mutex g_winEventHookThreadMutex;
std::atomic<HANDLE> g_winEventHookThread;
std::unordered_map<void*, HWND> g_taskbarsKeptShown;
UINT_PTR g_pendingEventsTimer;

// TrayUI::_HandleTrayPrivateSettingMessage
constexpr UINT kHandleTrayPrivateSettingMessage = WM_USER + 0x1CA;
