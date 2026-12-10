cmake_minimum_required(VERSION 3.16)
project(AERIPRISM LANGUAGES CXX)

find_package(Open3D REQUIRED)

add_library(aeriprism src/SurfaceModel.cpp src/PlyMeshReader.cpp)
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
endif()
