#pragma once

#include <algorithm>
#include <cmath>
#include <numbers>

namespace hackmatch::feature_limits
{
constexpr float aim_fov(float value)
{
    return std::clamp(value, 1.0f, 180.0f);
}

constexpr float camera_fov(float value)
{
    return std::clamp(value, 40.0f, 140.0f);
}

// Aim FOV is specified as a screen-space radius at this reference camera FOV.
constexpr float aim_reference_camera_fov = 90.0f;
constexpr double half_fov_to_radians = std::numbers::pi / 360.0;

// Measured camera FOVs are valid anywhere in (0, 180); slider limits do not apply to readings.
inline bool valid_camera_reading(float value)
{
    return std::isfinite(value) && value > 0.0f && value < 180.0f;
}

// Converts the screen-space aim FOV into the world-space cone for the current camera FOV,
// so ADS zoom and custom camera FOV keep the same on-screen aim area. The configured 1..180
// clamp applies to the setting, not again to the converted angle.
inline double effective_aim_fov(float aim_degrees, float camera_degrees)
{
    const float base = aim_fov(aim_degrees);
    if (base == 180.0f || !valid_camera_reading(camera_degrees))
    {
        return base;
    }
    // Keep the cone in double precision so a bounded setting cannot round up to the 180-degree sentinel.
    const double ratio =
        std::tan(base * half_fov_to_radians) / std::tan(aim_reference_camera_fov * half_fov_to_radians);
    return std::atan(ratio * std::tan(camera_degrees * half_fov_to_radians)) / half_fov_to_radians;
}

inline float aim_min_dot(double cone_degrees)
{
    return cone_degrees >= 180.0 ? -1.0f : static_cast<float>(std::cos(cone_degrees * half_fov_to_radians));
}

constexpr float gravity(float value)
{
    return std::clamp(value, -50.0f, 50.0f);
}

constexpr float speed(float value)
{
    return std::clamp(value, 5.0f, 80.0f);
}

inline bool scale_horizontal_movement(float& x, float& z, float target_speed)
{
    const float magnitude_sq = x * x + z * z;
    if (magnitude_sq <= 0.0001f)
    {
        return false;
    }
    const float scale = speed(target_speed) / std::sqrt(magnitude_sq);
    x *= scale;
    z *= scale;
    return true;
}

// Radius for an already converted world-space cone; no setting clamp is reapplied.
inline float aim_fov_radius_from_cone(float viewport_height, double cone_degrees, float camera_degrees)
{
    if (!std::isfinite(viewport_height) || !std::isfinite(cone_degrees) || !valid_camera_reading(camera_degrees) ||
        viewport_height <= 0.0f || cone_degrees <= 0.0 || cone_degrees >= 180.0)
    {
        return 0.0f;
    }
    return static_cast<float>(viewport_height * 0.5 * std::tan(cone_degrees * half_fov_to_radians) /
                              std::tan(camera_degrees * half_fov_to_radians));
}

inline void scale_screen_point(float& x, float& y, int source_width, int source_height, float target_width,
                               float target_height)
{
    if (source_width <= 0 || source_height <= 0 || target_width <= 0.0f || target_height <= 0.0f)
    {
        return;
    }
    x *= target_width / static_cast<float>(source_width);
    y *= target_height / static_cast<float>(source_height);
}

inline float aim_fov_radius(float viewport_height, float aim_degrees, float camera_degrees)
{
    return aim_fov_radius_from_cone(viewport_height, aim_fov(aim_degrees), camera_degrees);
}

constexpr float reload_time(float value)
{
    return std::clamp(value, 0.0f, 2.0f);
}

constexpr float unit(float value)
{
    return std::clamp(value, 0.0f, 1.0f);
}

constexpr float esp_thickness(float value)
{
    return std::clamp(value, 0.5f, 4.0f);
}

constexpr float esp_text_scale(float value)
{
    return std::clamp(value, 0.75f, 1.75f);
}

constexpr float esp_distance(float value)
{
    return std::clamp(value, 0.0f, 5000.0f);
}
} // namespace hackmatch::feature_limits
