#include "FlightModel.h"
#include <algorithm>
#include <cmath>

namespace Talon
{
namespace
{
constexpr double Rad = 0.017453292519943295;
constexpr double Gravity = 9.81;
// Prototype tuning, not manufacturer data. Effective wing loading includes
// the assumed mass and sea-level density. At max lift, level flight needs ~62 m/s.
constexpr double LiftFactor = 0.0015;
constexpr double PeakCL = 1.7;
constexpr double FullThrust = 11.8; // thrust per unit mass, m/s^2

double Approach(double current, double target, double rate, double dt)
{
    return current + std::clamp(target - current, -rate * dt, rate * dt);
}
}

void Flight::Step(double dt, const Controls& u, double ground)
{
    if (Crashed || dt <= 0) return;
    const double density = std::exp(-std::max(Z, 0.0) / 9000.0);
    const double pressure = LiftFactor * Speed * Speed * density;
    const bool disabled = Damage == Impact::Heavy;
    const double power = u.Engine && !disabled ? std::clamp(u.Throttle, 0.0, 1.0) : 0.0;
    Thrust += (FullThrust * power * std::sqrt(density) - Thrust) * (1 - std::exp(-dt * 2.5));
    const double steer = std::clamp(u.Yaw, -1.0, 1.0);
    const double up = std::clamp(u.AimY, -1.0, 1.0);
    const double right = std::clamp(u.AimX, -1.0, 1.0);
    const double authority = std::clamp(pressure / 10.0, 0.12, 1.0);
    const double targetRoll = Grounded ? 0.0 : right * 68.0 * authority;
    Roll = Approach(Roll, targetRoll, 90 * authority, dt);
    const double bank = Roll * Rad;
    const double gamma = Path * Rad;
    const double bankCos = std::max(std::cos(bank), 0.25);
    const double trim = Gravity * std::cos(gamma) / bankCos;
    // Mouse aim requests a climb angle. Compute the normal acceleration needed
    // to track that target, then limit it by available lift at this airspeed.
    const double demand = trim + Speed * (up * 27.0 - Path) * Rad * 1.25;
    if (Grounded)
    {
        Z = ground;
        Stalled = false;
        Path = 0;
        Pitch = Approach(Pitch, std::max(up, 0.0) * 12 * authority, 18, dt);
        const double steering = disabled ? 0.0 : std::clamp(steer + right, -1.0, 1.0);
        Heading += steering * std::min(Speed * 2.2, 34.0) / (1.0 + Speed*Speed/500.0) * dt;
    }
    else
    {
        const double capacity = pressure * PeakCL;
        if (capacity < trim * 0.98 && up >= 0) Stalled = true;
        if (capacity > trim * 1.12 || up < -0.1) Stalled = false;
    }

    const double maxCL = Stalled ? PeakCL * 0.66 : PeakCL;
    const double cl = Grounded ? 0.15 + Pitch * 0.117
                               : std::clamp(demand / std::max(pressure, 0.01), -0.85, maxCL);
    const double lift = pressure * cl;
    const double drag = pressure * (0.042 + 0.073 * cl * cl + (u.Gear ? 0.048 : 0.0));
    const double friction = Grounded ? 0.23 + 6.7 * std::clamp(u.Brake, 0.0, 1.0)
        + (Damage == Impact::Light ? 0.8 : disabled ? 3.0 : 0.0) : 0;
    Speed = std::max(0.0, Speed + (Thrust - drag - Gravity * std::sin(gamma) - friction) * dt);
    if (Grounded && !disabled && lift > Gravity && Pitch > 2 && up > 0)
    {
        Grounded = false;
    }
    if (!Grounded)
    {
        const double effectiveSpeed = std::max(Speed, 12.0);
        const double pull = std::clamp(lift * bankCos - Gravity * std::cos(gamma), -28.0, 37.0);
        Path = std::clamp(Path + pull / effectiveSpeed / Rad * dt, -78.0, 70.0);
        Heading += (lift * std::sin(bank) / effectiveSpeed / Rad + steer * 6 * authority) * dt;
        Pitch = Approach(Pitch, Path + (cl - 0.15) * 6.0, 32.0, dt);
    }
    Heading = std::remainder(Heading, 360.0);
    const double travel = Speed * std::cos(Path * Rad) * dt;
    X += travel * std::cos(Heading * Rad);
    Y += travel * std::sin(Heading * Rad);
    VerticalSpeed = Speed * std::sin(Path * Rad);
    Z += VerticalSpeed * dt;
    if (!Grounded && Z <= ground && VerticalSpeed <= 0)
    {
        TouchdownVz = VerticalSpeed;
        // Prototype damage bands (m/s), independent of the normal flight response.
        if (!u.Gear || VerticalSpeed < -12.0 || std::abs(Roll) > 16.0)
            Damage = Impact::Critical;
        else if (VerticalSpeed < -6.5)
            Damage = Impact::Heavy;
        else if (VerticalSpeed < -3.5 && Damage == Impact::Normal)
            Damage = Impact::Light;
        Crashed = Damage == Impact::Critical;
        if (Damage == Impact::Heavy) Thrust = 0;
        Grounded = true;
        Stalled = false;
        Z = ground;
        VerticalSpeed = Path = 0.0;
        if (Crashed) Speed = Thrust = 0;
    }
}
}
