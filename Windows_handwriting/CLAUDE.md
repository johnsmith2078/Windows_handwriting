# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a Windows handwriting recognition application built with Qt 6.8.1 that integrates with the Microsoft Tablet PC SDK to provide real-time handwriting-to-text conversion.

## Build Commands

```bash
# Generate Makefile from .pro file
qmake Windows_handwriting.pro

# Build the application
make

# Clean build artifacts
make clean

# Build release version
make release

# Build debug version
make debug
```

The compiled executable will be output to `../bin/` directory.

## Architecture

### Core Components

1. **DlgMain** (DlgMain.h/cpp): Main application window
   - Manages UI interactions
   - Handles text display and character selection buttons (Btn_word1-9)
   - Implements auto-input timer (2 seconds)

2. **handsInput** (hand/handsinput.h/cpp): Windows Ink integration module
   - Interfaces with Microsoft Tablet PC SDK
   - Uses COM interfaces: IInkCollector, IInkDisp, IInkRecognizerContext
   - Configured for single character recognition
   - Handles stroke capture and recognition events

### Key Technical Details

- **Framework**: Qt 6.8.1 with axcontainer module for ActiveX/COM support
- **Compiler**: MinGW 64-bit
- **Dependencies**: Microsoft Tablet PC SDK (headers at C:\MicrosoftTablet\Include)
- **Recognition Mode**: Single character at a time
- **Ink Color**: Blue (RGB 0,0,255)
- **Auto-input Delay**: 2000ms

### Development Notes

- The codebase contains Chinese comments and UI text
- No test framework is currently implemented
- Build artifacts are gitignored in the `build/` directory
- The project uses qmake as the build system