cmake_minimum_required(VERSION 3.25)
project(CpuRaytracer LANGUAGES CXX)

find_package(PNG REQUIRED)

add_library(raytracer STATIC
    raytracing/geometry/src/geometry.cpp
    raytracing/geometry/src/intersection.cpp
    raytracing/geometry/src/matrix.cpp
    raytracing/geometry/src/ray.cpp
    raytracing/geometry/src/sphere.cpp
    raytracing/geometry/src/triangle.cpp
    raytracing/geometry/src/vector.cpp
    raytracing/scene-reader/src/material.cpp
    raytracing/scene-reader/src/object.cpp
    raytracing/scene-reader/src/scene.cpp
    raytracing/scene-reader/src/utils.cpp
    raytracing/tracer/src/camera.cpp
    raytracing/tracer/src/render.cpp
)
target_compile_features(raytracer PUBLIC cxx_std_23)
target_include_directories(raytracer PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(raytracer PUBLIC PNG::PNG)

if(PROJECT_IS_TOP_LEVEL)
    include(CTest)
endif()

if(PROJECT_IS_TOP_LEVEL AND BUILD_TESTING)
    find_package(Catch2 3.13 CONFIG QUIET)
    if(NOT TARGET Catch2::Catch2WithMain)
        include(FetchContent)
        FetchContent_Declare(
            Catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.13.0
            GIT_SHALLOW TRUE
        )
        FetchContent_MakeAvailable(Catch2)
    endif()

    function(add_raytracer_test target source)
        add_executable("${target}" "${source}")
        target_link_libraries("${target}" PRIVATE raytracer Catch2::Catch2WithMain)
        add_test(NAME "${target}" COMMAND "${target}")
    endfunction()

    add_raytracer_test(raytracer_geometry_tests raytracing/geometry/tests/test.cpp)
    add_raytracer_test(raytracer_scene_tests raytracing/scene-reader/tests/test.cpp)
    add_raytracer_test(raytracer_image_tests raytracing/tracer/tests/test_asan.cpp)
endif()
