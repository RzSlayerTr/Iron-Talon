#pragma once
class UWorld;

namespace TalonLandscape
{
    // Shared height field, metres. The runway's wheel datum is zero.
    double Elevation(double X, double Y);
    void Create(UWorld* World);
}
