# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a Windows-specific handwriting recognition application built with Qt 6.8.1 and Microsoft Ink API. The application uses a hybrid architecture combining QML for the modern UI container and traditional Qt Widgets for the handwriting input interface.

## Build Commands

```bash
# Configure the project (from project root)
cmake -B build -G "MinGW Makefiles"

# Build the project
cmake --build build

# The executable will be output to: build/bin/Windows_handwriting.exe
```

## Architecture

The application follows a layered architecture:

1. **QML Container Layer** (`main.qml`): Provides the modern application window with title bar and status bar
2. **Widget Layer** (`DlgMain.ui/cpp/h`): Traditional Qt Dialog embedded within the QML window, containing the actual handwriting interface
3. **Handwriting Core** (`hand/handsinput.cpp/h`): Encapsulates Windows Ink API for handwriting capture and recognition

Key architectural decisions:
- The main window is created in QML, then a Qt Widget dialog is embedded as a child window at main.cpp:19-37
- The handwriting recognition uses Microsoft's Tablet PC API through COM interfaces (`IInkCollector`, `IInkDisp`, `IInkRecognizerContext`)
- The application requires the Microsoft Tablet SDK headers at `C:/MicrosoftTablet/Include` (see CMakeLists.txt:57)

## Development Notes

- **No test framework** is currently set up - consider adding Qt Test if tests are needed
- **Chinese UI**: The interface uses Chinese labels (e.g., "手写识别" for handwriting recognition)
- **COM Initialization**: The handwriting module requires COM to be initialized (see hand/handsinput.cpp)
- **Qt Modules Required**: Core, Gui, Widgets, AxContainer (for COM), Quick, and Qml

## Key Files and Their Purposes

- `main.cpp`: Application entry point, sets up QML engine and embeds the widget dialog
- `DlgMain.cpp/h`: Main dialog implementation with handwriting area and suggestion buttons
- `hand/handsinput.cpp/h`: Windows Ink API wrapper for handwriting recognition
- `main.qml`: QML container window providing the application frame

## Common Tasks

When modifying the handwriting recognition logic, focus on:
- `hand/handsinput.cpp` for Windows Ink API integration
- `DlgMain.cpp` for UI behavior and recognition result handling

When working with the UI:
- Edit `DlgMain.ui` using Qt Designer for layout changes
- Modify `main.qml` for window-level features (title bar, status bar)