file(GLOB GEOMETRY_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_library(raytracer_geometry ${GEOMETRY_SOURCES})
target_include_directories(raytracer_geometry PUBLIC ${PROJECT_SOURCE_DIR})

add_catch(test_raytracer_geom tests/test.cpp)
target_link_libraries(test_raytracer_geom PRIVATE raytracer_geometry)
