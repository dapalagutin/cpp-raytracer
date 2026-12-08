#include <raytracing/tracer/tests/test_asan.cpp>

TEST_CASE("Classic box") {
    CameraOptions camera_opts{.screen_width = 500,
                              .screen_height = 500,
                              .look_from = {-.5, 1.5, .98},
                              .look_to = {0., 1., 0.}};
    CheckImage("classic_box/CornellBox.obj", "classic_box/first.png", camera_opts, {4});
    camera_opts.look_from = {-.9, 1.9, -1};
    camera_opts.look_to = {0., 0., 0.};
    CheckImage("classic_box/CornellBox.obj", "classic_box/second.png", camera_opts, {4});
}

TEST_CASE("Mirrors") {
    CameraOptions camera_opts{.screen_width = 800,
                              .screen_height = 600,
                              .look_from = {2., 1.5, -.1},
                              .look_to = {1., 1.2, -2.8}};
    CheckImage("mirrors/scene.obj", "mirrors/result.png", camera_opts, {9});
}

TEST_CASE("Distorted box") {
    CameraOptions camera_opts{.screen_width = 500,
                              .screen_height = 500,
                              .look_from = {-0.5, 1.5, 1.98},
                              .look_to = {0., 1., 0.}};
    CheckImage("distorted_box/CornellBox.obj", "distorted_box/result.png", camera_opts, {4});
}

TEST_CASE("Deer") {
    CameraOptions camera_opts{.screen_width = 500,
                              .screen_height = 500,
                              .look_from = {100., 200., 150.},
                              .look_to = {0., 100., 0.}};
    CheckImage("deer/CERF_Free.obj", "deer/result.png", camera_opts, {1});
}

TEST_CASE("Crystal gallery") {
    CameraOptions camera_opts{
        .screen_width = 960,
        .screen_height = 720,
        .fov = std::numbers::pi / 3,
        .look_from = {0.0, 2.20, 4.00},
        .look_to = {0.0, 0.95, -3.45},
    };

    CheckImage("crystal_gallery/crystal_gallery.obj", "mirrors/result.png", camera_opts, {9},
               "raytracing/tracer/my_crystal_gallery.png");
}

// Paste this whole TEST_CASE at the end of raytracing/tracer/tests/test_release.cpp.
// That file already includes test_asan.cpp, which provides Render and Catch2.
// Paste this whole TEST_CASE at the end of raytracing/tracer/tests/test_release.cpp.
// That file already includes test_asan.cpp, which provides Render and Catch2.
TEST_CASE("Album cover") {
    static const auto scenes_dir = GetRelativeDir(__FILE__, "data");
    CameraOptions camera_opts{
        .screen_width = 600,
        .screen_height = 600,
        .fov = std::numbers::pi / 3,
        .look_from = {0.0, 3.20, 6.00},
        .look_to = {0.0, -1.80, -12.00},
    };
    auto image = Render(scenes_dir / "album_cover/album_cover.obj", camera_opts, {7});
    image.Write("raytracing/tracer/my_album_cover.png");
}
// Paste this whole TEST_CASE at the end of raytracing/tracer/tests/test_release.cpp.
// That file already includes test_asan.cpp, which provides Render and Catch2.
TEST_CASE("Album cover") {
    static const auto scenes_dir = GetRelativeDir(__FILE__, "data");
    CameraOptions camera_opts{
        .screen_width = 600,
        .screen_height = 600,
        .fov = std::numbers::pi / 3,
        .look_from = {0.0, 3.20, 6.00},
        .look_to = {0.0, -1.80, -12.00},
    };
    auto image = Render(scenes_dir / "album_cover/album_cover.obj", camera_opts, {7});
    image.Write("raytracing/tracer/my_album_cover.png");
}
// Paste this whole TEST_CASE at the end of raytracing/tracer/tests/test_release.cpp.
// That file already includes test_asan.cpp, which provides Render and Catch2.
TEST_CASE("Album cover") {
    static const auto scenes_dir = GetRelativeDir(__FILE__, "data");
    CameraOptions camera_opts{
        .screen_width = 600,
        .screen_height = 600,
        .fov = std::numbers::pi / 3,
        .look_from = {0.0, 3.20, 6.00},
        .look_to = {0.0, -1.80, -12.00},
    };
    auto image = Render(scenes_dir / "album_cover/album_cover.obj", camera_opts, {7});
    image.Write("raytracing/tracer/my_album_cover.png");
}
