#pragma once

#include "CoreMinimal.h"

// Deterministic mono PCM, independent of the presence of an audio device.
struct FTalonSound
{
    static constexpr int32 SampleRate = 24000;
    double Turbine = 0, Fan = 0;
    float Spool = 0, Wind = 0, Low = 0, Fast = 0;
    uint32 Seed = 113;

    void Generate(TArray<int16>& Buffer, double Speed, double Throttle, bool Engine, bool Cockpit)
    {
        const float Flow = float(FMath::Clamp(Speed / 220., 0., 1.));
        const float Target = Engine ? .27f + .73f * float(Throttle) : 0.f;
        for (int16& Sample : Buffer)
        {
            Spool += (Target - Spool) * (Engine ? .00012f : .000055f);
            Wind += (Flow - Wind) * .00045f;
            Seed = 1664525u * Seed + 1013904223u;
            const float Noise = float(Seed >> 8) / 8388608.f - 1.f;
            Low += .033f * (Noise - Low);
            Fast += .33f * (Noise - Fast);
            Turbine = FMath::Frac(Turbine + (285. + 1700. * Spool) / SampleRate);
            Fan = FMath::Frac(Fan + (48. + 101. * Spool) / SampleRate);
            const float EngineMix = Spool * (.11f * FMath::Sin(2 * UE_DOUBLE_PI * Fan)
                + .049f * FMath::Sin(2 * UE_DOUBLE_PI * Turbine) + 1.24f * Low + .17f * Fast);
            const float AirMix = Wind * (.49f * (Fast - Low) + .81f * Low);
            const float Mix = (Cockpit ? .46f : 1.f) * EngineMix + (Cockpit ? .63f : 1.f) * AirMix;
            Sample = int16(FMath::Clamp(Mix,-1.f,1.f) * 30000);
        }
    }
};
