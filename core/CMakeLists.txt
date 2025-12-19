add_library(core
    CoreController.cpp
    CoreController.h
    UserManager.cpp
    UserManager.h
)

# Enable MOC for Q_OBJECT classes
set_target_properties(core PROPERTIES AUTOMOC ON)

target_include_directories(core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(core
    PUBLIC Qt6::Core
    PUBLIC io
    PUBLIC net
    PUBLIC ai
)

