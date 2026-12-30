#pragma once

namespace Talon
{
enum class Impact { Normal, Light, Heavy, Critical };

struct Controls
{
    double Throttle = 0, AimX = 0, AimY = 0, Yaw = 0, Brake = 0;
    bool Engine = false, Gear = true;
};

// SI, angles in degrees. X forward, Y right. Z is the wheel contact datum.
struct Flight
{
    double X = 0, Y = 0, Z = 0, Speed = 0, Heading = 0, Pitch = 0, Roll = 0;
    double Path = 0, VerticalSpeed = 0, Thrust = 0;
    double TouchdownVz = 0; // Signed vertical velocity immediately before wheel contact.
    Impact Damage = Impact::Normal;
    bool Grounded = true, Stalled = false, Crashed = false;

    void Step(double dt, const Controls& u, double ground = 0);
};
}
