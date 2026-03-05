# jsOFM - Out of Focus Measurement

A Qt/C++ application for measuring and analyzing out-of-focus conditions in images using various focus measurement algorithms and real-time camera processing.

## Features

- Real-time camera image capture and processing
- Multiple focus measurement algorithms
- Interactive oscillogram and chart visualization
- Concurrent processing with Qt threading
- Debug message logging interface

## Author

**Peter Lee**  
Email: peter.tranquil@icloud.com

## Dependencies

This project uses the following open-source libraries:

### Qt Framework
- **Version**: Qt 5.x or Qt 6.x
- **Components**: Core, Gui, Widgets, Multimedia, MultimediaWidgets, Concurrent
- **Website**: https://www.qt.io/
- **License**: LGPL v3 / GPL v2 / GPL v3 / Commercial

### OpenCV
- **Version**: OpenCV 4.x (tested with 4.10.0)
- **Website**: https://opencv.org/
- **License**: Apache 2.0
- **Usage**: Image processing and focus measurement algorithms

## License Layout

- `LICENSE`: License for this project's own source code (Apache License 2.0).
- `LICENSES/LGPL-3.0.txt`: Qt license text (LGPL v3) for dependency compliance.
- `LICENSES/LICENSE-2.0.txt` and `LICENSES/NOTICE.txt`: Third-party license/notice files distributed with this project.

## Building the Project

### Prerequisites

1. **CMake** 3.16 or higher
2. **Qt Framework** (Qt 5 or Qt 6)
   - Required modules: Core, Gui, Widgets, Multimedia, MultimediaWidgets, Concurrent
3. **OpenCV** 4.x library (tested with 4.10.0)
4. **C++17** compatible compiler

### Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Or open the project in Qt Creator and build directly.

## Performance Tuning: Oscillogram Buffer Size (`MAX_POINTS`)

`MAX_POINTS` controls how many samples are stored for the oscillogram and is an important tuning value for memory/performance.

- **Where to change**: `src/jsOscillogram.h` in class `Oscillogram`.
- **Current default**: `const int MAX_POINTS = 256;`
- **Increase value**: longer visible history, but higher memory usage and more redraw work.
- **Decrease value**: lower memory usage and lighter rendering, but shorter history.

If you run on limited-memory systems, start with a smaller value and increase gradually.

## License Compliance and Guidelines

### Qt Framework Compliance

When using Qt under **LGPL v3**, you must:

1. **Provide License Notice**: Include a copy of the LGPL v3 license with your distribution
2. **Dynamic Linking**: Link to Qt dynamically (DLLs/shared libraries), not statically
3. **Source Code Disclosure**:
   - If you modify Qt itself, you must make those modifications available
   - Your application code does NOT need to be open-sourced when using LGPL
4. **Allow Relinking**: Users must be able to relink your application with different versions of Qt
5. **Copyright Notices**: Keep all Qt copyright notices intact

**References**:
- Qt Licensing: https://www.qt.io/licensing/
- LGPL v3: https://www.gnu.org/licenses/lgpl-3.0.html
- Qt Open Source Obligations: https://www.qt.io/licensing/open-source-lgpl-obligations

### OpenCV Compliance

OpenCV is licensed under **Apache License 2.0**, which requires:

1. **License Notice**: Include a copy of the Apache 2.0 license
2. **Copyright Notice**: Retain all copyright notices from OpenCV
3. **Notice of Modifications**: State any significant modifications made to OpenCV code
4. **Disclaimer**: Include the NOTICE file if one exists in the OpenCV distribution
5. **No Trademark Use**: Don't use OpenCV trademarks without permission

**Key Advantages**:
- ✅ Use in commercial products allowed
- ✅ No requirement to open-source your code
- ✅ Can modify and distribute modified versions
- ✅ Patent grant included

**References**:
- Apache 2.0 License: https://www.apache.org/licenses/LICENSE-2.0
- OpenCV License: https://opencv.org/license/

## Guidelines for Contributors and Users

### For Contributors

1. **Code Style**: Follow existing code conventions
2. **Documentation**: Document public APIs and non-trivial algorithms
3. **Testing**: Test changes with different Qt versions (Qt 5 and Qt 6)
4. **Dependencies**: Document any new dependencies and their licenses
5. **Commit Messages**: Write clear, descriptive commit messages

### For Users and Redistributors

1. **Include Licenses**: 
   - Provide copies of LGPL v3 (for Qt)
   - Provide copy of Apache 2.0 (for OpenCV)
   - These can be in a `LICENSES/` folder or `LICENSE.txt` file

2. **Attribution**:
   ```
   This software uses:
   - Qt Framework (https://www.qt.io/) - LGPL v3
   - OpenCV (https://opencv.org/) - Apache 2.0
   ```

3. **Dynamic Linking**:
   - Ensure Qt libraries are dynamically linked (.dll on Windows, .so on Linux, .dylib on macOS)
   - Don't statically link Qt when using LGPL license

4. **Provide Source Code Access** (if distributing):
   - Your modifications to this project (if any)
   - Any modifications to Qt itself (if any)
   - Not required for your proprietary code using LGPL Qt

### Recommended License File Structure

When distributing this software, include:

```
your-distribution/
├── jsOFM.exe (or application binary)
├── README.md
├── LICENSES/
│   ├── LGPL-3.0.txt (for Qt)
│   ├── LICENSE-2.0.txt (for OpenCV)
│   └── NOTICE.txt (attribution information)
└── qt-libs/ (Qt DLLs, dynamically linked)
```

## Redistribution Notices and Requirements

### ⚠️ IMPORTANT: Before Redistributing Binaries

When distributing compiled binaries of jsOFM, you **MUST**:

1. **Include All Required License Files**:
   - ✅ Copy of LGPL v3 license (full text)
   - ✅ Copy of Apache 2.0 license (full text)
   - ✅ Copyright notices for Qt and OpenCV
   - ✅ NOTICE file with attribution information

2. **Bundle Qt Libraries Dynamically**:
   - ✅ Include Qt DLL files (.dll on Windows, .so on Linux, .dylib on macOS)
   - ⛔ DO NOT statically link Qt libraries when using LGPL
   - ✅ Keep Qt libraries in a separate folder or system path
   - ✅ Users must be able to replace Qt libraries with compatible versions

3. **Provide Written Offer for Source Code**:
   - ✅ Include information on how to obtain:
     - This project's source code (if you modified it)
     - Any modifications you made to Qt (if any)
   - ✅ Valid for at least 3 years from distribution
   - Example text:
     ```
     The source code for this application is available at:
     [your-repository-url or contact information]
     
     This offer is valid for three years from the date of distribution.
     ```

4. **Maintain Attribution**:
   - ✅ Keep copyright notices: "© Peter Lee" in About dialog or documentation
   - ✅ Credit Qt Framework and OpenCV
   - ✅ Don't remove or modify existing license headers in source files

5. **Include Disclaimers**:
   - ✅ Add warranty disclaimer
   - ✅ Add liability disclaimer (as required by LGPL and Apache 2.0)

### ⚠️ IMPORTANT: Before Redistributing Source Code

When distributing or sharing source code of jsOFM, you **MUST**:

1. **Preserve All License Information**:
   - ✅ Keep all license headers in source files
   - ✅ Include complete LICENSES/ folder
   - ✅ Keep this README.md with all attribution and license information
   - ✅ Maintain copyright notices (© Peter Lee)

2. **Document Your Modifications**:
   - ✅ Clearly mark any changes you made to the original code
   - ✅ Add your copyright notice for significant contributions:
     ```cpp
     // Original work © Peter Lee
     // Modified by [Your Name], [Year]
     ```
   - ✅ Update README.md Contributors section if adding substantial features

3. **Preserve Build Instructions**:
   - ✅ Keep CMakeLists.txt intact or document any changes
   - ✅ Document any additional dependencies you added
   - ✅ Update build instructions if you changed the build process

4. **License Compatibility**:
   - ✅ Ensure any code you add is compatible with LGPL v3 and Apache 2.0
   - ✅ Document licenses of any new third-party libraries you introduce
   - ⛔ DO NOT add GPL v2-only code (incompatible with Apache 2.0)

5. **Required Files in Distribution**:
   ```
   source-distribution/
   ├── src/                    (all source files with headers)
   ├── CMakeLists.txt
   ├── README.md               (this file, with all info)
   ├── LICENSES/
   │   ├── LGPL-3.0.txt
   │   ├── LICENSE-2.0.txt
   │   └── NOTICE.txt
   └── CHANGELOG.md            (if you made modifications)
   ```

### Quick Checklist for Redistribution

**For Binary Distribution:**
- [ ] LGPL v3 license file included
- [ ] Apache 2.0 license file included
- [ ] NOTICE/attribution file included
- [ ] Qt libraries dynamically linked (DLLs included)
- [ ] Source code availability information provided
- [ ] Copyright notices preserved (in About dialog or docs)
- [ ] Warranty and liability disclaimers included

**For Source Code Distribution:**
- [ ] All original license files included
- [ ] License headers in source files preserved
- [ ] Copyright notices intact
- [ ] Modifications documented
- [ ] README.md included
- [ ] Build instructions current and accurate
- [ ] New dependencies (if any) documented with licenses

### Consequences of Non-Compliance

**Failure to comply with these requirements may result in**:
- Violation of LGPL v3 license terms (legal liability)
- Violation of Apache 2.0 license terms (loss of patent grant and license rights)
- Copyright infringement
- Legal action by license holders

**When in doubt**: Contact Peter Lee (peter.tranquil@kakao.com) or consult with a legal professional before redistributing.

## Project Structure

```
jsOFM/
├── CMakeLists.txt          # CMake build configuration
├── src/                    # Source code
│   ├── main.cpp           # Application entry point
│   ├── jsOFM.cpp/.h       # Main window
│   ├── camCtrl.cpp/.h     # Camera control
│   ├── ofmAlgos.cpp/.h    # Focus measurement algorithms
│   ├── ofmAlgoThreadCtrl.cpp/.h  # Algorithm thread controller
│   ├── ofmChart.cpp/.h    # Chart visualization
│   ├── jsOscillogram.cpp/.h     # Oscillogram widget
│   ├── msgLogger.cpp/.h   # Message logging widget
│   └── ofmAlgoDefs.h      # Algorithm definitions
└── build/                  # Build directory (generated)
```

## Camera Support

The application uses Qt Multimedia for camera access. Supported cameras:
- Any camera supported by Qt Multimedia framework
- Webcams, USB cameras, and integrated cameras
- Platform-specific camera backends

## Contact and Support

**Maintainer**: Peter Lee  
**Email**: peter.tranquil@kakao.com or lowtar88@gmail.com

For issues, questions, or contributions, please contact the maintainer.

## Acknowledgments

- **Qt Project** for the excellent cross-platform framework
- **OpenCV** community for comprehensive computer vision library
- All contributors to this project

---

**Note**: This README provides general guidance on license compliance. For legal advice regarding your specific distribution scenario, consult with a qualified legal professional.

**Last Updated**: January 2026
