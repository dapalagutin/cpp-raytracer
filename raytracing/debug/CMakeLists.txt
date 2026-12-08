file(GLOB RAYTRACER_SOURCES CONFIGURE_DEPENDS ../tracer/src/*.cpp)

function(add_target NAME FILE)
  add_catch(${NAME} ${FILE})
  target_sources(${NAME} PRIVATE ${RAYTRACER_SOURCES})

  target_include_directories(${NAME} PRIVATE ${PROJECT_SOURCE_DIR})

  target_link_libraries(${NAME} PRIVATE raytracer_geometry raytracer_scene_reader ${PNG_LIBRARY} ${JPEG_LIBRARIES})
  target_include_directories(${NAME} SYSTEM PRIVATE ${PNG_INCLUDE_DIRS} ${JPEG_INCLUDE_DIRS})
endfunction()

add_target(test_raytracer_debug_asan tests/test_asan.cpp)
add_target(test_raytracer_debug_release tests/test_release.cpp)
