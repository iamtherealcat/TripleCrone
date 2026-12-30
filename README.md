# TripleCrone

![TripleCrone menu and interactive 3D preview](docs/preview.jpg)

Drag labels between slots, rotate a 3D character and zoom in on the result. TripleCrone is a standalone Dear ImGui menu for Windows with blue card headers, two columns of controls and a sliding preview.

| Controls | Label swap | Rotation | Settings |
| --- | --- | --- | --- |
| ![Controls](docs/controls.png) | ![Label swap](docs/label-swap.png) | ![Rotation](docs/rotation.png) | ![Settings](docs/settings.png) |

## Try it

- Open **Aimbot → Esp** and drag the health label onto the weapon label to swap them. Right-click a bar to change its color.
- Click a key badge in a card header and press a key to edit the binding.
- Drag the title bar to move the menu. The smaller status panels have their own handles.
- Open **Executor** to try the local text editor and its confirmation dialogs. It does not execute scripts.
- Drag the character to rotate it, scroll to zoom and double-click to reset the view. **Ctrl + wheel** scales the menu. **F11** restores the default scale.

All controls use local sample data. The application runs independently of games and online services.

## Build on Windows

1. Clone the repository or extract the entire source ZIP.
2. Open [TripleCrone.sln](TripleCrone.sln) in Visual Studio 2026 with **Desktop development with C++**, the v145 toolset and a Windows SDK installed.
3. Choose **Release | x64** and press **Ctrl+F5**. The build embeds the fonts, icons, avatar and 3D model in `bin/Release/TripleCrone.exe`.

Run `.\build.ps1 -Test` from PowerShell in the repository root to build the solution and run the offline smoke, input and window checks.

## Source layout

Start with [gui.cpp](framework/gui.cpp) for the interface or [main.cpp](framework/main.cpp) for the Windows host. The [project](framework/TripleCrone.vcxproj) groups [headers](framework/headers), [rendering helpers](framework/helpers), [widgets](framework/widgets), [settings](framework/settings), [resources](framework/data) and [input tests](framework/tests). The [property sheet](framework/settings/Project.props) defines the build paths.

## Design and licenses

Design reference: [Ostin’s TripleCrone showcase](https://www.youtube.com/watch?v=bY1PJ8lElNw). Standalone C++20 and DirectX 11 implementation by [Code Engine](https://discord.gg/f2JN3Uxuhp). See [third-party licenses](LICENSES.md).
