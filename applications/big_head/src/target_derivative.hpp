#pragma once

namespace big_head
{
// Samples must be finite continuous angles (rad), with a positive interval (s).
struct target_derivative
{
    float velocity = 0.0f;     // rad/s
    float acceleration = 0.0f; // rad/s^2

    void reset(float position) noexcept
    {
        last_position_ = position;
        velocity = 0.0f;
        acceleration = 0.0f;
        initialized_ = true;
        velocity_initialized_ = false;
    }

    void update(float position, float dt) noexcept
    {
        if (!initialized_ || !(dt > 0.0f))
        {
            reset(position);
            return;
        }

        const float next_velocity = (position - last_position_) / dt;
        // Two velocity samples are needed before acceleration can be estimated.
        acceleration = velocity_initialized_ ? (next_velocity - velocity) / dt : 0.0f;
        velocity = next_velocity;
        last_position_ = position;
        velocity_initialized_ = true;
    }

private:
    float last_position_ = 0.0f;
    bool initialized_ = false;
    bool velocity_initialized_ = false;
};
} // namespace big_head
