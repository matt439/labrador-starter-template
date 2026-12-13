#pragma once

#include "engine/math/vector2f.h"

#include <span>

// This game's rules: where the greeting is, how it moves, and what the
// pads said together. HelloState reads the devices and draws the result;
// everything between the two is here.
//
// MyGameRules links LabradorMath, so MyGameTests can run these rules with no
// window, graphics device or input device. game/CMakeLists.txt builds both,
// and game/tests/motion_tests.cpp checks the results. The rules take what the
// devices said as plain values rather than reading a Keyboard or Gamepads.
// Keep new rules independent of those devices too, so you can test them
// with plain inputs and expected results. Add this game's own rules here:
// a score, a timer, or what a collision means.

// The two numbers the greeting's placement is worked out from: the point it
// circles, which the stick and the keys move, and how far round the circle it
// is, in radians.
struct Motion
{
	labrador::Vector2F centre = { 0.0f, 0.0f };
	float spin = 0.0f;
};

// Pixels a second at full deflection, radians a second, and how far out the
// greeting circles. Change these values to tune the movement and orbit.
// The tests in game/tests/motion_tests.cpp check the same rules.
inline constexpr float move_speed = 400.0f;
inline constexpr float spin_speed = 1.2f;
inline constexpr float orbit_radius = 24.0f;

// The direction a step moves in: the stick and the keys summed rather than
// chosen between, so a desk with both can use both, and clamped to one unit.
// The clamp is what makes the sum safe, and it matters alone too: the keys give
// a whole unit per axis, so up-and-left is 1.41 units long and would otherwise
// outrun any push of the stick by half.
//
// Both are in the engine's convention, +y down, with the stick's deadzone
// already applied.
labrador::Vector2F combined_direction(const labrador::Vector2F& stick,
	const labrador::Vector2F& keys);

// One step of dt seconds: the centre moved along combined_direction at
// move_speed, and the spin advanced.
Motion step_motion(const Motion& motion, const labrador::Vector2F& stick,
	const labrador::Vector2F& keys, float dt);

// Where the greeting is drawn: orbit_radius above the centre, turned about it
// by the spin.
labrador::Vector2F greeting_position(const Motion& motion);

// What one pad slot said this tick, as HelloState reads it: the left stick
// with the deadzone already applied, and whether B went down. An empty slot
// reads as a stick at rest with nothing pressed, so it needs no flag here.
struct PadReading
{
	labrador::Vector2F stick = { 0.0f, 0.0f };
	bool quit_pressed = false;
};

// Every slot's reading taken together.
struct PadsInput
{
	labrador::Vector2F stick = { 0.0f, 0.0f };
	bool quit_requested = false;
};

// A one-player game's pad policy: every slot counts, because the system need
// not put the only pad in slot 0 - after another pad is unplugged it can sit
// in slot 1 or 3 with slot 0 empty. The sticks are summed, so several pads
// share the greeting and opposite pushes cancel, and B on any slot asks to
// quit. The sum is not clamped here; combined_direction clamps it with the
// keys.
PadsInput combine_pads(std::span<const PadReading> slots);
