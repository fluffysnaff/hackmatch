#pragma once

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace hackmatch::game_offsets
{
// Redmatch 2 Steam build used to generate the current metadata reference. Update this value together
// with every RVA and raw layout offset below.
inline constexpr std::string_view supported_build = "27617449";

namespace methods
{
inline constexpr std::uintptr_t fire_primary_shot = 0x11F6470;
inline constexpr std::uintptr_t physics_raycast = 0x10CFF00;
inline constexpr std::uintptr_t physics_raycast_all = 0x10CEC40;
} // namespace methods

namespace fields
{
inline constexpr std::ptrdiff_t identity_player_data = 0x20;
inline constexpr std::ptrdiff_t player_data_name = 0x20;
inline constexpr std::ptrdiff_t player_shield_state = 0x100;
inline constexpr std::ptrdiff_t player_stats = 0x108;
inline constexpr std::ptrdiff_t player_movement = 0x114;
inline constexpr std::ptrdiff_t player_sprinting = 0x15C;
inline constexpr std::ptrdiff_t player_measured_speed = 0x270;
} // namespace fields
} // namespace hackmatch::game_offsets
