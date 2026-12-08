This document provides an overview and structure for agents interacting with the `romm-vita-skeleton` directory. It highlights key areas and also explains how to best navigate and utilize its components.

---

## Directory Structure Overview

### Root-Level Files:
- `CMakeLists.txt`: Configuration file for CMake build system.
- `README.md`: Documentation for understanding and setting up the skeleton structure.

---

### `assets` Directory
This directory contains resources such as icons, fonts, and platform-specific assets.

#### Subdirectories:
1. **`platforms/`**:
    - Contains graphics and icons relevant to various gaming platforms, such as `platform_psvita.png`, `platform_psx.svg`, `platform_n64.png`, etc.
    - Example files:
      - `psvita.ico`
      - `platform_psx.png`

2. **`fonts/`**:
    - This folder includes font resources like TTF files and pre-rendered font atlases.
    - Example files:
      - `InterDisplay-SemiBold.ttf`
      - `inter_atlas.png`

---

### `src` Directory
This is the main source code directory, housing various modules of the application.

#### Categories:
1. **Core Application:**
    - `main.c`: Entry point of the application.
    - `app.c`, `app.h`: Application-level logic and definitions.

2. **Utilities:**
    - `util.c`, `util.h`: General utility functions and helpers.
    - `json_utils.c`, `json_utils.h`: JSON parsing utilities.

3. **UI Components:**
    - `ui.c`, `ui.h`: User interface logic.
    - `ui_shell.c`: Shell/UI management code.
    - `ui_font.c`: Font rendering and handling.

4. **Installers:**
    - `installer.c`, `installer.h`: Core installer logic.
    - `installer_zip.c`, `installer_psx.c`, `installer_internal.h`: Specific installation modules.

5. **Networking:**
    - `net.c`, `net.h`: Networking logic and utilities.

6. **Platforms:**
    - `platforms.c`, `platforms.h`: Code handling platform-specific functionality.

7. **Additional Resources:**
    - `romm_client.c`, `romm_client.h`: Client communication logic.
    - `config.c`, `config.h`: Configuration management.
    - `font_atlas.h`: Definitions for handling font atlases.

---

### `scripts` Directory
This directory contains automation and deployment scripts.

#### Key Scripts:
- `build.sh`: Shell script for building the project.
- `deploy.ps1`: PowerShell script for deploying the built application.

---

## Guidance for Agents

1. **Source Code Integration:**
   - Focus on the `src` directory for any enhancements, bug fixes, or new features.
   - Follow modular patterns as evident in files like `platforms.c` and `ui.c`.

2. **Resource Management:**
   - Manage assets under `assets/`.
   - Ensure icons and fonts are optimized for their respective platforms.

3. **Build Process:**
   - Use `CMakeLists.txt` for configuring builds via CMake.
   - Alternatively, leverage `scripts/build.sh` for quick builds.

4. **Deployment:**
   - Utilize `deploy.ps1` for deployment automation.
