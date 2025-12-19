add_library(ai
    InferenceClient.cpp
    InferenceClient.h
)

# Enable MOC for Q_OBJECT classes
set_target_properties(ai PROPERTIES AUTOMOC ON)

target_include_directories(ai 
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}
    PUBLIC ${CMAKE_SOURCE_DIR}
)

target_link_libraries(ai
    PUBLIC Qt6::Core
    PUBLIC Qt6::Gui
    PUBLIC net
)

