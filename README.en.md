# NativeIsland for Windows

[Turkish README](README.md) · [Feature matrix](docs/COMPETITOR_PARITY.md) · [Test report](docs/TEST_REPORT.md) · [Limitations](docs/KNOWN_LIMITATIONS.md)

NativeIsland is a C++20 overlay for Windows 10 2004 and newer, including Windows 11 x64. Win32 owns the windows and input. Direct2D, DirectWrite and DirectComposition draw the capsule and drop. The development branch is a preview. The latest published installer may differ.

## Build and check

Install Visual Studio 2022 with Desktop development with C++, a recent Windows SDK and CMake 3.25 or later. Run the following in a Developer PowerShell at the repository root.

```powershell
cmake --preset vs2022-x64
cmake --build --preset release
ctest --preset release
.\out\build\vs2022-x64\Release\NativeIsland.exe --desktop-ui
```

Use an ordinary user account. Windows notification access requires a correctly signed package, package identity and explicit permission. A CI package marked unsigned is a validation artifact. Keep SmartScreen and certificate checks enabled. Read the [installation notes](docs/single-file-installer.md) before using an existing [published build](https://github.com/ajaroste/NativeIsland/releases). Exit from the tray before updating. User data lives in the NativeIsland directory under LocalAppData.

## Use the development build

* In Settings → Modules, stop or restart the media session, mixer and system monitor services independently. Notification access has a separate setting.
* Hover over the island. Click to pin when enabled. In Settings → Widgets, choose a card for each corner or leave it empty. Selecting a card twice swaps its position. Glass highlights are optional.
* Open Quick tools from the tray or press **Ctrl+Alt+Space**. Under Settings → Clipboard change the shortcut, including disabling it. If Windows refuses registration the tray still works. Search Start menu entries and packaged apps. **Ctrl+D** toggles a session favorite. **Enter** opens the selection. **Esc** hides the panel.
* Begin a local file search with **/** followed by two or more letters. Use **Down**, then **Space** to preview a result or **Enter** to reveal it. Windows Search must index that location. Click a file on the shelf for the same preview. Images and UTF-8 text have size limits.
* The four note slots are plain UTF-8 files, saved after 900 ms of inactivity or with **Ctrl+S**. Slot one uses the previous quick-note.utf8 file. Avoid confidential notes. Use the stopwatch or a 1–180 minute countdown.
* Choose Weather for a supported city. On approval, MET Norway receives the city center coordinates and your IP address. The local cache respects a one-hour minimum and server expiry. Forecast times are UTC. [MET Norway](https://api.met.no/weatherapi/locationforecast/2.0/documentation) data is available under [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). NativeIsland aggregates daily ranges and estimates apparent temperature.
* For local lyrics, place a UTF-8 file named `Artist - Title.lrc` in `%LOCALAPPDATA%\NativeIsland\lyrics`. Use exact GSMTC metadata and restart playback. No track query leaves the PC. The tray cycles through sessions and automatic selection.
* In the reminder form try `tea in 10 min`. Review the date before saving. Import one-time UTC or all-day events via **Import ICS**. This copies local reminders. Google Calendar and Google Tasks have separate [authorization instructions](docs/google-calendar-setup.md).
* Under System controls, radio changes require OS permission and a separate confirmation. The memory menu requests a normal window close after confirmation. Foreground time tracking starts disabled, is session-only and clears when switched off.
* The screenshot menu copies visible desktop pixels after three seconds. Select the intended window during the delay. Other windows in that rectangle may be included. PNG export requires a new file name. Region selection opens Windows Snipping Tool.
* Clipboard monitoring defaults to off. To exclude apps, list one executable name per line in UTF-8 `%LOCALAPPDATA%\NativeIsland\clipboard-exclude.txt` and restart monitoring. The owner can be a broker. Avoid enabling history when handling secrets. Optional encrypted persistence is limited to pinned text, uses current-user DPAPI and requires pin expiry to be off. Disabling history clears saved pins.

Main panels use the Windows display language with English fallback. Some less common prompts are still in Turkish. See [licenses](docs/THIRD_PARTY.md) and [performance evidence](docs/BENCHMARK.md).

## Additional tools

Pomodoro starts four 25-minute work sessions with three 5-minute breaks and a final 15-minute break. Stop cancels the cycle. It shares the countdown timer.

Choose **JPEG / BMP → PNG** for up to 32 images within the preview limits. The export uses new names such as `photo.jpg.png`. Existing targets are skipped. Cancellation can take effect after the current file. Finished outputs remain in place.

The tray's AI links open the selected website in the default browser. NativeIsland does not attach local queries, notes or clipboard contents.
