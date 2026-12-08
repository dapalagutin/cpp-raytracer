#include <raytracing/tracer/include/camera.h>

Ray Camera::GetRay(int x, int y) const {
    double x1;
    double y1;
    x1 = x + 0.5;
    y1 = y + 0.5;
    x1 /= camera_options_.screen_width;
    y1 /= camera_options_.screen_height;
    double screen_x = 2 * x1 - 1;
    double screen_y = 1 - 2 * y1;
    screen_x *= half_width_;
    screen_y *= half_height_;
    return Ray(camera_options_.look_from, right_ * screen_x + up_ * screen_y - forward_);
}
