# Windhawk Mods

A collection of custom [Windhawk](https://windhawk.net/) mods for Windows, developed by [michaljef](https://github.com/michaljef).

This repository contains independent modifications focused on extending and improving various aspects of the Windows experience.

Mods are developed and maintained separately, with each having its own source code, configuration and documentation.

## Mods

### 01. Smart Taskbar Auto-hide

<sub>`taskbar-autohide-universal` · v1.1 · Windows · x86-64</sub>

A comprehensive taskbar modification combining four existing functionalities with additional customization options, bringing greater control over Windows taskbar visibility and behavior.

**Features**

- **Smart auto-hide** – Automatically hides the taskbar only when a window needs the additional screen space, such as maximized, fullscreen or overlapping windows.
- **Notification handling** – Automatically re-hides the taskbar after background application notifications, with configurable delays and an option to exclude important applications, or keep it hidden,
- **Keyboard shortcut** – Temporarily displays the taskbar above other windows, including fullscreen applications. Supports both hold and toggle modes, with optional automatic toggle reset when interacting with windows that need the screen space.
- **Animation speed** – Customizes the taskbar auto-hide animation speed and frame rate.
- **Visibility timing** – Configurable hide and show delays, allowing finer control over when the taskbar appears and disappears.
- **Mouse sensitivity** – Adjusts how easily the taskbar is revealed when moving the cursor to the screen edge.
- **Overlap tolerance** – Ignores windows that only slightly overlap the taskbar, preventing unnecessary hiding.
- **Dead zones** – Defines screen-edge areas where mouse movement does not reveal the taskbar, with configurable conditions and application-specific rules.
- **Per-monitor settings** – Configures individual taskbar behavior for different monitors.
- **Application profiles** – Overrides general and monitor-specific settings for individual applications, including visibility modes, overlap tolerance and timing.
- **Virtual desktops** – Option to apply the modification across all virtual desktops.

**Preview**

![Smart auto-hide](https://raw.githubusercontent.com/michaljef/windhawk-mods/refs/heads/main/assets/Autohide.webp)

![Notification handling](https://raw.githubusercontent.com/michaljef/windhawk-mods/refs/heads/main/assets/Notification-Autohide.webp)

![Keyboard shortcut](https://raw.githubusercontent.com/michaljef/windhawk-mods/refs/heads/main/assets/Shortcut-Preview.webp)

![Animation speed](https://raw.githubusercontent.com/michaljef/windhawk-mods/refs/heads/main/assets/Autohide-Speed.webp)

![Deadzone](https://raw.githubusercontent.com/michaljef/windhawk-mods/refs/heads/main/assets/Deadzone.webp)

**Notes**

- Disable the original *Taskbar auto-hide when maximized*, *Better Taskbar Autohide* and *Taskbar auto-hide speed* mods before enabling this one. They conflict with this modification.
- The mod automatically enables the native Windows taskbar auto-hide setting while loaded.
- Notification handling reacts to flashing application windows, not Windows toast notifications.
- A hidden taskbar cannot display a flashing application button.
- The keyboard shortcut might not work while an elevated application is focused.
- Monitor-specific settings are matched using a part of the monitor ID. These IDs are available in the mod log.
- Application profiles take precedence over monitor settings, while individual inherited values fall back to the general configuration.

**Credits and licensing**

This mod is a modified, combined fork of three existing projects, extended with additional functionality and configuration options.

| Component | Original project | Author |
| --- | --- | --- |
| Smart auto-hide | [Taskbar auto-hide when maximized](https://windhawk.net/mods/taskbar-auto-hide-when-maximized) | [m417z](https://github.com/m417z) |
| Notification handling | [Better Taskbar Autohide](https://windhawk.net/mods/taskbar-autohide-better) | [Cirn09](https://github.com/Cirn09) |
| Animation speed | [Taskbar auto-hide speed](https://windhawk.net/mods/taskbar-auto-hide-speed) | [m417z](https://github.com/m417z) |

The following functionality was newly implemented as part of this modification:

- Keyboard shortcut with hold and toggle modes, including automatic toggle reset.
- Configurable hide and show delays.
- Mouse reveal sensitivity.
- Dead zones with configurable conditions and application-specific rules.
- Overlap tolerance.
- Per-monitor settings.
- Application profiles.
- Option to apply settings across all virtual desktops.
- Configurable list of important applications for notification handling.

Additional modifications include unified settings, reworked notification timing to prevent flickering and removal of support for the legacy ExplorerPatcher taskbar.

Developed by [michaljef](https://michaljef.pages.dev), with assistance from **Claude Sonnet** and **Claude Code** by Anthropic.

The combined work is distributed under the **GNU General Public License v3.0 (GPL-3.0)**.

The portions derived from *Better Taskbar Autohide* retain their original MIT License notice.

See the source file for the complete copyright and license notices.

---

## Installation

Each mod is distributed as an individual Windhawk source file (`.wh.cpp`).

Unless stated otherwise, mods in this repository are not necessarily available through the official Windhawk repository and may require manual installation.

### Manual installation

1. Download and install [Windhawk](https://windhawk.net/).
2. Open Windhawk.
3. Navigate to **Create a new mod**.
4. Open the corresponding `.wh.cpp` source file from this repository.
5. Copy its entire contents into the Windhawk code editor.
6. Select **Compile Mod**.
7. Once compilation succeeds, enable the mod.

Each mod has its own source file and can be installed independently.

## License

Licensing may differ between individual mods depending on their original sources and contributions.

Refer to the individual mod documentation and source files for applicable licenses and copyright notices.
