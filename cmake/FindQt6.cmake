# Custom FindQt6.cmake for Anaconda Qt5/Qt6 installation
# This module helps CMake find Qt when installed via Anaconda

# Set Qt prefix from CMAKE_PREFIX_PATH
if(CMAKE_PREFIX_PATH)
    get_filename_component(QT_PREFIX "${CMAKE_PREFIX_PATH}" ABSOLUTE)
else()
    set(QT_PREFIX "D:/anaconda/Library" CACHE PATH "Qt root directory")
endif()

message(STATUS "Looking for Qt in: ${QT_PREFIX}")

# Check if Qt headers exist
set(QT_INCLUDE_DIR "${QT_PREFIX}/include/qt")
if(NOT EXISTS "${QT_INCLUDE_DIR}/QtCore")
    message(FATAL_ERROR "Qt headers not found in ${QT_INCLUDE_DIR}/QtCore")
endif()

# Find Qt libraries - try both lib and bin directories
set(QT_LIBRARY_DIR "${QT_PREFIX}/lib")
set(QT_BINARY_DIR "${QT_PREFIX}/bin")

message(STATUS "Searching for Qt libraries in:")
message(STATUS "  Library dir: ${QT_LIBRARY_DIR}")
message(STATUS "  Binary dir: ${QT_BINARY_DIR}")

# Find Core library - Anaconda uses Qt5*_conda naming
find_library(Qt6Core_LIBRARY
    NAMES 
        Qt5Core_conda Qt5Core Qt6Core
        QtCore_conda QtCore
        Qt6Core6 Qt6Core5
    PATHS "${QT_LIBRARY_DIR}" "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

# Find other components with Anaconda naming
find_library(Qt6Gui_LIBRARY
    NAMES 
        Qt5Gui_conda Qt5Gui Qt6Gui
        QtGui_conda QtGui
        Qt6Gui6 Qt6Gui5
    PATHS "${QT_LIBRARY_DIR}" "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

find_library(Qt6Widgets_LIBRARY
    NAMES 
        Qt5Widgets_conda Qt5Widgets Qt6Widgets
        QtWidgets_conda QtWidgets
        Qt6Widgets6 Qt6Widgets5
    PATHS "${QT_LIBRARY_DIR}" "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

find_library(Qt6Network_LIBRARY
    NAMES 
        Qt5Network_conda Qt5Network Qt6Network
        QtNetwork_conda QtNetwork
        Qt6Network6 Qt6Network5
    PATHS "${QT_LIBRARY_DIR}" "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

# Find corresponding DLL files for Windows
find_file(Qt6Core_DLL
    NAMES Qt5Core_conda.dll Qt5Core.dll Qt6Core.dll QtCore.dll
    PATHS "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

find_file(Qt6Gui_DLL
    NAMES Qt5Gui_conda.dll Qt5Gui.dll Qt6Gui.dll QtGui.dll
    PATHS "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

find_file(Qt6Widgets_DLL
    NAMES Qt5Widgets_conda.dll Qt5Widgets.dll Qt6Widgets.dll QtWidgets.dll
    PATHS "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

find_file(Qt6Network_DLL
    NAMES Qt5Network_conda.dll Qt5Network.dll Qt6Network.dll QtNetwork.dll
    PATHS "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

# Debug output
message(STATUS "Qt6Core_LIBRARY: ${Qt6Core_LIBRARY}")
message(STATUS "Qt6Core_DLL: ${Qt6Core_DLL}")
message(STATUS "Qt6Gui_LIBRARY: ${Qt6Gui_LIBRARY}")
message(STATUS "Qt6Gui_DLL: ${Qt6Gui_DLL}")
message(STATUS "Qt6Widgets_LIBRARY: ${Qt6Widgets_LIBRARY}")
message(STATUS "Qt6Widgets_DLL: ${Qt6Widgets_DLL}")
message(STATUS "Qt6Network_LIBRARY: ${Qt6Network_LIBRARY}")
message(STATUS "Qt6Network_DLL: ${Qt6Network_DLL}")

# Find moc executable for AUTOMOC
find_program(QT_MOC_EXECUTABLE
    NAMES moc-qt5 moc5 moc
    PATHS "${QT_BINARY_DIR}"
    NO_DEFAULT_PATH
)

if(QT_MOC_EXECUTABLE)
    set(Qt6_MOC_EXECUTABLE "${QT_MOC_EXECUTABLE}" CACHE FILEPATH "Qt6 moc executable" FORCE)
    message(STATUS "Found Qt MOC: ${QT_MOC_EXECUTABLE}")
endif()

# Create imported targets
if(Qt6Core_LIBRARY AND Qt6Gui_LIBRARY AND Qt6Widgets_LIBRARY)
    set(QT6_FOUND TRUE)
    
    # Qt6::Core
    if(NOT TARGET Qt6::Core)
        add_library(Qt6::Core SHARED IMPORTED)
        if(WIN32 AND Qt6Core_DLL)
            # Windows: set both DLL and LIB
            set_target_properties(Qt6::Core PROPERTIES
                IMPORTED_LOCATION "${Qt6Core_DLL}"
                IMPORTED_IMPLIB "${Qt6Core_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtCore;${QT_INCLUDE_DIR}"
            )
        else()
            # Other platforms or if DLL not found
            set_target_properties(Qt6::Core PROPERTIES
                IMPORTED_LOCATION "${Qt6Core_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtCore;${QT_INCLUDE_DIR}"
            )
        endif()
    endif()
    
    # Qt6::Gui
    if(NOT TARGET Qt6::Gui)
        add_library(Qt6::Gui SHARED IMPORTED)
        if(WIN32 AND Qt6Gui_DLL)
            set_target_properties(Qt6::Gui PROPERTIES
                IMPORTED_LOCATION "${Qt6Gui_DLL}"
                IMPORTED_IMPLIB "${Qt6Gui_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtGui;${QT_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "Qt6::Core"
            )
        else()
            set_target_properties(Qt6::Gui PROPERTIES
                IMPORTED_LOCATION "${Qt6Gui_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtGui;${QT_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "Qt6::Core"
            )
        endif()
    endif()
    
    # Qt6::Widgets
    if(NOT TARGET Qt6::Widgets)
        add_library(Qt6::Widgets SHARED IMPORTED)
        if(WIN32 AND Qt6Widgets_DLL)
            set_target_properties(Qt6::Widgets PROPERTIES
                IMPORTED_LOCATION "${Qt6Widgets_DLL}"
                IMPORTED_IMPLIB "${Qt6Widgets_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtWidgets;${QT_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "Qt6::Core;Qt6::Gui"
            )
        else()
            set_target_properties(Qt6::Widgets PROPERTIES
                IMPORTED_LOCATION "${Qt6Widgets_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtWidgets;${QT_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "Qt6::Core;Qt6::Gui"
            )
        endif()
    endif()
    
    # Qt6::Network
    if(Qt6Network_LIBRARY AND NOT TARGET Qt6::Network)
        add_library(Qt6::Network SHARED IMPORTED)
        if(WIN32 AND Qt6Network_DLL)
            set_target_properties(Qt6::Network PROPERTIES
                IMPORTED_LOCATION "${Qt6Network_DLL}"
                IMPORTED_IMPLIB "${Qt6Network_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtNetwork;${QT_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "Qt6::Core"
            )
        else()
            set_target_properties(Qt6::Network PROPERTIES
                IMPORTED_LOCATION "${Qt6Network_LIBRARY}"
                INTERFACE_INCLUDE_DIRECTORIES "${QT_INCLUDE_DIR}/QtNetwork;${QT_INCLUDE_DIR}"
                INTERFACE_LINK_LIBRARIES "Qt6::Core"
            )
        endif()
    endif()
    
    # Set Qt version
    if(EXISTS "${QT_INCLUDE_DIR}/QtCore/qglobal.h")
        file(READ "${QT_INCLUDE_DIR}/QtCore/qglobal.h" QGLOBAL_H)
        string(REGEX MATCH "QT_VERSION_STR \"([0-9]+\\.[0-9]+\\.[0-9]+)\"" _ ${QGLOBAL_H})
        if(CMAKE_MATCH_1)
            set(Qt6_VERSION "${CMAKE_MATCH_1}")
        else()
            set(Qt6_VERSION "5.0.0")  # Default to Qt5 if can't detect
        endif()
    else()
        set(Qt6_VERSION "5.0.0")
    endif()
    
    message(STATUS "Found Qt version ${Qt6_VERSION}")
    message(STATUS "  Include dir: ${QT_INCLUDE_DIR}")
    message(STATUS "  Library dir: ${QT_LIBRARY_DIR}")
    message(STATUS "  Binary dir: ${QT_BINARY_DIR}")
else()
    message(FATAL_ERROR "Qt libraries not found. Please check your Qt installation.")
    message(FATAL_ERROR "Qt6Core: ${Qt6Core_LIBRARY}")
    message(FATAL_ERROR "Qt6Gui: ${Qt6Gui_LIBRARY}")
    message(FATAL_ERROR "Qt6Widgets: ${Qt6Widgets_LIBRARY}")
endif()

# Mark components as found
set(Qt6Core_FOUND TRUE)
set(Qt6Gui_FOUND TRUE)
set(Qt6Widgets_FOUND TRUE)
if(Qt6Network_LIBRARY)
    set(Qt6Network_FOUND TRUE)
endif()
