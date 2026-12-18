# -OpenGL-GeoTerrain-3D-DEM-LiDAR-Explorer

# GeoTerrain 3D — DEM & LiDAR Explorer

**University Computer Graphics Final Project**

## Overview

GeoTerrain 3D is an interactive 3D terrain visualization and LiDAR exploration application developed in C using the legacy OpenGL fixed-function pipeline.

The application displays a Digital Elevation Model (DEM), simulated LiDAR point clouds, terrain elevation information, and other terrain visualization effects.

## How to Run

1. Extract the entire delivery folder from the ZIP archive.
2. Open the extracted folder.
3. Double-click `GeoTerrain3D.exe`.
4. Alternatively, double-click `Run_GeoTerrain3D.bat`.

No Code::Blocks installation or source-code compilation is required to run the packaged application.

Keep the `data` folder alongside the executable because it contains the sample DEM file.

## Controls

| Key / Mouse | Function |
|---|---|
| W | Toggle wireframe / solid rendering |
| 1 | Toggle terrain |
| 2 | Toggle LiDAR points |
| 3 | Toggle contour lines |
| 4 | Toggle hillshade |
| L | Toggle lighting |
| R | Toggle reflection |
| S | Toggle shadows |
| F | Toggle fog |
| C | Toggle elevation coloring |
| + / - | Change LiDAR point size |
| Arrow keys | Camera movement |
| Left mouse drag | Orbit camera |
| Right mouse drag | Pan camera |
| Mouse wheel | Zoom |
| Double-click | Inspect terrain location |
| ESC | Exit application |

## Technologies

- C programming language
- OpenGL
- Win32 API
- WGL
- GLU
- Code::Blocks
- GNU GCC / MinGW

## Main Features

- 3D Digital Elevation Model visualization.
- Procedural terrain generation.
- ESRI ASCII DEM loading.
- Simulated LiDAR point cloud.
- Ground, vegetation, and building classifications.
- Terrain elevation coloring.
- Terrain hillshade.
- Contour visualization.
- Interactive camera controls.
- OpenGL lighting and rendering effects.
- On-screen information HUD.

## Project Structure

- `GeoTerrain3D.exe` — Compiled Windows application.
- `Run_GeoTerrain3D.bat` — Launcher that sets the correct working directory.
- `data/` — Sample terrain data.
- `source_code/` — C source files and headers.

## Notes

The LiDAR points are procedurally simulated for visualization and demonstration purposes. They do not represent an actual field survey.

The application is intended for compatible Windows systems with graphics drivers supporting the required OpenGL functionality.

If the application does not start, check whether required compiler runtime DLLs are present alongside the executable.

---
GeoTerrain 3D — Computer Graphics Final Project
