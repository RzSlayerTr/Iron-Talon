#pragma once

class UWorld;

namespace TalonBase
{
    void Build(UWorld* World);

    // Metres, world axes. Z is wheel height above the airfield.
    bool Obstacle(double X, double Y, double Z);
}
