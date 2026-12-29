#include "feature_limits.h"

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>
#include <cmath>
#include <limits>

int main()
{
    using namespace hackmatch::feature_limits;

    assert(aim_fov(-10.0f) == 1.0f);
    assert(aim_fov(25.0f) == 25.0f);
    assert(aim_fov(300.0f) == 180.0f);
    assert(camera_fov(20.0f) == 40.0f);
    assert(camera_fov(90.0f) == 90.0f);
    assert(camera_fov(200.0f) == 140.0f);
    assert(gravity(-100.0f) == -50.0f);
    assert(gravity(75.0f) == 50.0f);
    assert(speed(1.0f) == 5.0f);
    assert(speed(120.0f) == 80.0f);
    float movement_x = 3.0f;
    float movement_z = 4.0f;
    assert(scale_horizontal_movement(movement_x, movement_z, 20.0f));
    assert(std::abs(movement_x - 12.0f) < 0.001f);
    assert(std::abs(movement_z - 16.0f) < 0.001f);
    movement_x = 0.0f;
    movement_z = 0.0f;
    assert(!scale_horizontal_movement(movement_x, movement_z, 20.0f));
    const float normal_radius = aim_fov_radius(1080.0f, 25.0f, 90.0f);
    assert(normal_radius > 0.0f);
    assert(aim_fov_radius(1080.0f, 25.0f, 60.0f) > normal_radius);
    assert(aim_fov_radius(1080.0f, 25.0f, 120.0f) < normal_radius);
    assert(aim_fov_radius(0.0f, 25.0f, 90.0f) == 0.0f);
    float sx = 480.0f;
    float sy = 270.0f;
    scale_screen_point(sx, sy, 960, 540, 1920.0f, 1080.0f);
    assert(sx == 960.0f && sy == 540.0f);
    scale_screen_point(sx, sy, 0, 540, 1920.0f, 1080.0f);
    assert(sx == 960.0f && sy == 540.0f);
    assert(std::abs(effective_aim_fov(25.0f, 90.0f) - 25.0f) < 0.001f);
    assert(effective_aim_fov(25.0f, 40.0f) < 25.0f);
    assert(effective_aim_fov(25.0f, 120.0f) > 25.0f);
    // Measured camera readings below the custom-FOV slider floor stay valid.
    assert(valid_camera_reading(20.0f));
    assert(valid_camera_reading(120.0f));
    assert(!valid_camera_reading(0.0f));
    assert(!valid_camera_reading(180.0f));
    assert(!valid_camera_reading(std::numeric_limits<float>::quiet_NaN()));
    // The drawn circle and the effective aim cone agree for any rendered camera FOV,
    // including the custom-FOV update order (restored reading vs rendered value).
    const float baseline_radius = aim_fov_radius(1080.0f, 25.0f, aim_reference_camera_fov);
    const float circle_radius = aim_fov_radius_from_cone(1080.0f, effective_aim_fov(25.0f, 120.0f), 120.0f);
    assert(std::abs(circle_radius - baseline_radius) < 0.01f);
    assert(std::abs(aim_fov_radius_from_cone(1080.0f, effective_aim_fov(25.0f, 20.0f), 20.0f) - baseline_radius) < 0.01f);
    const float cone = effective_aim_fov(25.0f, 120.0f);
    constexpr float pi = 3.14159265358979323846f;
    const float radius_tangent = (circle_radius / 540.0f) * std::tan(120.0f * 0.5f * pi / 180.0f);
    assert(std::abs(std::cos(cone * 0.5f * pi / 180.0f) -
                    1.0f / std::sqrt(1.0f + radius_tangent * radius_tangent)) < 0.001f);
    // Boundary: configured 1 degree must not be re-applied after conversion.
    const float narrow_baseline = aim_fov_radius(1080.0f, 1.0f, aim_reference_camera_fov);
    assert(std::abs(aim_fov_radius_from_cone(1080.0f, effective_aim_fov(1.0f, 40.0f), 40.0f) - narrow_baseline) < 0.01f);
    // Boundary: high configured FOV must keep an angular limit after conversion.
    const float wide_cone = effective_aim_fov(178.0f, 140.0f);
    assert(wide_cone < 179.5f);
    assert(std::cos(wide_cone * 0.5f * pi / 180.0f) > -1.0f);
    assert(effective_aim_fov(180.0f, 40.0f) >= 179.0f);
    assert(effective_aim_fov(25.0f, 0.0f) == 25.0f);
    assert(reload_time(-1.0f) == 0.0f);
    assert(reload_time(3.0f) == 2.0f);
    assert(unit(-1.0f) == 0.0f);
    assert(unit(2.0f) == 1.0f);
    assert(esp_thickness(0.1f) == 0.5f);
    assert(esp_thickness(8.0f) == 4.0f);
    assert(esp_text_scale(0.1f) == 0.75f);
    assert(esp_text_scale(3.0f) == 1.75f);
    assert(esp_distance(-10.0f) == 0.0f);
    assert(esp_distance(6000.0f) == 5000.0f);
}
