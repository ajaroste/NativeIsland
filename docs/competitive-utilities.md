# Competitive utilities — first increment

Independent C++ implementation; no PixelPerch code/assets copied. No taskbar/Dock manipulation. Utility window is lazy-created, Start menu indexing runs on a bounded worker only on demand, and countdown timer is inactive unless started. Ctrl+Alt+Space chosen to avoid the Windows Alt+Space system menu; tray entry remains available if registration fails. Reduced-motion page transitions no longer start a fade timer.

Implemented: Start-menu shortcut search, local explicit-save note, bounded arithmetic, focus/countdown timer, Windows Settings deep links. Pending: indexed file search, UWP app search, rich quick preview, lyrics, weather, actual Wi-Fi/Bluetooth switches, brightness control, glass rendering, full widget lifecycle, additional calendar providers, image/file conversion, screenshot tools, app usage tracking, signed update & Microsoft Store distribution. These are not claimed as complete.

Windows verification: build and ctest via existing Actions; manually check hotkey conflict fallback, search double-click and Enter, non-ASCII notes and save failure, timer while hidden, DPI transitions, closing app during indexing, and reduced-motion transitions. Real-world resource usage and 168h endurance require Windows hardware measurements.
