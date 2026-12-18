# Voxage
Voxage is a (work-in-progress) Voxel Game Engine that aims to primarily allow for the creation of game worlds easier.

## Features
Checked items below are currently included. Unchecked are planned.
- [x] Voxel Rendering
- [x] World Editing
- [ ] Data-Driven VoxelStates
- [ ] Data-Driven Entities
- [ ] Optimized Rendering
- [ ] Scripting

## Usage
Right now, Voxage isn't in a state where you can use it as a Game Engine.

However, you can check out the current prototype by entering the folder and running the following with Developer Command Prompt for VS 2022:

```
.\build-VisualStudio2022.bat
msbuild voxage.sln /t:Rebuild /p:Configuration=Debug /p:Platform=x64
.\bin\Debug\raylib-quickstart-main.exe
```

However, you can also just go to the same directory and run the .exe you find there.

If you press 'E', a voxel will be placed at your position. 'R' will remove it.