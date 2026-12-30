#include "TalonPawn.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Engine/World.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"

namespace
{
using Talon::Controls;
using Talon::Flight;

void Simulate(Flight& F, const Controls& U, int Steps)
{
    for (int Step = 0; Step < Steps; ++Step)
    {
        F.Step(1.0 / 120, U);
    }
}

void CheckFlight(UWorld* World)
{
    if (!World || !FParse::Param(FCommandLine::Get(), TEXT("TalonFlightTest"))) return;
    APlayerController* PC = World->GetFirstPlayerController();
    ATalonPawn* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    if (!Pawn) return;
    bool Passed = true;
    auto Check = [&](bool Ok, const TCHAR* Test, double First, double Second)
    {
        UE_LOG(LogTemp, Display, TEXT("TalonFlight %s %s %.4f %.4f"), Test,
            Ok ? TEXT("PASS") : TEXT("FAIL"), First, Second);
        Passed &= Ok;
    };

    const bool Experimental = FParse::Param(FCommandLine::Get(), TEXT("TalonExperimentalFlight"));
    UE_LOG(LogTemp, Display, TEXT("TalonFlight mode %s"), Experimental ? TEXT("experimental") : TEXT("legacy"));
    Controls Power;
    Power.Engine = true;
    Power.Throttle = 1;
    Flight F;
    F.Experimental = Experimental;
    Simulate(F, Power, 1);
    const double FirstSpeed = F.Speed;
    UE_LOG(LogTemp, Display, TEXT("TalonFlight UF-01 frame=1 throttle=%.3f thrust=%.4f speed=%.5f"),
        Power.Throttle, F.Thrust, FirstSpeed);
    Check(F.Thrust > 0 && F.Thrust < 1 && FirstSpeed > 0, TEXT("UF-01 spool"), F.Thrust, FirstSpeed);
    Simulate(F, Power, 1199);
    const double Fast = F.Speed;
    Controls Cut;
    const double FullThrust = F.Thrust;
    Simulate(F, Cut, 1);
    Check(F.Thrust > 0 && F.Thrust < FullThrust && FMath::Abs(F.Speed - Fast) < 1,
          TEXT("UF-01 cut"), Cut.Throttle, F.Thrust);
    Simulate(F, Cut, 959);
    Check(FirstSpeed < 1 && Fast > 20 && F.Speed < Fast && F.Speed >= 0, TEXT("UF-01"), Fast, F.Speed);

    Flight Air;
    Air.Experimental = Experimental;
    Air.Grounded = false;
    Air.Z = 2500;
    Air.Speed = 145;
    Controls Cruise = Power;
    Cruise.Throttle = 0.45;
    if (Experimental)
    {
        for (int Mode = 0; Mode < 2; ++Mode)
        {
            Flight Maneuver = Air;
            Maneuver.Speed = 200;
            Maneuver.Z = 5000;
            Controls Command = Power;
            if (Mode == 0) Command.AimX = 1; else Command.AimY = 1;
            double TotalDegrees = 0, MaxStepDegrees = 0;
            for (int i = 0; i < 1200; ++i)
            {
                const double W = Maneuver.Qw, X = Maneuver.Qx, Y = Maneuver.Qy, Z = Maneuver.Qz;
                Maneuver.Step(1.0 / 120, Command);
                const double Dot = FMath::Clamp(FMath::Abs(W*Maneuver.Qw + X*Maneuver.Qx + Y*Maneuver.Qy + Z*Maneuver.Qz), 0.0, 1.0);
                const double Delta = FMath::RadiansToDegrees(2.0 * FMath::Acos(Dot));
                TotalDegrees += Delta;
                MaxStepDegrees = FMath::Max(MaxStepDegrees, Delta);
            }
            Check(TotalDegrees >= 360 && MaxStepDegrees < 2 && !Maneuver.Grounded,
                  Mode == 0 ? TEXT("EX orientation roll") : TEXT("EX orientation pitch"), TotalDegrees, MaxStepDegrees);
        }
    }
    Flight Climb = Air;
    Flight Level = Air;
    Controls NoseUp = Cruise;
    NoseUp.AimY = 0.70;
    Simulate(Climb, NoseUp, 840);
    Simulate(Level, Cruise, 840);
    Check(Climb.Z > Level.Z + 15 && Climb.Speed < Level.Speed, TEXT("UF-02"), Climb.Z-Level.Z, Level.Speed-Climb.Speed);

    Flight Bank = Air, Slow = Air, Rudder = Air;
    Slow.Speed = 100;
    Controls Turn = Cruise;
    Turn.AimX = 0.8;
    Simulate(Bank, Turn, 360);
    Simulate(Slow, Turn, 360);
    Flight SlowLevel = Air, FastLevel = Air;
    SlowLevel.Speed = 100;
    Simulate(SlowLevel, Cruise, 360);
    Simulate(FastLevel, Cruise, 360);
    Check(Slow.Roll > 5 && Slow.Heading > 0 && Slow.Speed < SlowLevel.Speed && Bank.Speed < FastLevel.Speed,
          TEXT("UF-03 bank drag"), FastLevel.Speed - Bank.Speed, SlowLevel.Speed - Slow.Speed);
    UE_LOG(LogTemp, Display, TEXT("TalonFlight UF-03 bank slow=%.3f fast=%.3f speed slow=%.3f fast=%.3f"),
        Slow.Roll, Bank.Roll, Slow.Speed, Bank.Speed);
    Controls Yaw = Cruise;
    Yaw.Yaw = 0.9;
    Simulate(Rudder, Yaw, 240);
    Check(Bank.Roll > 5 && Bank.Heading > 0 && Rudder.Heading > 0 &&
          !FMath::IsNearlyEqual(Slow.Heading, Bank.Heading, 0.01), TEXT("UF-03"), Bank.Heading, Slow.Heading);

    Flight Stall = Air;
    Stall.Speed = 39;
    Simulate(Stall, Cut, 120);
    const bool LostLift = Stall.Stalled && Stall.VerticalSpeed < 0 && Stall.Z < Air.Z;
    Check(LostLift, TEXT("UF-04 entry"), Stall.Z, Stall.VerticalSpeed);
    Controls Recover = Power;
    Recover.AimY = -0.65;
    Simulate(Stall, Recover, 960);
    Recover.AimY = 0;
    Simulate(Stall, Recover, 600);
    Check(LostLift && !Stall.Stalled && Stall.Speed > 80 && FMath::Abs(Stall.VerticalSpeed) < 1.0, TEXT("UF-04"), Stall.Speed, Stall.Z);

    Flight Circuit;
    Circuit.Experimental = Experimental;
    int Takeoffs = 0, Landings = 0;
    bool Continuous = true;
    auto FlyStep = [&](const Controls& Command)
    {
        constexpr double Dt = 1.0 / 120;
        const Flight Prev = Circuit;
        Circuit.Step(Dt, Command);
        const double Distance = FVector(Circuit.X-Prev.X, Circuit.Y-Prev.Y, Circuit.Z-Prev.Z).Size();
        Continuous &= Distance <= FMath::Max(Prev.Speed, Circuit.Speed) * Dt + 1e-6
            && FMath::Abs(Circuit.Speed - Prev.Speed) <= 40 * Dt
            && FMath::Abs(Circuit.Pitch - Prev.Pitch) <= 33 * Dt
            && FMath::Abs(Circuit.Roll - Prev.Roll) <= 91 * Dt
            && FMath::Abs(FMath::FindDeltaAngleDegrees(Prev.Heading, Circuit.Heading)) <= 35 * Dt;
        if (Prev.Grounded != Circuit.Grounded)
        {
            if (Circuit.Grounded) ++Landings; else ++Takeoffs;
            UE_LOG(LogTemp, Display, TEXT("TalonFlight UF-05 grounded=%d distance=%.4f speed=%.3f touchVz=%.4f"),
                int(Circuit.Grounded), Distance, Circuit.Speed, Circuit.TouchdownVz);
        }
    };
    for (int i = 0; i < 960; ++i) FlyStep(Power);
    Controls Rotate = Power;
    Rotate.AimY = 0.55;
    for (int i = 0; i < 600; ++i) FlyStep(Rotate);
    const double Peak = Circuit.Z;
    Controls Descent;
    Descent.AimY = -0.08;
    for (int i = 0; i < 12000 && !Circuit.Grounded; ++i) FlyStep(Descent);
    Check(Continuous && Takeoffs == 1 && Landings == 1, TEXT("UF-05 continuity"), Takeoffs, Landings);
    Check(Peak > 1 && Circuit.Grounded && !Circuit.Crashed && Circuit.TouchdownVz < 0
        && Circuit.TouchdownVz > -6.5 && Circuit.Speed > 0, TEXT("UF-05"), Peak, Circuit.TouchdownVz);

    if (Experimental)
    {
        // A closed-loop approach is separate from the legacy open-loop circuit.
        // This simple test pilot regulates speed, vertical speed, pitch rate and bank.
        Flight ApproachFlight;
        ApproachFlight.Experimental = true;
        ApproachFlight.Grounded = false;
        ApproachFlight.Z = 250;
        ApproachFlight.Speed = 100;
        ApproachFlight.Path = -2;
        ApproachFlight.Pitch = 4;
        Controls Pilot;
        Pilot.Engine = true;
        Pilot.Gear = true;
        for (int i = 0; i < 120 * 180 && !ApproachFlight.Grounded; ++i)
        {
            const double DesiredVz = ApproachFlight.Z > 15 ? -3.0 : -1.5;
            const double DesiredPitch = FMath::Clamp(4.0 + (DesiredVz - ApproachFlight.VerticalSpeed) * 0.65, -4.0, 12.0);
            Pilot.Throttle = FMath::Clamp(0.48 + (100.0 - ApproachFlight.Speed) * 0.035, 0.0, 1.0);
            Pilot.AimY = FMath::Clamp((DesiredPitch - ApproachFlight.Pitch) * 0.055 - ApproachFlight.PitchRate * 0.8, -1.0, 1.0);
            Pilot.AimX = FMath::Clamp(-ApproachFlight.Roll * 0.035 - ApproachFlight.RollRate * 0.8, -1.0, 1.0);
            ApproachFlight.Step(1.0 / 120, Pilot);
        }
        Check(ApproachFlight.Grounded && !ApproachFlight.Crashed && ApproachFlight.TouchdownVz < 0 && ApproachFlight.TouchdownVz > -6.5,
              TEXT("EX feedback approach"), ApproachFlight.Z, ApproachFlight.TouchdownVz);
        const bool TouchedDown = ApproachFlight.Grounded && !ApproachFlight.Crashed;
        int GroundDepartures = 0;
        Pilot.Throttle = 0;
        Pilot.Brake = 1;
        Pilot.AimX = Pilot.AimY = Pilot.Yaw = 0;
        for (int i = 0; i < 120 * 60 && TouchedDown && ApproachFlight.Speed > 0.5 && !ApproachFlight.Crashed; ++i)
        {
            const bool WasGrounded = ApproachFlight.Grounded;
            ApproachFlight.Step(1.0 / 120, Pilot);
            if (WasGrounded && !ApproachFlight.Grounded) ++GroundDepartures;
        }
        Check(TouchedDown && ApproachFlight.Grounded && !ApproachFlight.Crashed && GroundDepartures == 0 && ApproachFlight.Speed <= 0.5,
              TEXT("EX landing rollout"), GroundDepartures, ApproachFlight.Speed);
    }

    UStaticMeshComponent* Proxy = NewObject<UStaticMeshComponent>(Pawn);
    Proxy->SetStaticMesh(LoadObject<UStaticMesh>(nullptr, TEXT("/Engine/BasicShapes/Cube.Cube")));
    Proxy->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Proxy->SetupAttachment(Pawn->GetRootComponent());
    Proxy->RegisterComponent();
    if (!Proxy->GetStaticMesh()) return;
    auto Replay = [&](int Frames)
    {
        Pawn->Flight = Air;
        Pawn->Accumulator = 0;
        Pawn->Throttle = 0.6f;
        Pawn->bEngineOn = true;
        Pawn->AimInput = FVector2D(0.35, 0.1);
        for (int i = 0; i < Frames; ++i) Pawn->AdvanceFlight(2.f / Frames);
        return Pawn->Flight;
    };
    auto Matches = [](const Flight& A, const Flight& B)
    {
        return A.X == B.X && A.Y == B.Y && A.Z == B.Z && A.Speed == B.Speed
            && A.Heading == B.Heading && A.Pitch == B.Pitch && A.Roll == B.Roll;
    };
    const Flight Visible = Replay(120);
    Proxy->DestroyComponent();
    const Flight Hidden = Replay(120);
    const Flight Hidden30 = Replay(60);
    const Flight Hidden144 = Replay(288);
    Check(Visible.Roll > 0 && Matches(Visible, Hidden), TEXT("TM-01 mesh 60Hz"), Visible.X, Hidden.X);
    Check(Matches(Hidden, Hidden30), TEXT("TM-01 frame 30Hz"), Hidden.X, Hidden30.X);
    const double Distance144 = FVector(Hidden.X-Hidden144.X, Hidden.Y-Hidden144.Y, Hidden.Z-Hidden144.Z).Size();
    const FQuat Orientation60 = Hidden.AirStateValid ? FQuat(Hidden.Qx, Hidden.Qy, Hidden.Qz, Hidden.Qw) : FRotator(Hidden.Pitch, Hidden.Heading, Hidden.Roll).Quaternion();
    const FQuat Orientation144 = Hidden144.AirStateValid ? FQuat(Hidden144.Qx, Hidden144.Qy, Hidden144.Qz, Hidden144.Qw) : FRotator(Hidden144.Pitch, Hidden144.Heading, Hidden144.Roll).Quaternion();
    const double Angle144 = FMath::RadiansToDegrees(Orientation60.AngularDistance(Orientation144));
    UE_LOG(LogTemp, Display, TEXT("TalonFlight FPS 60 vs 144 position_m=%.6f speed_mps=%.6f orientation_deg=%.6f"), Distance144, FMath::Abs(Hidden.Speed-Hidden144.Speed), Angle144);
    Check(Distance144 < 0.01 && FMath::Abs(Hidden.Speed-Hidden144.Speed) < 0.01 && Angle144 < 0.01,
          TEXT("TM-01 frame 144Hz"), Distance144, Angle144);
    UE_LOG(LogTemp, Display, TEXT("TalonFlight result %s"), Passed ? TEXT("PASS") : TEXT("FAIL"));
}

FAutoConsoleCommandWithWorld FlightCheck(TEXT("IronTalon.CheckFlight"), TEXT("Flight validation"),
    FConsoleCommandWithWorldDelegate::CreateStatic(&CheckFlight));
}
#endif
