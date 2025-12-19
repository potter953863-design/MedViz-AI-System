# net/CMakeLists.txt 完整代码

# 1. 查找源文件
file(GLOB_RECURSE SRCS "*.cpp" "*.h")

# 2. 创建库
add_library(net STATIC ${SRCS})

# 3. 开启自动 MOC
set_target_properties(net PROPERTIES AUTOMOC ON)

# 4. 包含路径
target_include_directories(net PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# 5. 链接库
# 【绝对不要在这里写 find_package(Qt6 ...)】
# 直接链接即可，因为根目录已经找过了
target_link_libraries(net
    PUBLIC Qt6::Core
    PUBLIC Qt6::Network
)

if(cpr_FOUND)
    target_link_libraries(net PUBLIC cpr::cpr)
    target_compile_definitions(net PUBLIC MEDVIZ_HAS_CPR=1)
endif()