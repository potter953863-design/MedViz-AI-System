# app/CMakeLists.txt

# 自动处理 Qt 的 MOC/UIC/RCC
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# 寻找 Qt 模块 (兼容 Qt5/Qt6)
if(NOT QT_VERSION_MAJOR)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
endif()

# ==========================================
# 定义可执行文件 (整个文件只能有一个 add_executable!)
# ==========================================
add_executable(medviz
    main.cpp
    MainWindow.cpp
    MainWindow.h
    LoginDialog.cpp  # 新增的登录窗口源文件
    LoginDialog.h    # 新增的登录窗口头文件
)

# ==========================================
# 链接依赖库
# ==========================================
target_link_libraries(medviz PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    core
    io
    ai
    net
)

# 设置包含路径 (如果需要)
target_include_directories(medviz PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})