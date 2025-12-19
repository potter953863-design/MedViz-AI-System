add_library(io
    FileService.cpp
    FileService.h
    DicomPlayer.cpp
    DicomPlayer.h
    DicomReader.cpp
    DicomReader.h
)

# Enable MOC for Q_OBJECT classes
set_target_properties(io PROPERTIES AUTOMOC ON)

target_include_directories(io PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(io
    PUBLIC Qt6::Core Qt6::Widgets
)

if(DCMTK_FOUND)
    target_link_libraries(io PUBLIC ${DCMTK_LIBRARIES})
    target_include_directories(io PUBLIC ${DCMTK_INCLUDE_DIRS})
    target_compile_definitions(io PUBLIC MEDVIZ_HAS_DCMTK=1)
endif()

if(GDCM_FOUND)
    target_link_libraries(io PUBLIC GDCM::GDCM)
    target_compile_definitions(io PUBLIC MEDVIZ_HAS_GDCM=1)
endif()

