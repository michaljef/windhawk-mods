// ==WindhawkMod==
// @id              taskbar-autohide-universal
// @name            Smart Taskbar Auto-hide
// @description     Auto-hide the taskbar only when needed, re-hide it after notifications, show it with a keyboard shortcut, and change the animation speed
// @version         1.0
// @author          michaljef
// @github          https://github.com/michaljef
// @homepage        https://michaljef.pages.dev
// @include         explorer.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lversion
// ==/WindhawkMod==

// This mod is a modified, combined fork (2026) of:
//
// * "Taskbar auto-hide when maximized" by m417z (https://github.com/m417z),
//   published under the GNU General Public License v3.0.
// * "Taskbar auto-hide speed" by m417z, published under the GNU General Public
//   License v3.0.
// * "Better Taskbar Autohide" by Cirn09 (https://github.com/Cirn09), submitted
//   to the official Windhawk mods repository without a license of its own, and
//   therefore under the MIT License as per the repository's rules.
//
// The combined work is published under the GNU General Public License v3.0:
// https://www.gnu.org/licenses/gpl-3.0.html
//
// MIT License notice for the portions from "Better Taskbar Autohide":
//
// Copyright (c) Cirn09
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

// ==WindhawkModReadme==
/*
# Smart Taskbar Auto-hide

One mod for four things around the taskbar.

## Smart auto-hide
The taskbar hides only when a window needs the space: maximized, fullscreen or
overlapping the taskbar. Otherwise it stays visible.

## Notifications
When a background window flashes, Windows keeps the taskbar shown until you
switch to that app. This mod can hide it again after a delay. Apps you mark as
important keep it shown, as before.

## Keyboard shortcut
Shows the taskbar above all windows, including fullscreen ones, either while the
keys are held or as a toggle.

In toggle mode, the taskbar can turn itself off again, GNOME-like: by default
as soon as you switch to, click or drop something on a window that needs the
space. Working in a window which doesn't reach the taskbar keeps it shown.

## Animation speed
Optionally makes the taskbar slide faster or slower, with a custom frame rate.
Disabled by default.

## Notes
* Disable *Taskbar auto-hide when maximized*, *Better Taskbar Autohide*
  and *Taskbar auto-hide speed* before enabling this mod, as they conflict with
  it.
* The mod turns on the Windows taskbar auto-hide setting while it's loaded.
* Notification handling reacts to flashing windows, not to toast popups.
* A hidden taskbar can't show the flashing button.
* The shortcut might not work while a window running as administrator is
  focused.

## Credits
This mod is a fork that merges three existing mods and adds a few things:

| Part | Based on |
| --- | --- |
| Smart auto-hide | [Taskbar auto-hide when maximized](https://windhawk.net/mods/taskbar-auto-hide-when-maximized) by [m417z](https://github.com/m417z) |
| Notifications | [Better Taskbar Autohide](https://windhawk.net/mods/taskbar-autohide-better) by [Cirn09](https://github.com/Cirn09) |
| Animation speed | [Taskbar auto-hide speed](https://windhawk.net/mods/taskbar-auto-hide-speed) by [m417z](https://github.com/m417z) |
| Keyboard shortcut | New in this mod |

Changes from the originals: merged settings, important apps list for
notifications, hold or toggle shortcut, and no support for the old
(ExplorerPatcher) taskbar.

Developed by [michaljef](https://michaljef.pages.dev) with the help of Claude
Sonnet and Claude Code by Anthropic.

License: GPL v3.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- autoHide:
  - mode: intersected
    $name: When to hide the taskbar
    $options:
    - intersected: When a window is maximized or overlaps the taskbar
    - maximized: Only when a window is maximized
    - never: Never
  - foregroundWindowOnly: false
    $name: Check the active window only
  - primaryMonitorOnly: false
    $name: Primary monitor only
    $description: Other monitors use the default Windows behavior.
  - excludedPrograms: [""]
    $name: Programs that don't hide the taskbar
    $description: Process name (mspaint.exe), full path or application ID.
  $name: Smart auto-hide
- notifications:
  - behavior: timed
    $name: When a window flashes
    $options:
    - timed: Hide the taskbar after a delay
    - windows: Windows default (keep it shown)
  - delayMs: 3000
    $name: Hide delay (ms)
  - keepShownPrograms: [""]
    $name: Important programs
    $description: >-
      The taskbar stays shown while one of these is flashing. Same format as
      above.
  $name: Notifications
- shortcut:
  - key: ctrlWin
    $name: Shortcut
    $options:
    - ctrlWin: Ctrl + Win
    - winAlt: Win + Alt
    - ctrlShift: Ctrl + Shift
    - rightCtrl: Right Ctrl
    - none: Disabled
  - action: hold
    $name: Action
    $options:
    - hold: Show while held
    - toggle: Press to show, press again to hide
  - toggleReset: covering
    $name: Turn the toggle off automatically
    $description: Only applies to the toggle action.
    $options:
    - covering: When you use a window that needs the taskbar space
    - anyWindow: When you use any window
    - never: Never, only with the shortcut
  - holdDelayMs: 0
    $name: Activation delay (ms)
    $description: >-
      How long the keys must be held before the shortcut applies. A value such
      as 200 helps against accidental triggers.
  $name: Keyboard shortcut
- animation:
  - enabled: false
    $name: Change the animation speed
  - showSpeedup: 250
    $name: Show speed (%)
    $description: 100 is the Windows default, higher is faster.
  - hideSpeedup: 250
    $name: Hide speed (%)
    $description: 100 is the Windows default, higher is faster.
  - frameRate: 90
    $name: Frame rate (FPS)
  $name: Animation speed
*/
// ==/WindhawkModSettings==

#include <windhawk_utils.h>

#include <dwmapi.h>

#include <winrt/base.h>

#include <atomic>
#include <mutex>
#include <string>
#include <unordered_map>
#include <unordered_set>

enum class Mode {
    intersected,
    maximized,
    never,
};

enum class PeekKey {
    ctrlWin,
    winAlt,
    ctrlShift,
    rightCtrl,
    none,
};

std::atomic<bool> g_peekActive;

enum class ToggleReset {
    covering,
    anyWindow,
    never,
};

struct {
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

enum {
    kTrayPrivateSettingAutoHideGet = 3,
    kTrayPrivateSettingAutoHideSet = 4,
};

constexpr WCHAR kUpdateTaskbarStatePendingTickCount[] =
    L"Windhawk_UpdateTaskbarStatePendingTickCount_" WH_MOD_ID;

static const UINT g_getTaskbarRectRegisteredMsg =
    RegisterWindowMessage(L"Windhawk_GetTaskbarRect_" WH_MOD_ID);

static const UINT g_retryHideRegisteredMsg =
    RegisterWindowMessage(L"Windhawk_RetryHide_" WH_MOD_ID);

static const UINT g_shellHookMsg = RegisterWindowMessage(L"SHELLHOOK");

static const UINT g_updateTaskbarStateRegisteredMsg =
    RegisterWindowMessage(L"Windhawk_UpdateTaskbarState_" WH_MOD_ID);

enum {
    kTrayUITimerHide = 2,
    kTrayUITimerUnhide = 3,
};

#if __cplusplus < 202302L
// Missing in older MinGW headers.
DECLARE_HANDLE(CO_MTA_USAGE_COOKIE);
WINOLEAPI CoIncrementMTAUsage(CO_MTA_USAGE_COOKIE* pCookie);
WINOLEAPI CoDecrementMTAUsage(CO_MTA_USAGE_COOKIE Cookie);
#endif

// Missing in older MinGW headers.
#ifndef EVENT_OBJECT_CLOAKED
#define EVENT_OBJECT_CLOAKED 0x8017
#endif
#ifndef EVENT_OBJECT_UNCLOAKED
#define EVENT_OBJECT_UNCLOAKED 0x8018
#endif

using IsWindowArranged_t = BOOL(WINAPI*)(HWND hwnd);
IsWindowArranged_t pIsWindowArranged;

// https://devblogs.microsoft.com/oldnewthing/20200302-00/?p=103507
bool IsWindowCloaked(HWND hwnd) {
    BOOL isCloaked = FALSE;
    return SUCCEEDED(DwmGetWindowAttribute(hwnd, DWMWA_CLOAKED, &isCloaked,
                                           sizeof(isCloaked))) &&
           isCloaked;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

bool IsTaskbarWindow(HWND hWnd) {
    WCHAR szClassName[32];
    if (!GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName))) {
        return false;
    }

    return _wcsicmp(szClassName, L"Shell_TrayWnd") == 0 ||
           _wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0;
}

HWND FindTaskbarWindows(std::unordered_set<HWND>* secondaryTaskbarWindows) {
    secondaryTaskbarWindows->clear();

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return nullptr;
    }

    DWORD taskbarThreadId = GetWindowThreadProcessId(hTaskbarWnd, nullptr);
    if (!taskbarThreadId) {
        return nullptr;
    }

    auto enumWindowsProc = [&secondaryTaskbarWindows](HWND hWnd) -> BOOL {
        WCHAR szClassName[32];
        if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
            return TRUE;
        }

        if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
            secondaryTaskbarWindows->insert(hWnd);
        }

        return TRUE;
    };

    EnumThreadWindows(
        taskbarThreadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(enumWindowsProc)*>(lParam);
            return proc(hWnd);
        },
        reinterpret_cast<LPARAM>(&enumWindowsProc));

    return hTaskbarWnd;
}

bool GetTaskbarRectForMonitor(HMONITOR monitor, RECT* rect) {
    SetRectEmpty(rect);

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        return false;
    }

    SendMessage(hTaskbarWnd, g_getTaskbarRectRegisteredMsg, (WPARAM)monitor,
                (LPARAM)rect);
    return true;
}

// https://gist.github.com/m417z/451dfc2dad88d7ba88ed1814779a26b4
std::wstring GetWindowAppId(HWND hWnd) {
    // {c8900b66-a973-584b-8cae-355b7f55341b}
    constexpr winrt::guid CLSID_StartMenuCacheAndAppResolver{
        0x660b90c8,
        0x73a9,
        0x4b58,
        {0x8c, 0xae, 0x35, 0x5b, 0x7f, 0x55, 0x34, 0x1b}};

    // {de25675a-72de-44b4-9373-05170450c140}
    constexpr winrt::guid IID_IAppResolver_8{
        0xde25675a,
        0x72de,
        0x44b4,
        {0x93, 0x73, 0x05, 0x17, 0x04, 0x50, 0xc1, 0x40}};

    struct IAppResolver_8 : public IUnknown {
       public:
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcut() = 0;
        virtual HRESULT STDMETHODCALLTYPE GetAppIDForShortcutObject() = 0;
        virtual HRESULT STDMETHODCALLTYPE
        GetAppIDForWindow(HWND hWnd,
                          WCHAR** pszAppId,
                          void* pUnknown1,
                          void* pUnknown2,
                          void* pUnknown3) = 0;
        virtual HRESULT STDMETHODCALLTYPE
        GetAppIDForProcess(DWORD dwProcessId,
                           WCHAR** pszAppId,
                           void* pUnknown1,
                           void* pUnknown2,
                           void* pUnknown3) = 0;
    };

    HRESULT hr;
    std::wstring result;

    CO_MTA_USAGE_COOKIE cookie;
    bool mtaUsageIncreased = SUCCEEDED(CoIncrementMTAUsage(&cookie));

    winrt::com_ptr<IAppResolver_8> appResolver;
    hr = CoCreateInstance(CLSID_StartMenuCacheAndAppResolver, nullptr,
                          CLSCTX_INPROC_SERVER | CLSCTX_INPROC_HANDLER,
                          IID_IAppResolver_8, appResolver.put_void());
    if (SUCCEEDED(hr)) {
        WCHAR* pszAppId;
        hr = appResolver->GetAppIDForWindow(hWnd, &pszAppId, nullptr, nullptr,
                                            nullptr);
        if (SUCCEEDED(hr)) {
            result = pszAppId;
            CoTaskMemFree(pszAppId);
        }
    }

    appResolver = nullptr;

    if (mtaUsageIncreased) {
        CoDecrementMTAUsage(cookie);
    }

    return result;
}

bool IsWindowInList(HWND hWnd,
                    const std::unordered_set<std::wstring>& programs) {
    if (programs.empty()) {
        return false;
    }

    DWORD resolvedWindowProcessPathLen = 0;
    WCHAR resolvedWindowProcessPath[MAX_PATH];
    WCHAR resolvedWindowProcessPathUpper[MAX_PATH];

    DWORD dwProcessId = 0;
    if (GetWindowThreadProcessId(hWnd, &dwProcessId)) {
        HANDLE hProcess =
            OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwProcessId);
        if (hProcess) {
            DWORD dwSize = ARRAYSIZE(resolvedWindowProcessPath);
            if (QueryFullProcessImageName(hProcess, 0,
                                          resolvedWindowProcessPath, &dwSize)) {
                resolvedWindowProcessPathLen = dwSize;
            }

            CloseHandle(hProcess);
        }
    }

    if (resolvedWindowProcessPathLen > 0) {
        LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE,
                      resolvedWindowProcessPath,
                      resolvedWindowProcessPathLen + 1,
                      resolvedWindowProcessPathUpper,
                      resolvedWindowProcessPathLen + 1, nullptr, nullptr, 0);
    } else {
        *resolvedWindowProcessPath = L'\0';
        *resolvedWindowProcessPathUpper = L'\0';
    }

    if (resolvedWindowProcessPathLen > 0 &&
        programs.contains(resolvedWindowProcessPathUpper)) {
        return true;
    }

    if (PCWSTR programFileNameUpper =
            wcsrchr(resolvedWindowProcessPathUpper, L'\\')) {
        programFileNameUpper++;
        if (*programFileNameUpper &&
            programs.contains(programFileNameUpper)) {
            return true;
        }
    }

    std::wstring appId = GetWindowAppId(hWnd);
    LCMapStringEx(LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, appId.data(),
                  appId.length(), appId.data(), appId.length(), nullptr,
                  nullptr, 0);
    if (programs.contains(appId.c_str())) {
        return true;
    }

    return false;
}

bool CanHideTaskbarForWindow(HWND hWnd,
                             HMONITOR monitor,
                             const MONITORINFO* monitorInfo,
                             const RECT* taskbarRect) {
    if (!IsWindowVisible(hWnd) || IsWindowCloaked(hWnd) || IsIconic(hWnd) ||
        (GetWindowLong(hWnd, GWL_EXSTYLE) & WS_EX_NOACTIVATE)) {
        return false;
    }

    if (hWnd == GetShellWindow() || GetProp(hWnd, L"DesktopWindow")) {
        return false;
    }

    // Check this after the other checks, as it's the most expensive one.
    if (IsWindowInList(hWnd, g_settings.excludedPrograms)) {
        return false;
    }

    WINDOWPLACEMENT wp{
        .length = sizeof(WINDOWPLACEMENT),
    };

    if (GetWindowPlacement(hWnd, &wp) && wp.showCmd == SW_SHOWMAXIMIZED) {
        if (MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) == monitor) {
            return true;
        }

        return false;
    }

    bool isWindowArranged = pIsWindowArranged && pIsWindowArranged(hWnd);
    if (isWindowArranged &&
        MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST) != monitor) {
        return false;
    }

    RECT windowRect{};
    DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &windowRect,
                          sizeof(windowRect));

    // Don't keep the taskbar shown for a fullscreen window.
    if (EqualRect(&windowRect, &monitorInfo->rcMonitor)) {
        return true;
    }

    // It makes sense to treat arranged windows (e.g. with Win+left) as
    // maximized, as they occupy the whole monitor height. Still check for
    // intersection, as a window can also just occupy the upper side of the
    // screen (e.g. Win+left, Win+up).
    if (g_settings.mode == Mode::intersected ||
        (g_settings.mode == Mode::maximized && isWindowArranged)) {
        RECT intersectRect;
        if (IntersectRect(&intersectRect, &windowRect, taskbarRect)) {
            return true;
        }
    }

    return false;
}

bool ShouldKeepTaskbarShown(HMONITOR monitor) {
    if (g_peekActive) {
        return true;
    }

    if (g_settings.primaryMonitorOnly &&
        monitor != MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY)) {
        return false;
    }

    if (g_settings.mode == Mode::never) {
        return true;
    }

    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(monitor, &monitorInfo);

    RECT taskbarRect{};
    GetTaskbarRectForMonitor(monitor, &taskbarRect);

    if (g_settings.foregroundWindowOnly) {
        HWND hForegroundWnd = GetForegroundWindow();
        return !hForegroundWnd ||
               !CanHideTaskbarForWindow(hForegroundWnd, monitor, &monitorInfo,
                                        &taskbarRect);
    }

    bool canHideTaskbar = false;

    DWORD dwTaskbarThreadId = GetCurrentThreadId();

    auto enumWindowsProc = [&](HWND hWnd) -> BOOL {
        if (GetWindowThreadProcessId(hWnd, nullptr) == dwTaskbarThreadId) {
            return TRUE;
        }

        canHideTaskbar =
            CanHideTaskbarForWindow(hWnd, monitor, &monitorInfo, &taskbarRect);
        if (!canHideTaskbar) {
            return TRUE;
        }

        Wh_Log(L"Can hide taskbar for window %p", hWnd);
        return FALSE;
    };

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& proc = *reinterpret_cast<decltype(enumWindowsProc)*>(lParam);
            return proc(hWnd);
        },
        reinterpret_cast<LPARAM>(&enumWindowsProc));

    return !canHideTaskbar;
}

// Raises the taskbar above fullscreen windows while the peek key is held, and
// restores its previous z-order afterwards. Runs on the taskbar thread.
void UpdatePeekZOrder(HWND hWnd) {
    constexpr WCHAR kPeekProp[] = L"Windhawk_PeekRaised_" WH_MOD_ID;
    constexpr UINT kFlags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;

    // 0: not raised, 1: was topmost before, 2: wasn't topmost before.
    DWORD_PTR state = (DWORD_PTR)GetProp(hWnd, kPeekProp);

    if (g_peekActive) {
        if (!state) {
            bool topmost = GetWindowLong(hWnd, GWL_EXSTYLE) & WS_EX_TOPMOST;
            SetProp(hWnd, kPeekProp, (HANDLE)(DWORD_PTR)(topmost ? 1 : 2));
        }

        SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, kFlags);
    } else if (state) {
        if (state == 2) {
            // Put the taskbar back behind the fullscreen window.
            HWND hForegroundWnd = GetForegroundWindow();
            if (hForegroundWnd && hForegroundWnd != GetShellWindow() &&
                !IsTaskbarWindow(hForegroundWnd)) {
                SetWindowPos(hWnd, hForegroundWnd, 0, 0, 0, 0, kFlags);
            }
        }

        RemoveProp(hWnd, kPeekProp);
    }
}

void* QueryViaVtable(void* object, void* vtable) {
    void* ptr = object;
    while (*(void**)ptr != vtable) {
        ptr = (void**)ptr + 1;
    }
    return ptr;
}

void* QueryViaVtableBackwards(void* object, void* vtable) {
    void* ptr = object;
    while (*(void**)ptr != vtable) {
        ptr = (void**)ptr - 1;
    }
    return ptr;
}

DWORD WINAPI WinEventHookThread(LPVOID lpThreadParameter);

void AdjustTaskbar(HWND hMMTaskbarWnd, bool clearPendingWhenDone = false) {
    if (!g_winEventHookThread) {
        std::lock_guard<std::mutex> guard(g_winEventHookThreadMutex);

        if (!g_winEventHookThread) {
            g_winEventHookThread = CreateThread(
                nullptr, 0, WinEventHookThread, nullptr, 0, nullptr);
        }
    }

    PostMessage(hMMTaskbarWnd, g_updateTaskbarStateRegisteredMsg,
                clearPendingWhenDone, 0);
}

void AdjustAllTaskbars() {
    std::unordered_set<HWND> secondaryTaskbarWindows;
    HWND hWnd = FindTaskbarWindows(&secondaryTaskbarWindows);
    if (hWnd) {
        AdjustTaskbar(hWnd);
    }

    for (HWND hSecondaryWnd : secondaryTaskbarWindows) {
        AdjustTaskbar(hSecondaryWnd);
    }
}

bool AdjustAllTaskbarsIfNotPending() {
    std::unordered_set<HWND> secondaryTaskbarWindows;
    HWND hWnd = FindTaskbarWindows(&secondaryTaskbarWindows);

    DWORD currentTickCount = GetTickCount();
    DWORD pendingTickCount = 0;

    if (hWnd) {
        DWORD tickCount = (DWORD)(DWORD_PTR)GetProp(
            hWnd, kUpdateTaskbarStatePendingTickCount);
        if (tickCount > pendingTickCount) {
            pendingTickCount = tickCount;
        }
    }

    for (HWND hSecondaryWnd : secondaryTaskbarWindows) {
        DWORD tickCount = (DWORD)(DWORD_PTR)GetProp(
            hSecondaryWnd, kUpdateTaskbarStatePendingTickCount);
        if (tickCount > pendingTickCount) {
            pendingTickCount = tickCount;
        }
    }

    // Consider times larger than 10 seconds as expired, to prevent having
    // it stuck in this state.
    if (pendingTickCount && currentTickCount - pendingTickCount < 1000 * 10) {
        return false;
    }

    if (hWnd) {
        SetProp(hWnd, kUpdateTaskbarStatePendingTickCount,
                (HANDLE)(DWORD_PTR)currentTickCount);
        AdjustTaskbar(hWnd, /*clearPendingWhenDone=*/true);
    }

    for (HWND hSecondaryWnd : secondaryTaskbarWindows) {
        SetProp(hSecondaryWnd, kUpdateTaskbarStatePendingTickCount,
                (HANDLE)(DWORD_PTR)currentTickCount);
        AdjustTaskbar(hSecondaryWnd, /*clearPendingWhenDone=*/true);
    }

    return true;
}

void* TrayUI_vftable_IInspectable;
void* TrayUI_vftable_ITrayComponentHost;
void* CSecondaryTray_vftable_ISecondaryTray;

using TrayUI_GetStuckMonitor_t = HMONITOR(WINAPI*)(void* pThis);
TrayUI_GetStuckMonitor_t TrayUI_GetStuckMonitor_Original;

using CSecondaryTray_GetMonitor_t = HMONITOR(WINAPI*)(void* pThis);
CSecondaryTray_GetMonitor_t CSecondaryTray_GetMonitor_Original;

using TrayUI_GetStuckRectForMonitor_t = bool(WINAPI*)(void* pThis,
                                                      HMONITOR hMonitor,
                                                      RECT* rect);
TrayUI_GetStuckRectForMonitor_t TrayUI_GetStuckRectForMonitor_Original;

using TrayUI_GetStuckRectForMonitor_Win10_t = RECT*(WINAPI*)(void* pThis,
                                                             RECT* rect,
                                                             HMONITOR hMonitor);
TrayUI_GetStuckRectForMonitor_Win10_t
    TrayUI_GetStuckRectForMonitor_Win10_Original;

using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
void WINAPI TrayUI__Hide_Hook(void* pThis) {
    Wh_Log(L">");

    auto it = g_taskbarsKeptShown.find(pThis);
    if (it != g_taskbarsKeptShown.end()) {
        KillTimer(it->second, kTrayUITimerHide);
        return;
    }

    TrayUI__Hide_Original(pThis);
}

using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool param1);
CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original;
void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool param1) {
    Wh_Log(L">");

    auto it = g_taskbarsKeptShown.find(pThis);
    if (it != g_taskbarsKeptShown.end()) {
        KillTimer(it->second, kTrayUITimerHide);
        return;
    }

    CSecondaryTray__AutoHide_Original(pThis, param1);
}

using TrayUI_Unhide_t = void(WINAPI*)(void* pThis,
                                      int trayUnhideFlags,
                                      int unhideRequest);
TrayUI_Unhide_t TrayUI_Unhide_Original;

using CSecondaryTray__Unhide_t = void(WINAPI*)(void* pThis,
                                               int trayUnhideFlags,
                                               int unhideRequest);
CSecondaryTray__Unhide_t CSecondaryTray__Unhide_Original;

bool ShouldBlockUnhide(int unhideRequest);

void WINAPI TrayUI_Unhide_Hook(void* pThis,
                               int trayUnhideFlags,
                               int unhideRequest) {
    if (!ShouldBlockUnhide(unhideRequest)) {
        TrayUI_Unhide_Original(pThis, trayUnhideFlags, unhideRequest);
    }
}

void WINAPI CSecondaryTray__Unhide_Hook(void* pThis,
                                        int trayUnhideFlags,
                                        int unhideRequest) {
    if (!ShouldBlockUnhide(unhideRequest)) {
        CSecondaryTray__Unhide_Original(pThis, trayUnhideFlags, unhideRequest);
    }
}

using TrayUI_WndProc_t = LRESULT(WINAPI*)(void* pThis,
                                          HWND hWnd,
                                          UINT Msg,
                                          WPARAM wParam,
                                          LPARAM lParam,
                                          bool* flag);
TrayUI_WndProc_t TrayUI_WndProc_Original;
LRESULT WINAPI TrayUI_WndProc_Hook(void* pThis,
                                   HWND hWnd,
                                   UINT Msg,
                                   WPARAM wParam,
                                   LPARAM lParam,
                                   bool* flag) {
    if (Msg == WM_NCCREATE) {
        Wh_Log(L"WM_NCCREATE: %08X", (DWORD)(ULONG_PTR)hWnd);
        AdjustTaskbar(hWnd);
    } else if (Msg == kHandleTrayPrivateSettingMessage) {
        // Prevent auto-hide from being disabled while the mod is loaded.
        if ((DWORD)wParam == 4) {
            BOOL bSetAutoHideEnabled = (BOOL)lParam;
            if (!bSetAutoHideEnabled) {
                return 0;
            }
        }
    } else if (Msg == g_getTaskbarRectRegisteredMsg) {
        HMONITOR monitor = (HMONITOR)wParam;
        RECT* rect = (RECT*)lParam;
        if (TrayUI_GetStuckRectForMonitor_Original) {
            if (!TrayUI_GetStuckRectForMonitor_Original(pThis, monitor, rect)) {
                SetRectEmpty(rect);
            }
        } else if (TrayUI_GetStuckRectForMonitor_Win10_Original) {
            TrayUI_GetStuckRectForMonitor_Win10_Original(pThis, rect, monitor);
        } else {
            SetRectEmpty(rect);
        }
    } else if (Msg == g_retryHideRegisteredMsg) {
        void* pTrayUI_IInspectable =
            QueryViaVtableBackwards(pThis, TrayUI_vftable_IInspectable);
        if (!g_taskbarsKeptShown.contains(pTrayUI_IInspectable)) {
            SetTimer(hWnd, kTrayUITimerHide, 0, nullptr);
        }
    } else if (Msg == g_updateTaskbarStateRegisteredMsg) {
        if (!g_wasAutoHideProcessed) {
            g_wasAutoHideProcessed = true;
            g_wasAutoHideDisabled =
                !SendMessage(hWnd, kHandleTrayPrivateSettingMessage,
                             kTrayPrivateSettingAutoHideGet, 0);
            if (g_wasAutoHideDisabled) {
                SendMessage(hWnd, kHandleTrayPrivateSettingMessage,
                            kTrayPrivateSettingAutoHideSet, TRUE);
            }
        }

        HMONITOR monitor = TrayUI_GetStuckMonitor_Original(pThis);
        bool keepShown = ShouldKeepTaskbarShown(monitor);

        void* pTrayUI_IInspectable =
            QueryViaVtableBackwards(pThis, TrayUI_vftable_IInspectable);

        bool keptShown = g_taskbarsKeptShown.contains(pTrayUI_IInspectable);

        if (keepShown != keptShown) {
            Wh_Log(L"> keepShown=%d", keepShown);

            if (keepShown) {
                g_taskbarsKeptShown[pTrayUI_IInspectable] = hWnd;

                void* pTrayUI_ITrayComponentHost =
                    QueryViaVtable(pThis, TrayUI_vftable_ITrayComponentHost);
                TrayUI_Unhide_Original(pTrayUI_ITrayComponentHost, 0, 0);
            } else {
                g_taskbarsKeptShown.erase(pTrayUI_IInspectable);

                SetTimer(hWnd, kTrayUITimerHide, 0, nullptr);
            }
        }

        UpdatePeekZOrder(hWnd);

        if (wParam) {
            RemoveProp(hWnd, kUpdateTaskbarStatePendingTickCount);
        }
    }

    LRESULT ret =
        TrayUI_WndProc_Original(pThis, hWnd, Msg, wParam, lParam, flag);

    return ret;
}

using CSecondaryTray_v_WndProc_t = LRESULT(
    WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
CSecondaryTray_v_WndProc_t CSecondaryTray_v_WndProc_Original;
LRESULT WINAPI CSecondaryTray_v_WndProc_Hook(void* pThis,
                                             HWND hWnd,
                                             UINT Msg,
                                             WPARAM wParam,
                                             LPARAM lParam) {
    if (Msg == WM_NCCREATE) {
        Wh_Log(L"WM_NCCREATE: %08X", (DWORD)(ULONG_PTR)hWnd);
        AdjustTaskbar(hWnd);
    } else if (Msg == g_retryHideRegisteredMsg) {
        if (!g_taskbarsKeptShown.contains(pThis)) {
            SetTimer(hWnd, kTrayUITimerHide, 0, nullptr);
        }
    } else if (Msg == g_updateTaskbarStateRegisteredMsg) {
        void* pCSecondaryTray_ISecondaryTray =
            QueryViaVtable(pThis, CSecondaryTray_vftable_ISecondaryTray);

        HMONITOR monitor =
            CSecondaryTray_GetMonitor_Original(pCSecondaryTray_ISecondaryTray);

        bool keepShown = ShouldKeepTaskbarShown(monitor);

        bool keptShown = g_taskbarsKeptShown.contains(pThis);

        if (keepShown != keptShown) {
            Wh_Log(L"> keepShown=%d", keepShown);

            if (keepShown) {
                g_taskbarsKeptShown[pThis] = hWnd;

                CSecondaryTray__Unhide_Original(pThis, 0, 0);
            } else {
                g_taskbarsKeptShown.erase(pThis);

                SetTimer(hWnd, kTrayUITimerHide, 0, nullptr);
            }
        }

        UpdatePeekZOrder(hWnd);

        if (wParam) {
            RemoveProp(hWnd, kUpdateTaskbarStatePendingTickCount);
        }
    }

    LRESULT ret =
        CSecondaryTray_v_WndProc_Original(pThis, hWnd, Msg, wParam, lParam);

    return ret;
}

// Notification handling.

using CTaskBand_v_WndProc_t = LRESULT(
    WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
CTaskBand_v_WndProc_t CTaskBand_v_WndProc_Original;
LRESULT WINAPI CTaskBand_v_WndProc_Hook(void* pThis,
                                        HWND hWnd,
                                        UINT Msg,
                                        WPARAM wParam,
                                        LPARAM lParam) {
    if (Msg == g_shellHookMsg) {
        HWND hTarget = (HWND)lParam;
        if (wParam == HSHELL_FLASH) {
            DWORD now = GetTickCount();
            g_lastFlashTick = now;

            bool isNew = true;
            {
                std::lock_guard<std::mutex> guard(g_flashMutex);
                auto it = g_flashing.find(hTarget);
                if (it != g_flashing.end()) {
                    // Repeated blinks don't restart the countdown, a flash
                    // after a quiet period counts as a new notification.
                    isNew = now - it->second.lastFlash > 5000;
                    it->second.lastFlash = now;
                }
            }

            if (isNew) {
                bool important =
                    IsWindowInList(hTarget, g_settings.keepShownPrograms);
                std::lock_guard<std::mutex> guard(g_flashMutex);
                g_flashing[hTarget] = {now, now, important};
                g_hideRetryPending = true;
            }
        } else if (wParam == HSHELL_WINDOWACTIVATED ||
                   wParam == HSHELL_RUDEAPPACTIVATED ||
                   wParam == HSHELL_WINDOWDESTROYED) {
            std::lock_guard<std::mutex> guard(g_flashMutex);
            g_flashing.erase(hTarget);
        }
    }

    return CTaskBand_v_WndProc_Original(pThis, hWnd, Msg, wParam, lParam);
}

bool IsCursorOverTaskbar() {
    POINT pt;
    if (!GetCursorPos(&pt)) {
        return false;
    }

    HWND hWnd = WindowFromPoint(pt);
    return hWnd && IsTaskbarWindow(GetAncestor(hWnd, GA_ROOT));
}

enum class NotificationState {
    none,
    // At least one notification should still be visible.
    showing,
    // All flashing windows had their time on screen.
    dismissed,
};

NotificationState GetNotificationState() {
    HWND hForegroundWnd = GetForegroundWindow();

    std::lock_guard<std::mutex> guard(g_flashMutex);

    NotificationState state = NotificationState::none;
    DWORD now = GetTickCount();
    for (auto it = g_flashing.begin(); it != g_flashing.end();) {
        if (!IsWindow(it->first) || it->first == hForegroundWnd) {
            it = g_flashing.erase(it);
            continue;
        }

        if (it->second.important ||
            now - it->second.since < g_settings.notificationDelayMs) {
            return NotificationState::showing;
        }

        state = NotificationState::dismissed;
        ++it;
    }

    return state;
}

bool IsUserUsingTaskbar() {
    HWND hForegroundWnd = GetForegroundWindow();
    return IsCursorOverTaskbar() ||
           (hForegroundWnd && IsTaskbarWindow(hForegroundWnd));
}

using CTaskListWnd_PermitAutoHide_t = BOOL(WINAPI*)(void* pThis);
CTaskListWnd_PermitAutoHide_t CTaskListWnd_PermitAutoHide_Original;
BOOL WINAPI CTaskListWnd_PermitAutoHide_Hook(void* pThis) {
    BOOL permit = CTaskListWnd_PermitAutoHide_Original(pThis);
    if (!g_settings.timedNotifications || g_peekActive) {
        return permit;
    }

    NotificationState state = GetNotificationState();

    // Windows permits hiding between blinks, which makes the taskbar flicker.
    // Keep it steadily shown instead.
    if (state == NotificationState::showing) {
        return FALSE;
    }

    if (permit) {
        return TRUE;
    }

    return state == NotificationState::dismissed && !IsUserUsingTaskbar();
}

// Stops late blinks of an already hidden notification from showing the taskbar
// again.
bool ShouldBlockUnhide(int unhideRequest) {
    if (!g_settings.timedNotifications || g_peekActive ||
        GetTickCount() - g_lastFlashTick > 1500) {
        return false;
    }

    POINT pt;
    if (GetCursorPos(&pt)) {
        MONITORINFO monitorInfo{
            .cbSize = sizeof(MONITORINFO),
        };
        GetMonitorInfo(MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST),
                       &monitorInfo);
        const RECT& rc = monitorInfo.rcMonitor;

        // The mouse at a screen edge is a request to show the taskbar.
        if (pt.x <= rc.left + 1 || pt.x >= rc.right - 2 ||
            pt.y <= rc.top + 1 || pt.y >= rc.bottom - 2) {
            return false;
        }
    }

    bool block = GetNotificationState() == NotificationState::dismissed &&
                 !IsUserUsingTaskbar();
    Wh_Log(L"Unhide request %d, blocked: %d", unhideRequest, block);
    return block;
}

// Once the countdown ends, ask the taskbars to try hiding again.
void RetryHideAfterNotification() {
    if (!g_hideRetryPending) {
        return;
    }

    {
        std::lock_guard<std::mutex> guard(g_flashMutex);
        DWORD now = GetTickCount();
        for (const auto& [hWnd, info] : g_flashing) {
            if (now - info.since < g_settings.notificationDelayMs) {
                return;
            }
        }
    }

    g_hideRetryPending = false;

    std::unordered_set<HWND> secondaryTaskbarWindows;
    HWND hWnd = FindTaskbarWindows(&secondaryTaskbarWindows);
    if (hWnd) {
        PostMessage(hWnd, g_retryHideRegisteredMsg, 0, 0);
    }

    for (HWND hSecondaryWnd : secondaryTaskbarWindows) {
        PostMessage(hSecondaryWnd, g_retryHideRegisteredMsg, 0, 0);
    }
}

void CALLBACK WinEventProc(HWINEVENTHOOK hWinEventHook,
                           DWORD event,
                           HWND hWnd,
                           LONG idObject,
                           LONG idChild,
                           DWORD dwEventThread,
                           DWORD dwmsEventTime) {
    if (idObject != OBJID_WINDOW ||
        (GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD) || IsTaskbarWindow(hWnd)) {
        return;
    }

    HWND hParentWnd = GetAncestor(hWnd, GA_PARENT);
    if (hParentWnd && hParentWnd != GetDesktopWindow()) {
        return;
    }

    Wh_Log(L"> %08X", (DWORD)(ULONG_PTR)hWnd);

    if (g_pendingEventsTimer) {
        return;
    }

    g_pendingEventsTimer = SetTimer(
        nullptr, 0, 200,
        [](HWND hwnd,         // handle of window for timer messages
           UINT uMsg,         // WM_TIMER message
           UINT_PTR idEvent,  // timer identifier
           DWORD dwTime       // current system time
        ) {
            Wh_Log(L">");

            if (!AdjustAllTaskbarsIfNotPending()) {
                Wh_Log(L"Adjustment already pending, will retry later...");
                return;
            }

            KillTimer(nullptr, g_pendingEventsTimer);
            g_pendingEventsTimer = 0;
        });
}

bool IsKeyDown(int vk) {
    return GetAsyncKeyState(vk) & 0x8000;
}

bool IsPeekKeyDown() {
    bool ctrl = IsKeyDown(VK_CONTROL);
    bool win = IsKeyDown(VK_LWIN) || IsKeyDown(VK_RWIN);

    switch (g_settings.peekKey.load()) {
        case PeekKey::ctrlWin:
            return ctrl && win;
        case PeekKey::winAlt:
            return win && IsKeyDown(VK_MENU);
        case PeekKey::ctrlShift:
            return ctrl && IsKeyDown(VK_SHIFT);
        case PeekKey::rightCtrl:
            return IsKeyDown(VK_RCONTROL);
        case PeekKey::none:
            break;
    }

    return false;
}

// Automatic toggle reset. Only used by the helper thread.
struct {
    HWND foregroundWnd;
    RECT foregroundRect;
    HWND target;
    DWORD targetTick;
    bool mouseDown;
} g_toggleTracking;

bool IsPrimaryButtonDown() {
    return IsKeyDown(GetSystemMetrics(SM_SWAPBUTTON) ? VK_RBUTTON : VK_LBUTTON);
}

// Menus, flyouts and the task switcher shouldn't turn the toggle off.
bool IsShellPopup(HWND hWnd) {
    WCHAR className[64];
    if (!GetClassName(hWnd, className, ARRAYSIZE(className))) {
        return true;
    }

    for (PCWSTR ignored :
         {L"#32768", L"XamlExplorerHostIslandWindow", L"ForegroundStaging",
          L"TopLevelWindowForOverflowXamlIsland",
          L"NotifyIconOverflowWindow"}) {
        if (_wcsicmp(className, ignored) == 0) {
            return true;
        }
    }

    static const std::unordered_set<std::wstring> shellPrograms{
        L"STARTMENUEXPERIENCEHOST.EXE", L"SEARCHHOST.EXE",
        L"SHELLEXPERIENCEHOST.EXE", L"SHELLHOST.EXE"};
    return IsWindowInList(hWnd, shellPrograms);
}

bool DoesWindowNeedTaskbarSpace(HWND hWnd) {
    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);

    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(monitor, &monitorInfo);

    RECT taskbarRect{};
    GetTaskbarRectForMonitor(monitor, &taskbarRect);

    return CanHideTaskbarForWindow(hWnd, monitor, &monitorInfo, &taskbarRect);
}

void StartToggleTracking() {
    g_toggleTracking = {};
    g_toggleTracking.foregroundWnd = GetForegroundWindow();
    GetWindowRect(g_toggleTracking.foregroundWnd,
                  &g_toggleTracking.foregroundRect);
    g_toggleTracking.mouseDown = IsPrimaryButtonDown();
}

bool ShouldResetToggle() {
    ToggleReset toggleReset = g_settings.toggleReset;
    if (toggleReset == ToggleReset::never) {
        return false;
    }

    auto& t = g_toggleTracking;

    // Wait until a click or a drag is finished.
    if (IsPrimaryButtonDown()) {
        t.mouseDown = true;
        return false;
    }

    HWND hForegroundWnd = GetForegroundWindow();
    RECT rect{};
    GetWindowRect(hForegroundWnd, &rect);

    HWND target = nullptr;
    if (t.mouseDown) {
        t.mouseDown = false;

        // The window under the cursor, which also covers dropping a file on a
        // window which doesn't get activated.
        POINT pt;
        if (GetCursorPos(&pt)) {
            target = GetAncestor(WindowFromPoint(pt), GA_ROOT);
        }
    } else if (hForegroundWnd != t.foregroundWnd ||
               !EqualRect(&rect, &t.foregroundRect)) {
        target = hForegroundWnd;
    }

    t.foregroundWnd = hForegroundWnd;
    t.foregroundRect = rect;

    if (target) {
        // Check a bit later, to let window animations finish.
        t.target = target;
        t.targetTick = GetTickCount();
    }

    if (!t.target || GetTickCount() - t.targetTick < 250) {
        return false;
    }

    HWND hWnd = t.target;
    t.target = nullptr;

    if (!IsWindow(hWnd) || IsTaskbarWindow(hWnd) || IsShellPopup(hWnd)) {
        return false;
    }

    return toggleReset == ToggleReset::anyWindow ||
           DoesWindowNeedTaskbarSpace(hWnd);
}

void CALLBACK PeekTimerProc(HWND, UINT, UINT_PTR, DWORD) {
    // Only touched by the helper thread.
    static DWORD downSince;
    static bool pressed;
    static bool triggered;

    bool active = g_peekActive;

    if (IsPeekKeyDown()) {
        if (!pressed) {
            pressed = true;
            downSince = GetTickCount();
        }

        if (!triggered &&
            GetTickCount() - downSince >= g_settings.holdDelayMs) {
            triggered = true;
            active = g_settings.toggle ? !active : true;
        }
    } else {
        pressed = false;
        triggered = false;
        if (!g_settings.toggle) {
            active = false;
        }
    }

    if (g_settings.toggle && g_peekActive && active && !pressed &&
        ShouldResetToggle()) {
        active = false;
    }

    if (active != g_peekActive) {
        if (active && g_settings.toggle) {
            StartToggleTracking();
        }

        g_peekActive = active;
        AdjustAllTaskbars();
    }

    RetryHideAfterNotification();
}

DWORD WINAPI WinEventHookThread(LPVOID lpThreadParameter) {
    UINT_PTR peekTimer = SetTimer(nullptr, 0, 30, PeekTimerProc);

    HWINEVENTHOOK winObjectEventHook1 =
        SetWinEventHook(EVENT_OBJECT_CREATE, EVENT_OBJECT_HIDE, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winObjectEventHook1) {
        Wh_Log(L"Error: SetWinEventHook");
    }

    HWINEVENTHOOK winObjectEventHook2 = SetWinEventHook(
        EVENT_OBJECT_LOCATIONCHANGE, EVENT_OBJECT_LOCATIONCHANGE, nullptr,
        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winObjectEventHook2) {
        Wh_Log(L"Error: SetWinEventHook");
    }

    HWINEVENTHOOK winObjectEventHook3 =
        SetWinEventHook(EVENT_OBJECT_CLOAKED, EVENT_OBJECT_UNCLOAKED, nullptr,
                        WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
    if (!winObjectEventHook3) {
        Wh_Log(L"Error: SetWinEventHook");
    }

    HWINEVENTHOOK winSystemEventHook1 = nullptr;
    if (g_settings.foregroundWindowOnly) {
        winSystemEventHook1 =
            SetWinEventHook(EVENT_SYSTEM_FOREGROUND, EVENT_SYSTEM_FOREGROUND,
                            nullptr, WinEventProc, 0, 0, WINEVENT_OUTOFCONTEXT);
        if (!winSystemEventHook1) {
            Wh_Log(L"Error: SetWinEventHook");
        }
    }

    BOOL bRet;
    MSG msg;
    while ((bRet = GetMessage(&msg, NULL, 0, 0)) != 0) {
        if (bRet == -1) {
            msg.wParam = 0;
            break;
        }

        if (msg.hwnd == NULL && msg.message == WM_APP) {
            PostQuitMessage(0);
            continue;
        }

        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    if (winObjectEventHook1) {
        UnhookWinEvent(winObjectEventHook1);
    }

    if (winObjectEventHook2) {
        UnhookWinEvent(winObjectEventHook2);
    }

    if (winObjectEventHook3) {
        UnhookWinEvent(winObjectEventHook3);
    }

    if (winSystemEventHook1) {
        UnhookWinEvent(winSystemEventHook1);
    }

    if (peekTimer) {
        KillTimer(nullptr, peekTimer);
    }

    g_peekActive = false;

    return 0;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

WinVersion GetExplorerVersion() {
    VS_FIXEDFILEINFO* fixedFileInfo = GetModuleVersionInfo(nullptr, nullptr);
    if (!fixedFileInfo) {
        return WinVersion::Unsupported;
    }

    WORD major = HIWORD(fixedFileInfo->dwFileVersionMS);
    WORD minor = LOWORD(fixedFileInfo->dwFileVersionMS);
    WORD build = HIWORD(fixedFileInfo->dwFileVersionLS);
    WORD qfe = LOWORD(fixedFileInfo->dwFileVersionLS);

    Wh_Log(L"Version: %u.%u.%u.%u", major, minor, build, qfe);

    switch (major) {
        case 10:
            if (build < 22000) {
                return WinVersion::Win10;
            } else if (build < 26100) {
                return WinVersion::Win11;
            } else {
                return WinVersion::Win11_24H2;
            }
            break;
    }

    return WinVersion::Unsupported;
}

// Animation speed. TrayUI::SlideWindow runs its own loop based on GetTickCount
// and Sleep, so both are adjusted for the thread while it runs.

std::atomic<DWORD> g_slideWindowThreadId;
int g_slideWindowSpeedup;
double g_slideWindowStartTime;
double g_slideWindowLastFrameStartTime;

double TimerGetSeconds() {
    LARGE_INTEGER counter, frequency;
    QueryPerformanceCounter(&counter);
    QueryPerformanceFrequency(&frequency);
    return static_cast<double>(counter.QuadPart) / frequency.QuadPart;
}

using TrayUI_SlideWindow_t = void(WINAPI*)(void* pThis,
                                           HWND hWnd,
                                           const RECT* rect,
                                           HMONITOR monitor,
                                           bool show,
                                           bool animate);
TrayUI_SlideWindow_t TrayUI_SlideWindow_Original;
void WINAPI TrayUI_SlideWindow_Hook(void* pThis,
                                    HWND hWnd,
                                    const RECT* rect,
                                    HMONITOR monitor,
                                    bool show,
                                    bool animate) {
    if (!g_settings.customAnimation) {
        TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show, animate);
        return;
    }

    g_slideWindowSpeedup =
        show ? g_settings.showSpeedup : g_settings.hideSpeedup;
    g_slideWindowStartTime = TimerGetSeconds();
    g_slideWindowLastFrameStartTime = g_slideWindowStartTime;
    g_slideWindowThreadId = GetCurrentThreadId();

    TrayUI_SlideWindow_Original(pThis, hWnd, rect, monitor, show, animate);

    g_slideWindowThreadId = 0;
}

using GetTickCount_t = decltype(&GetTickCount);
GetTickCount_t GetTickCount_Original;
DWORD WINAPI GetTickCount_Hook() {
    if (g_slideWindowThreadId != GetCurrentThreadId()) {
        return GetTickCount_Original();
    }

    return (g_slideWindowLastFrameStartTime - g_slideWindowStartTime) *
               1000.0 * (g_slideWindowSpeedup / 100.0) +
           0.5;
}

using Sleep_t = decltype(&Sleep);
Sleep_t Sleep_Original;
void WINAPI Sleep_Hook(DWORD dwMilliseconds) {
    if (g_slideWindowThreadId != GetCurrentThreadId()) {
        Sleep_Original(dwMilliseconds);
        return;
    }

    double frameTotalTime = 1000.0 / g_settings.frameRate;
    double frameElapsedTime =
        (TimerGetSeconds() - g_slideWindowLastFrameStartTime) * 1000.0;

    int sleepTime = frameTotalTime - frameElapsedTime + 0.5;
    if (sleepTime > 0) {
        Sleep_Original(sleepTime);
    }

    g_slideWindowLastFrameStartTime = TimerGetSeconds();
}

bool HookTaskbarSymbols() {
    HMODULE module;
    if (g_winVersion <= WinVersion::Win10) {
        module = GetModuleHandle(nullptr);
    } else {
        module = LoadLibrary(L"taskbar.dll");
        if (!module) {
            Wh_Log(L"Couldn't load taskbar.dll");
            return false;
        }
    }

    // Taskbar.dll, explorer.exe
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {
                // Windows 11.
                LR"(const TrayUI::`vftable'{for `IInspectable'})",

                // Windows 10.
                LR"(const TrayUI::`vftable'{for `ITrayDeskBand'})",
            },
            &TrayUI_vftable_IInspectable,
        },
        {
            {LR"(const TrayUI::`vftable'{for `ITrayComponentHost'})"},
            &TrayUI_vftable_ITrayComponentHost,
        },
        {
            {LR"(const CSecondaryTray::`vftable'{for `ISecondaryTray'})"},
            &CSecondaryTray_vftable_ISecondaryTray,
        },
        {
            {LR"(public: virtual struct HMONITOR__ * __cdecl TrayUI::GetStuckMonitor(void))"},
            &TrayUI_GetStuckMonitor_Original,
        },
        {
            {LR"(public: virtual struct HMONITOR__ * __cdecl CSecondaryTray::GetMonitor(void))"},
            &CSecondaryTray_GetMonitor_Original,
        },
        {
            {LR"(public: virtual bool __cdecl TrayUI::GetStuckRectForMonitor(struct HMONITOR__ *,struct tagRECT *))"},
            &TrayUI_GetStuckRectForMonitor_Original,
            nullptr,
            true,  // Windows 11.
        },
        {
            {LR"(public: virtual struct tagRECT __cdecl TrayUI::GetStuckRectForMonitor(struct HMONITOR__ *))"},
            &TrayUI_GetStuckRectForMonitor_Win10_Original,
            nullptr,
            true,  // Windows 10.
        },
        {
            {LR"(public: void __cdecl TrayUI::_Hide(void))"},
            &TrayUI__Hide_Original,
            TrayUI__Hide_Hook,
        },
        {
            {LR"(private: void __cdecl CSecondaryTray::_AutoHide(bool))"},
            &CSecondaryTray__AutoHide_Original,
            CSecondaryTray__AutoHide_Hook,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest))"},
            &TrayUI_Unhide_Original,
            TrayUI_Unhide_Hook,
        },
        {
            {LR"(private: void __cdecl CSecondaryTray::_Unhide(enum TrayCommon::TrayUnhideFlags,enum TrayCommon::UnhideRequest))"},
            &CSecondaryTray__Unhide_Original,
            CSecondaryTray__Unhide_Hook,
        },
        {
            {LR"(public: virtual __int64 __cdecl TrayUI::WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64,bool *))"},
            &TrayUI_WndProc_Original,
            TrayUI_WndProc_Hook,
        },
        {
            {LR"(private: virtual __int64 __cdecl CSecondaryTray::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &CSecondaryTray_v_WndProc_Original,
            CSecondaryTray_v_WndProc_Hook,
        },
        // Notification handling, optional so the rest works without it.
        {
            {LR"(protected: virtual __int64 __cdecl CTaskBand::v_WndProc(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &CTaskBand_v_WndProc_Original,
            CTaskBand_v_WndProc_Hook,
            true,
        },
        {
            {LR"(public: virtual int __cdecl CTaskListWnd::PermitAutoHide(void))"},
            &CTaskListWnd_PermitAutoHide_Original,
            CTaskListWnd_PermitAutoHide_Hook,
            true,
        },
        // Animation speed, optional as well.
        {
            {LR"(public: virtual void __cdecl TrayUI::SlideWindow(struct HWND__ *,struct tagRECT const *,struct HMONITOR__ *,bool,bool))"},
            &TrayUI_SlideWindow_Original,
            TrayUI_SlideWindow_Hook,
            true,
        },
    };

    return HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks));
}

bool SettingEquals(PCWSTR name, PCWSTR value) {
    PCWSTR setting = Wh_GetStringSetting(name);
    bool equals = wcscmp(setting, value) == 0;
    Wh_FreeStringSetting(setting);
    return equals;
}

void LoadProgramList(PCWSTR name, std::unordered_set<std::wstring>* programs) {
    programs->clear();

    for (int i = 0;; i++) {
        PCWSTR program = Wh_GetStringSetting(L"%s[%d]", name, i);
        std::wstring programUpper = program;
        Wh_FreeStringSetting(program);

        if (programUpper.empty()) {
            break;
        }

        LCMapStringEx(
            LOCALE_NAME_USER_DEFAULT, LCMAP_UPPERCASE, &programUpper[0],
            static_cast<int>(programUpper.length()), &programUpper[0],
            static_cast<int>(programUpper.length()), nullptr, nullptr, 0);
        programs->insert(std::move(programUpper));
    }
}

DWORD LoadMilliseconds(PCWSTR name) {
    int value = Wh_GetIntSetting(name);
    return value < 0 ? 0 : value > 600000 ? 600000 : value;
}

void LoadSettings() {
    g_settings.mode = SettingEquals(L"autoHide.mode", L"maximized")
                          ? Mode::maximized
                      : SettingEquals(L"autoHide.mode", L"never")
                          ? Mode::never
                          : Mode::intersected;
    g_settings.foregroundWindowOnly =
        Wh_GetIntSetting(L"autoHide.foregroundWindowOnly");
    g_settings.primaryMonitorOnly =
        Wh_GetIntSetting(L"autoHide.primaryMonitorOnly");
    LoadProgramList(L"autoHide.excludedPrograms", &g_settings.excludedPrograms);

    g_settings.timedNotifications =
        !SettingEquals(L"notifications.behavior", L"windows");
    g_settings.notificationDelayMs = LoadMilliseconds(L"notifications.delayMs");
    LoadProgramList(L"notifications.keepShownPrograms",
                    &g_settings.keepShownPrograms);

    PeekKey key = PeekKey::ctrlWin;
    if (SettingEquals(L"shortcut.key", L"winAlt")) {
        key = PeekKey::winAlt;
    } else if (SettingEquals(L"shortcut.key", L"ctrlShift")) {
        key = PeekKey::ctrlShift;
    } else if (SettingEquals(L"shortcut.key", L"rightCtrl")) {
        key = PeekKey::rightCtrl;
    } else if (SettingEquals(L"shortcut.key", L"none")) {
        key = PeekKey::none;
    }
    g_settings.peekKey = key;
    g_settings.toggle = SettingEquals(L"shortcut.action", L"toggle");
    g_settings.toggleReset =
        SettingEquals(L"shortcut.toggleReset", L"never") ? ToggleReset::never
        : SettingEquals(L"shortcut.toggleReset", L"anyWindow")
            ? ToggleReset::anyWindow
            : ToggleReset::covering;
    g_settings.holdDelayMs = LoadMilliseconds(L"shortcut.holdDelayMs");

    g_settings.customAnimation = Wh_GetIntSetting(L"animation.enabled");
    int showSpeedup = Wh_GetIntSetting(L"animation.showSpeedup");
    g_settings.showSpeedup = showSpeedup > 0 ? showSpeedup : 100;
    int hideSpeedup = Wh_GetIntSetting(L"animation.hideSpeedup");
    g_settings.hideSpeedup = hideSpeedup > 0 ? hideSpeedup : 100;
    int frameRate = Wh_GetIntSetting(L"animation.frameRate");
    g_settings.frameRate = frameRate > 0 ? frameRate : 90;
}

BOOL Wh_ModInit() {
    Wh_Log(L">");

    LoadSettings();

    HMODULE hUser32Module = LoadLibrary(L"user32.dll");
    if (hUser32Module) {
        pIsWindowArranged = (IsWindowArranged_t)GetProcAddress(
            hUser32Module, "IsWindowArranged");
    }

    g_winVersion = GetExplorerVersion();
    if (g_winVersion == WinVersion::Unsupported) {
        Wh_Log(L"Unsupported Windows version");
        return FALSE;
    }

    if (!HookTaskbarSymbols()) {
        return FALSE;
    }

    HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
    auto pKernelBaseGetTickCount = (decltype(&GetTickCount))GetProcAddress(
        kernelBaseModule, "GetTickCount");
    WindhawkUtils::Wh_SetFunctionHookT(
        pKernelBaseGetTickCount, GetTickCount_Hook, &GetTickCount_Original);
    auto pKernelBaseSleep =
        (decltype(&Sleep))GetProcAddress(kernelBaseModule, "Sleep");
    WindhawkUtils::Wh_SetFunctionHookT(pKernelBaseSleep, Sleep_Hook,
                                       &Sleep_Original);

    return TRUE;
}

void Wh_ModAfterInit() {
    Wh_Log(L">");

    WNDCLASS wndclass;
    if (GetClassInfo(GetModuleHandle(nullptr), L"Shell_TrayWnd", &wndclass)) {
        AdjustAllTaskbars();
    }
}

void Wh_ModUninit() {
    Wh_Log(L">");

    if (g_winEventHookThread) {
        PostThreadMessage(GetThreadId(g_winEventHookThread), WM_APP, 0, 0);
        WaitForSingleObject(g_winEventHookThread, INFINITE);
        CloseHandle(g_winEventHookThread);
        g_winEventHookThread = nullptr;
    }

    if (g_wasAutoHideDisabled) {
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (hTaskbarWnd) {
            SendMessage(hTaskbarWnd, kHandleTrayPrivateSettingMessage,
                        kTrayPrivateSettingAutoHideSet, FALSE);
        }
    }
}

void Wh_ModSettingsChanged() {
    Wh_Log(L">");

    // Stop the helper thread before replacing the settings, it restarts with
    // the next adjustment.
    {
        std::lock_guard<std::mutex> guard(g_winEventHookThreadMutex);

        if (g_winEventHookThread) {
            PostThreadMessage(GetThreadId(g_winEventHookThread), WM_APP, 0, 0);
            WaitForSingleObject(g_winEventHookThread, INFINITE);
            CloseHandle(g_winEventHookThread);
            g_winEventHookThread = nullptr;
        }
    }

    LoadSettings();

    {
        std::lock_guard<std::mutex> guard(g_flashMutex);
        g_flashing.clear();
    }

    AdjustAllTaskbars();
}
