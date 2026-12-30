#pragma once

namespace Talon
{
enum class Impact { Normal, Light, Heavy, Critical };

// Experimental gameplay coefficients, expressed in SI/radians, not F-16 data.
struct AeroTuning
{
    double LiftSlope = 4.6, ZeroLift = 0.20, MaximumLift = 1.7;
    double StallEnter = 0.32, StallRecover = 0.25, StallLoss = 0.8;
    double RollMoment = 4.8, PitchMoment = 2.04, YawMoment = 0.96;
    double RollDamping = 2.4, PitchDamping = 2.4, YawDamping = 2.4;
    double PitchStability = 1.2, SideslipStability = 0.5;
};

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

    // Quaternion body orientation and world velocity (SI). Initialized at liftoff.
    double Qw = 1, Qx = 0, Qy = 0, Qz = 0;
    double Vx = 0, Vy = 0, Vz = 0;
    double RollRate = 0, PitchRate = 0, YawRate = 0;
    bool AirStateValid = false;
    // Opt-in prototype; old, validated flight remains the default.
    bool Experimental = false;
    AeroTuning Tuning;
    void Step(double dt, const Controls& u, double ground = 0);
    void GroundStep(double dt, const Controls& u, double ground);
};
}
