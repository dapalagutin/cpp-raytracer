file(GLOB SCENE_READER_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_library(raytracer_scene_reader ${SCENE_READER_SOURCES})
target_include_directories(raytracer_scene_reader PUBLIC ${PROJECT_SOURCE_DIR})
target_link_libraries(raytracer_scene_reader PUBLIC raytracer_geometry)

add_catch(test_raytracer_reader tests/test.cpp)
target_link_libraries(test_raytracer_reader PRIVATE raytracer_scene_reader)
