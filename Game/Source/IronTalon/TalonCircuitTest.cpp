#include "TalonPawn.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Components/InputComponent.h"
#include "Camera/CameraComponent.h"
#include "TalonVisual.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "HAL/IConsoleManager.h"
#include "InputKeyEventArgs.h"

namespace
{
bool CheckImpact(double Sink, Talon::Impact Expected)
{
    // Four separate, identical approach fixtures. Never modify the circuit pawn.
    Talon::Flight State;
    State.Grounded = false;
    State.Speed = 90;
    State.Z = .005;
    State.Path = FMath::RadiansToDegrees(FMath::Asin(-Sink / State.Speed));
    Talon::Controls U;
    U.Gear = true;
    U.AimY = State.Path / 27.;
    State.Step(1./120, U);
    const bool Contact = State.Grounded && State.Damage == Expected && FMath::Abs(State.TouchdownVz + Sink) < .1;
    const double ContactSpeed = State.Speed;
    U.AimY = 0;
    U.Engine = true;
    U.Throttle = 1;
    U.Yaw = .8;
    for (int i=0; i<120; ++i) State.Step(1./120,U);
    const bool Critical = Expected == Talon::Impact::Critical;
    const bool Heavy = Expected == Talon::Impact::Heavy;
    const bool Response = Critical ? State.Crashed && State.Speed == 0 && State.X < 1 :
        Heavy ? !State.Crashed && State.Speed < ContactSpeed && State.Thrust == 0 && State.Heading == 0 :
        !State.Crashed && State.Speed > ContactSpeed && State.Heading > 0;
    UE_LOG(LogTemp, Display, TEXT("TalonCircuit HS-01 impact=%d vz=%.3f speed=%.2f heading=%.2f crashed=%d %s"),
        int(State.Damage),State.TouchdownVz,State.Speed,State.Heading,int(State.Crashed),
        Contact && Response ? TEXT("PASS") : TEXT("FAIL"));
    return Contact && Response;
}

void CheckCircuit(UWorld* World)
{
    if (!World || !FParse::Param(FCommandLine::Get(), TEXT("TalonCircuitTest"))) return;
    auto* PC = World->GetFirstPlayerController();
    auto* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    auto* Binding = Pawn ? Pawn->FindComponentByClass<UInputComponent>() : nullptr;
    if (!Binding || !PC->PlayerInput) return;
    UPlayerInput* Input = PC->PlayerInput;
    const TArray<UInputComponent*> Stack{Binding};
    constexpr float Dt = 1.f / 120.f;
    const auto& F = Pawn->Flight;
    auto Record = [&](const TCHAR* Event, int32 Frame)
    {
        UE_LOG(LogTemp, Display, TEXT("TalonCircuit %s step=%d xyz=(%.2f,%.2f,%.2f) v=%.2f hdg=%.2f bank=%.2f vz=%.2f gas=%.3f"),
            Event, Frame, F.X,F.Y,F.Z,F.Speed,F.Heading,F.Roll,F.TouchdownVz,Pawn->Throttle);
    };
    auto Key = [&](FKey Button, bool Press)
    {
        Input->InputKey(FInputKeyEventArgs::CreateSimulated(Button, Press ? IE_Pressed : IE_Released, Press ? 1.f : 0.f));
    };
    TSet<FKey> Held;
    auto Hold = [&](FKey Button, bool Down)
    {
        if (Held.Contains(Button) == Down) return;
        Key(Button, Down);
        if (Down) Held.Add(Button); else Held.Remove(Button);
    };
    auto Axis = [&](FKey Button, double Demand, double Current)
    {
        // Convert the pilot's desired control deflection to the configured mouse target.
        const double Target = FMath::Sign(Demand) * FMath::Pow(FMath::Abs(Demand),
            1.0 / FMath::Clamp(double(Pawn->MouseResponseExponent), 1.0, 3.0));
        Input->InputKey(FInputKeyEventArgs::CreateSimulated(Button, IE_Axis,
            float((Target - Current) / Pawn->MouseSensitivity), 1));
    };

    // Verify that the inverse curve supplies the intended control deflection.
    bool CurveMatches = true;
    for (const double Demand : { -1.0, -.55, -.1, 0.0, .1, .55, 1.0 })
    {
        const double Exp = FMath::Clamp(double(Pawn->MouseResponseExponent), 1.0, 3.0);
        const double Target = FMath::Sign(Demand) * FMath::Pow(FMath::Abs(Demand), 1.0 / Exp);
        const double Result = FMath::Sign(Target) * FMath::Pow(FMath::Abs(Target), Exp);
        CurveMatches &= FMath::Abs(Result - Demand) < 1e-6;
    }
    UE_LOG(LogTemp, Display, TEXT("TalonCircuit mouse demand conversion %s"), CurveMatches ? TEXT("PASS") : TEXT("FAIL"));

    enum class ELeg { Taxi, Align, Run, Climb, Orbit, Approach, Stop };
    ELeg Leg = ELeg::Taxi;
    bool Ok = CurveMatches && F.Grounded && !Pawn->bEngineOn && F.Speed == 0 &&
        FMath::Abs(F.X-130)<.1 && FMath::Abs(F.Y+150)<.1 && FMath::Abs(F.Heading-90)<.1;
    double Turn = 0, Peak = 0, PeakBank = 0;
    int32 Frame = 0;
    int32 Switches = 0;
    Record(TEXT("hangar"), Frame);
    for (; Ok && Frame < 180*120; ++Frame)
    {
        double Power = 0.055, Bank = 0, Vertical = 0;
        switch (Leg)
        {
        case ELeg::Taxi:
            if (F.Y >= -30)
            {
                Record(TEXT("exit"),Frame);
                Leg = ELeg::Align;
            }
            break;
        case ELeg::Align:
            if (F.Heading < .3)
            {
                Record(TEXT("aligned"),Frame);
                Ok &= FMath::Abs(F.Y) < 10 && F.X > 140 && F.X < 200;
                Leg = ELeg::Run;
            }
            break;
        case ELeg::Run:
            Power = 1;
            if (F.Speed > 85) Vertical = .62;
            if (!F.Grounded)
            {
                Record(TEXT("takeoff"),Frame);
                Ok &= F.X < 3400 && FMath::Abs(F.Y) < 25;
                Leg = ELeg::Climb;
            }
            break;
        case ELeg::Climb:
        case ELeg::Orbit:
        {
            const double Remaining = 360 - Turn;
            if (Leg == ELeg::Climb && F.Z >= 55)
            {
                Record(TEXT("turn"),Frame);
                Leg = ELeg::Orbit;
            }
            if (Leg == ELeg::Orbit)
            {
                Bank = FMath::Clamp((Remaining - 0.025 * F.Roll) / 13., -.4, .78);
                if (Remaining < .4 && FMath::Abs(F.Roll)<3)
                {
                    Record(TEXT("return"),Frame);
                    Leg = ELeg::Approach;
                }
            }
            Vertical = FMath::Clamp((78. - F.Z) / 130., -.15, .45);
            Power = FMath::Clamp(.15 + .084 * (100-F.Speed) + .39 * Vertical, 0., .85);
            break;
        }
        case ELeg::Approach:
        {
            const double Desired = FMath::Clamp(-F.Y * .14, -16., 16.);
            Bank = FMath::Clamp((Desired - F.Heading - .025 * F.Roll) / 12., -.55, .55);
            Power = FMath::Clamp(.095 + .06 * (90 - F.Speed), 0., .35);
            Vertical = F.Z > 10 ? -.235 : -.052;
            if (F.Grounded)
            {
                Record(TEXT("touchdown"),Frame);
                Ok &= F.X > 0 && F.X < 3400 && FMath::Abs(F.Y)<25 &&
                    F.TouchdownVz < 0 && F.TouchdownVz >= -6.5 && Pawn->bGearDown;
                Leg = ELeg::Stop;
            }
            break;
        }
        case ELeg::Stop:
            Power = 0;
            break;
        }

        const bool Flip = (Leg == ELeg::Taxi && F.Y > -105 && Switches == 0)
            || (Leg == ELeg::Orbit && F.Roll > 40 && Switches == 1)
            || (Leg == ELeg::Approach && !F.Grounded && Switches == 2)
            || (Leg == ELeg::Approach && F.Z < 60 && F.Z > 40 && Switches == 3);
        if (Flip)
        {
            const auto OldPose = Pawn->GetActorTransform();
            const double OldSpeed = F.Speed;
            const auto OldAim = Pawn->AimInput;
            const float OldThrottle = Pawn->Throttle;
            const bool OldCamera = Pawn->bCockpit;
            Key(EKeys::V, true);
            Input->ProcessInputStack(Stack, Dt, false);
            Key(EKeys::V, false);
            Input->ProcessInputStack(Stack, Dt, false);
            const bool Stable = OldCamera != Pawn->bCockpit && Pawn->GetActorTransform().Equals(OldPose)
                && OldSpeed == F.Speed && OldThrottle == Pawn->Throttle && OldAim.Equals(Pawn->AimInput);
            UE_LOG(LogTemp, Display, TEXT("TalonCircuit KK-03 switch=%d step=%d bank=%.1f poseDelta=%.4f speedDelta=%.4f aimDelta=%.4f powerDelta=%.4f %s"),
                Switches,Frame,F.Roll,FVector::Dist(OldPose.GetLocation(),Pawn->GetActorLocation()),
                F.Speed-OldSpeed,(OldAim-Pawn->AimInput).Size(),double(Pawn->Throttle-OldThrottle),Stable ? TEXT("PASS") : TEXT("FAIL"));
            Ok &= Stable;
            ++Switches;
        }
        Hold(EKeys::W, Frame == 0);
        // Scroll actions represent discrete notches, not held axes.
        const bool Notch = Frame % 2 == 0;
        Hold(EKeys::MouseScrollUp, Notch && Pawn->Throttle < Power - Pawn->ThrottleStep * .5);
        Hold(EKeys::MouseScrollDown, Notch && Pawn->Throttle > Power + Pawn->ThrottleStep * .5);
        Hold(EKeys::Z, Leg == ELeg::Align || (Leg == ELeg::Run && F.Heading > .04));
        Hold(EKeys::X, Leg == ELeg::Run && F.Heading < -.04);
        Hold(EKeys::SpaceBar, Leg == ELeg::Stop);
        Axis(EKeys::MouseX, Bank, Pawn->AimInput.X);
        Axis(EKeys::MouseY, Vertical, Pawn->AimInput.Y);
        Input->ProcessInputStack(Stack, Dt, false);
        const Talon::Flight Previous = F;
        Pawn->Tick(Dt);
        if (Flip && Leg == ELeg::Approach)
        {
            const FVector Eye = Pawn->Camera->GetComponentLocation();
            const FVector Center = FVector(285000,0,0)-Eye;
            const double Dot = FVector::DotProduct(Pawn->Camera->GetForwardVector(), Center.GetSafeNormal());
            const bool EyeOk = Pawn->bCockpit ? Pawn->Camera->GetRelativeLocation().Equals(Pawn->Visual->Pilot,1.)
                                              : Pawn->Camera->GetRelativeLocation().X < -900;
            const bool InView = EyeOk && Dot > .94 && Eye.Z > 0;
            UE_LOG(LogTemp, Display, TEXT("TalonCircuit DY-01 cockpit=%d runwayDot=%.4f z=%.2f %s"),
                int(Pawn->bCockpit), Dot, F.Z, InView ? TEXT("PASS") : TEXT("FAIL"));
            Ok &= InView;
        }
        if (Leg == ELeg::Orbit)
            Turn += FMath::FindDeltaAngleDegrees(Previous.Heading,F.Heading);
        Peak = FMath::Max(Peak,F.Z);
        PeakBank = FMath::Max(PeakBank,FMath::Abs(F.Roll));
        const double Travel = FVector(F.X-Previous.X,F.Y-Previous.Y,F.Z-Previous.Z).Size();
        Ok &= Pawn->bEngineOn && !F.Crashed && !F.Stalled && Travel <= F.Speed * Dt + .001 &&
            FMath::Abs(F.Speed-Previous.Speed) < .5 &&
            Pawn->GetActorLocation().Equals(FVector(F.X,F.Y,F.Z)*100, .1);
        if (Leg == ELeg::Stop && F.Speed < .01) break;
    }
    Record(TEXT("end"), Frame);
    Ok &= Leg == ELeg::Stop && F.Grounded && F.Speed < .01 && F.X < 3400 &&
        FMath::Abs(F.Y) < 25 && FMath::Abs(Turn-360)<1 && Peak > 75 && PeakBank > 40;
    UE_LOG(LogTemp, Display, TEXT("TalonCircuit turn=%.2f peak=%.2f bank=%.2f"),Turn,Peak,PeakBank);
    Ok &= Switches == 4;
    Ok &= CheckImpact(2, Talon::Impact::Normal);
    Ok &= CheckImpact(4, Talon::Impact::Light);
    Ok &= CheckImpact(8, Talon::Impact::Heavy);
    Ok &= CheckImpact(14, Talon::Impact::Critical);
    auto TapMenu = [&](FKey Button)
    {
        for (bool Press : {true,false})
        {
            Key(Button,Press);
            Input->ProcessInputStack(Stack,Dt,PC->IsPaused());
        }
    };
    const FVector Before = Pawn->GetActorLocation();
    const int32 Original = Pawn->AudioLevel;
    TapMenu(EKeys::Escape);
    bool Menu = Pawn->bPauseMenu && PC->IsPaused();
    TapMenu(EKeys::Left);
    Menu &= Pawn->AudioLevel == Original-1;
    Pawn->Tick(.1f);
    Menu &= Before.Equals(Pawn->GetActorLocation()) && F.Speed < .01;
    TapMenu(EKeys::Right);
    TapMenu(EKeys::Escape);
    Menu &= !Pawn->bPauseMenu && !PC->IsPaused() && Pawn->AudioLevel == Original;
    UE_LOG(LogTemp, Display, TEXT("TalonCircuit pause resume volume %s"), Menu ? TEXT("PASS") : TEXT("FAIL"));
    Ok &= Menu;
    auto PeakPcm = [](double Speed, double Power, bool Engine)
    {
        FTalonSound Synth;
        TArray<int16> Samples;
        Samples.SetNumUninitialized(24000);
        Synth.Generate(Samples,Speed,Power,Engine,false);
        int32 Maximum = 0;
        for (int16 Value : Samples) Maximum = FMath::Max(Maximum,FMath::Abs(int32(Value)));
        return Maximum;
    };
    const int32 Silence = PeakPcm(0,0,false);
    const int32 RPM = PeakPcm(0,1,true);
    const int32 Air = PeakPcm(130,0,false);
    UE_LOG(LogTemp, Display, TEXT("TalonCircuit PCM silence=%d engine=%d wind=%d"), Silence,RPM,Air);
    Ok &= Silence == 0 && RPM > 1000 && Air > 1000 && RPM != Air;
    UE_LOG(LogTemp, Display, TEXT("TalonCircuit result %s"), Ok ? TEXT("PASS") : TEXT("FAIL"));
}
FAutoConsoleCommandWithWorld CircuitCheck(TEXT("IronTalon.CheckCircuit"),TEXT("Fly one continuous circuit"),
    FConsoleCommandWithWorldDelegate::CreateStatic(&CheckCircuit));
}
#endif
