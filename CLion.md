# Сборка в CLion

Проект настраивается через корневой `CMakeLists.txt` и пресеты `CMakePresets.json`.
Для сборки нужны Windows, Visual Studio 2026 с MSVC v145, Windows SDK и компонент MFC.

1. Откройте в CLion корневую папку репозитория.
2. В `Settings | Build, Execution, Deployment | Toolchains` выберите toolchain `Visual Studio`.
3. Дождитесь импорта пресетов `CLion Debug (Win32, MSVC v145)` и `CLion Release (Win32, MSVC v145)` в настройках CMake.
4. Собирайте цель `Painter` или `BMViewer`; цель `BMViewerTests` запускает тесты растровой интерполяции.

Пресеты также можно использовать из Developer PowerShell для Visual Studio:

```powershell
cmake --preset clion-debug
cmake --build --preset clion-debug
ctest --preset clion-debug
```