cmake_minimum_required(VERSION 3.16)
project(AERIPRISM LANGUAGES CXX)

find_package(Open3D REQUIRED)

add_library(aeriprism
    src/SurfaceModel.cpp
    src/PlyMeshReader.cpp
    src/SurfaceVisualization.cpp
)
target_link_libraries(aeriprism PRIVATE Open3D::Open3D)
target_include_directories(aeriprism PUBLIC include)
target_compile_features(aeriprism PUBLIC cxx_std_17)
set_target_properties(aeriprism PROPERTIES CXX_EXTENSIONS OFF)

add_executable(aeriprism_main src/main.cpp)
target_link_libraries(aeriprism_main PRIVATE aeriprism)
set_target_properties(aeriprism_main PROPERTIES
    CXX_EXTENSIONS OFF
    RUNTIME_OUTPUT_DIRECTORY "$<1:${CMAKE_BINARY_DIR}>"
)

include(CTest)
if(BUILD_TESTING)
    find_package(GTest REQUIRED)
    add_executable(surface_model_tests tests/unit/SurfaceModelTest.cpp)
    set_target_properties(surface_model_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/unit"
    )
    target_link_libraries(surface_model_tests PRIVATE aeriprism GTest::gtest_main)
    include(GoogleTest)
    gtest_discover_tests(surface_model_tests)

    add_executable(surface_visualization_tests tests/unit/SurfaceVisualizationTest.cpp)
    target_link_libraries(surface_visualization_tests PRIVATE aeriprism Open3D::Open3D GTest::gtest_main)
    set_target_properties(surface_visualization_tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/unit"
    )
    gtest_discover_tests(surface_visualization_tests)

    option(AERIPRISM_ENABLE_GRAPHICS_TESTS "Enable integration tests requiring a graphical session" OFF)
    if(AERIPRISM_ENABLE_GRAPHICS_TESTS)
        add_executable(surface_visualization_integration_tests tests/integration/SurfaceVisualizationTest.cpp)
        target_link_libraries(surface_visualization_integration_tests PRIVATE
            aeriprism Open3D::Open3D GTest::gtest_main)
        set_target_properties(surface_visualization_integration_tests PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/integration"
        )
        gtest_discover_tests(surface_visualization_integration_tests PROPERTIES LABELS graphics)
    endif()
endif()
