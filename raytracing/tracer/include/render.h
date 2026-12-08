#pragma once

#include <raytracing/tracer/include/options/camera_options.h>
#include <raytracing/tracer/include/options/render_options.h>
#include <utils/image.h>

#include <filesystem>

Image Render(const std::filesystem::path& path, const CameraOptions& camera_options,
             const RenderOptions& render_options);
