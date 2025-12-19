cmake_minimum_required(VERSION 3.20)

project(MedVizToolkit LANGUAGES CXX)

# =========================================================
# 1. 基础配置
# =========================================================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    add_compile_options("/utf-8")
    add_compile_options("/W3")
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# =========================================================
# 2. 依赖库配置 (一次性查找所有组件)
# =========================================================

# 尝试查找 Qt6 (包含 Network)
# 【重点】：这里加了 Network，子模块就不用再找了
find_package(Qt6 QUIET COMPONENTS Core Gui Widgets Network)

if(Qt6_FOUND)
    message(STATUS "Qt6 Found. Version: ${Qt6_VERSION}")
else()
    # 如果找不到，尝试 Qt5
    find_package(Qt5 QUIET COMPONENTS Core Gui Widgets Network)
    if(Qt5_FOUND)
         # 创建 Qt6 到 Qt5 的别名兼容
         message(STATUS "Qt5 Found. Creating Qt6 aliases...")
         if(NOT TARGET Qt6::Core)
             add_library(Qt6::Core ALIAS Qt5::Core)
             add_library(Qt6::Gui ALIAS Qt5::Gui)
             add_library(Qt6::Widgets ALIAS Qt5::Widgets)
             add_library(Qt6::Network ALIAS Qt5::Network)
         endif()
    else()
         message(FATAL_ERROR "Could not find Qt6 or Qt5")
    endif()
endif()

# =========================================================
# 3. 功能模块开关
# =========================================================
option(ENABLE_DCMTK "Enable DCMTK" ON)
option(ENABLE_CPR "Enable cpr" OFF)

if(ENABLE_DCMTK)
    find_package(DCMTK REQUIRED)
    # 修复库路径链接
    if(DCMTK_LIBRARY_DIRS)
        link_directories(${DCMTK_LIBRARY_DIRS})
    else()
        get_filename_component(DCMTK_ROOT_DIR "${DCMTK_INCLUDE_DIRS}" DIRECTORY)
        link_directories("${DCMTK_ROOT_DIR}/lib")
    endif()
    add_compile_definitions(MEDVIZ_HAS_DCMTK)
endif()

if(ENABLE_CPR)
    find_package(cpr QUIET)
    if(cpr_FOUND)
        add_compile_definitions(MEDVIZ_HAS_CPR)
    endif()
endif()

# =========================================================
# 4. 添加子模块
# =========================================================
add_subdirectory(core)
add_subdirectory(io)
add_subdirectory(net) # 这里的 net 模块会直接使用上面找到的 Qt6::Network
add_subdirectory(ai)
add_subdirectory(app)