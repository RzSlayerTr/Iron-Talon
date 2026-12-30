#include "TalonPawn.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Camera/CameraComponent.h"
#include "TalonLandscape.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "GameFramework/InputSettings.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "HAL/IConsoleManager.h"
#include "InputKeyEventArgs.h"

namespace
{
void TestTalonControls(UWorld* World)
{
    APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
    ATalonPawn* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    UInputComponent* Binding = Pawn ? Pawn->FindComponentByClass<UInputComponent>() : nullptr;
    if (!Binding || !PC->PlayerInput || !FParse::Param(FCommandLine::Get(), TEXT("TalonInputTest")))
    {
        UE_LOG(LogTemp, Error, TEXT("TalonControls: Missing pawn, input or -TalonInputTest flag"));
        return;
    }

    // Drive the real UE input stack of this isolated, disposable test session.
    UPlayerInput* Input = PC->PlayerInput;
    const TArray<UInputComponent*> Stack = { Binding };
    const float Step = 1.0f / 60.0f;
    auto Frame = [&]()
    {
        Input->ProcessInputStack(Stack, Step, PC->IsPaused());
        Pawn->Tick(Step);
    };
    auto Key = [&](FKey Button, EInputEvent Event)
    {
        Input->InputKey(FInputKeyEventArgs::CreateSimulated(Button, Event, Event == IE_Pressed ? 1.f : 0.f));
        Frame();
    };
    auto Tap = [&](FKey Button)
    {
        Key(Button, IE_Pressed);
        Key(Button, IE_Released);
    };
    auto Mouse = [&](FKey Axis, float Amount)
    {
        Input->InputKey(FInputKeyEventArgs::CreateSimulated(Axis, IE_Axis, Amount, 1));
        Frame();
    };

    bool bPassed = true;
    auto Expect = [&](bool Condition, const TCHAR* Description)
    {
        UE_LOG(LogTemp, Display, TEXT("TalonControls %s %s"), Description, Condition ? TEXT("PASS") : TEXT("FAIL"));
        bPassed &= Condition;
    };
    Frame();
    const FTransform Start = Pawn->GetActorTransform();
    Mouse(EKeys::MouseX, 12);
    const bool Right = Pawn->AimInput.X > 0;
    Mouse(EKeys::MouseX, -24);
    const bool Left = Pawn->AimInput.X < 0;
    Mouse(EKeys::MouseY, 12);
    const bool Up = Pawn->AimInput.Y > 0;
    Mouse(EKeys::MouseY, -24);
    Expect(Right && Left && Up && Pawn->AimInput.Y < 0 && Start.Equals(Pawn->GetActorTransform()), TEXT("KK-01"));

    Tap(EKeys::MouseScrollUp);
    const float InitialThrottle = Pawn->Throttle;
    Frame();
    Expect(FMath::IsNearlyEqual(InitialThrottle, Pawn->ThrottleStep) && Pawn->Throttle == InitialThrottle, TEXT("wheel up and hold"));
    Tap(EKeys::MouseScrollDown);
    Expect(FMath::IsNearlyZero(Pawn->Throttle), TEXT("wheel down"));
    Tap(EKeys::MouseScrollUp);
    Pawn->bInvertMousePitch = true;
    const double BeforeInverted = Pawn->AimInput.Y;
    Mouse(EKeys::MouseY, 10);
    Expect(Pawn->AimInput.Y < BeforeInverted, TEXT("inverted mouse pitch"));
    Pawn->bInvertMousePitch = false;
    Pawn->bInvertMouseYaw = true;
    const double BeforeInvertedYaw = Pawn->AimInput.X;
    Mouse(EKeys::MouseX, 10);
    Expect(Pawn->AimInput.X < BeforeInvertedYaw, TEXT("inverted mouse yaw"));
    Pawn->bInvertMouseYaw = false;
    Key(EKeys::Q, IE_Pressed);
    Expect(Pawn->PitchKeyboard > 0, TEXT("keyboard pitch"));
    Key(EKeys::Q, IE_Released);
    Key(EKeys::A, IE_Pressed);
    Expect(Pawn->RollKeyboard < 0, TEXT("keyboard roll"));
    Key(EKeys::A, IE_Released);
    Key(EKeys::Z, IE_Pressed);
    Expect(Pawn->YawInput < 0, TEXT("keyboard yaw"));
    Key(EKeys::Z, IE_Released);
    for (int ViewIndex = 0; ViewIndex < 2; ++ViewIndex)
    {
        const FVector2D OriginalAim = Pawn->AimInput;
        Key(EKeys::C, IE_Pressed);
        Frame();
        Expect(Pawn->bFreeLook && Pawn->LookOffset.IsNearlyZero() && Pawn->AimInput.Equals(OriginalAim), TEXT("KK-02 idle"));
        Mouse(EKeys::MouseX, 12);
        Mouse(EKeys::MouseY, -15);
        Expect(!Pawn->LookOffset.IsNearlyZero() && Pawn->AimInput.Equals(OriginalAim), TEXT("KK-02 moving"));
        Key(EKeys::C, IE_Released);
        Frame();
        Expect(!Pawn->bFreeLook && Pawn->LookOffset.IsNearlyZero() && Pawn->AimInput.Equals(OriginalAim), TEXT("KK-02 release"));

        const FRotator Pose(0.0, 0.0, 30.0 * ViewIndex);
        const FTransform Expected(Pose.Quaternion(), Start.GetLocation(), Start.GetScale3D());
        Pawn->SetActorTransform(Expected);
        const FVector Before = Pawn->Camera->GetRelativeLocation();
        const bool WasCockpit = Pawn->bCockpit;
        Tap(EKeys::V);
        Expect(Pawn->bCockpit != WasCockpit && !Before.Equals(Pawn->Camera->GetRelativeLocation())
            && Pawn->GetActorTransform().Equals(Expected) && InitialThrottle > 0
            && Pawn->Throttle == InitialThrottle && Pawn->AimInput.Equals(OriginalAim),
            ViewIndex == 0 ? TEXT("KK-03 level") : TEXT("KK-03 bank30"));
    }
    Pawn->SetActorTransform(Start);

    // Camera remains above terrain for low-altitude pitch and bank without moving physics.
    for (const FRotator Pose : { FRotator(20, 0, 0), FRotator(15, 0, 30), FRotator(15, 0, 90) })
    {
        Pawn->bCockpit = false;
        Pawn->SetActorLocationAndRotation(FVector(0, 0, 100), Pose);
        const auto BeforeFlight = Pawn->Flight;
        Frame();
        const FVector Eye = Pawn->Camera->GetComponentLocation();
        const double GroundCm = 100.0 * TalonLandscape::Elevation(Eye.X / 100.0, Eye.Y / 100.0);
        Expect(Eye.Z >= GroundCm && Pawn->Flight.X == BeforeFlight.X && Pawn->Flight.Z == BeforeFlight.Z,
            TEXT("ground camera and physics independence"));
    }
    Pawn->SetActorTransform(Start);

    Key(EKeys::C, IE_Pressed);
    Tap(EKeys::R);
    Mouse(EKeys::MouseX, 11);
    Expect(Pawn->bFreeLook && Pawn->AimInput.IsNearlyZero() && !Pawn->LookOffset.IsNearlyZero(), TEXT("KK-02 restart"));
    Key(EKeys::C, IE_Released);
    Frame();
    Expect(!Pawn->bFreeLook && Pawn->AimInput.IsNearlyZero(), TEXT("KK-02 restart release"));

    // Change the per-player bindings only. The input config on disk stays intact.
    const UInputSettings* Settings = GetDefault<UInputSettings>();
    TSet<FKey> Reserved;
    for (const FInputActionKeyMapping& Item : Settings->GetActionMappings()) { Reserved.Add(Item.Key); }
    for (const FInputAxisKeyMapping& Item : Settings->GetAxisMappings()) { Reserved.Add(Item.Key); }
    TArray<FKey> Candidates = { EKeys::H, EKeys::J, EKeys::K, EKeys::L, EKeys::M, EKeys::N,
        EKeys::B, EKeys::U, EKeys::I, EKeys::O, EKeys::P, EKeys::Y, EKeys::T, EKeys::Q, EKeys::X,
        EKeys::NumPadZero, EKeys::NumPadOne, EKeys::NumPadTwo, EKeys::NumPadThree,
        EKeys::NumPadFour, EKeys::NumPadFive, EKeys::NumPadSix, EKeys::NumPadSeven };
    Candidates.RemoveAll([&](FKey Button) { return Reserved.Contains(Button); });

    auto State = [&](FName Action) -> double
    {
        if (Action == TEXT("FreeLook")) { return Pawn->bFreeLook; }
        if (Action == TEXT("ChangeCamera")) { return Pawn->bCockpit; }
        if (Action == TEXT("Engine")) { return Pawn->bEngineOn; }
        if (Action == TEXT("Gear")) { return Pawn->bGearDown; }
        if (Action == TEXT("Help")) { return Pawn->bShowHelp; }
        if (Action == TEXT("PauseMenu")) { return Pawn->bPauseMenu; }
        if (Action == TEXT("VolumeDown") || Action == TEXT("VolumeUp")) { return Pawn->AudioLevel; }
        if (Action == TEXT("Restart") || Action == TEXT("ThrottleUp") || Action == TEXT("ThrottleDown")) { return Pawn->Throttle; }
        if (Action == TEXT("Yaw")) { return Pawn->YawInput; }
        if (Action == TEXT("PitchKeyboard")) { return Pawn->PitchKeyboard; }
        if (Action == TEXT("RollKeyboard")) { return Pawn->RollKeyboard; }
        if (Action == TEXT("Brake")) { return Pawn->BrakeInput; }
        if (Action == TEXT("AimRight")) { return Pawn->AimInput.X; }
        if (Action == TEXT("AimUp")) { return Pawn->AimInput.Y; }
        return 0.0;
    };

    auto Verify = [&](FName Name, FKey Old, FKey New, bool bAnalog)
    {
        const bool bVolume = Name == TEXT("VolumeDown") || Name == TEXT("VolumeUp");
        if (bVolume) { Tap(EKeys::Escape); }
        if (Name == TEXT("Restart") || Name == TEXT("ThrottleUp") || Name == TEXT("ThrottleDown")) { Pawn->Throttle = 0.5f; }
        const double Before = State(Name);
        auto Press = [&](FKey Button)
        {
            if (bAnalog) { Mouse(Button, 12); }
            else { Key(Button, IE_Pressed); }
            const double During = State(Name);
            if (!bAnalog) { Key(Button, IE_Released); }
            return During;
        };
        const bool Inactive = Press(Old) == Before;
        const bool Active = Press(New) != Before;
        const FString Label = FString::Printf(TEXT("KK-04 %s %s -> %s"), *Name.ToString(), *Old.ToString(), *New.ToString());
        if (Name == TEXT("PauseMenu") && Pawn->bPauseMenu) { Tap(New); }
        if (bVolume && Pawn->bPauseMenu) { Tap(EKeys::Escape); }
        Expect(Inactive && Active && !Pawn->bFreeLook && !PC->IsPaused(), *Label);
    };
    int32 Tested = 0;
    for (const FInputActionKeyMapping& Original : Settings->GetActionMappings())
    {
        if (Candidates.IsEmpty()) { break; }
        auto Changed = Original;
        Changed.Key = Candidates.Pop();
        Input->RemoveActionMapping(Original);
        Input->AddActionMapping(Changed);
        Input->ForceRebuildingKeyMaps(false);
        Verify(Original.ActionName, Original.Key, Changed.Key, false);
        Input->RemoveActionMapping(Changed);
        Input->AddActionMapping(Original);
        Input->ForceRebuildingKeyMaps(false);
        ++Tested;
    }
    for (const FInputAxisKeyMapping& Original : Settings->GetAxisMappings())
    {
        if (Candidates.IsEmpty()) { break; }
        auto Changed = Original;
        const bool bAnalog = Original.Key.IsAxis1D();
        Changed.Key = bAnalog ? (Original.Key == EKeys::MouseX ? EKeys::MouseY : EKeys::MouseX) : Candidates.Pop();
        Input->RemoveAxisMapping(Original);
        // Exchange the axes as a pair to prevent collisions with the other direction.
        if (bAnalog)
        {
            FInputAxisKeyMapping Other(Original.AxisName == TEXT("AimRight") ? TEXT("AimUp") : TEXT("AimRight"), Changed.Key, 1.f);
            Input->RemoveAxisMapping(Other);
            Other.Key = Original.Key;
            Input->AddAxisMapping(Other);
        }
        Input->AddAxisMapping(Changed);
        Input->ForceRebuildingKeyMaps(false);
        Verify(Original.AxisName, Original.Key, Changed.Key, bAnalog);
        Input->ForceRebuildingKeyMaps(true);
        ++Tested;
    }
    Expect(Tested == 20, TEXT("KK-04 mappings"));
    UE_LOG(LogTemp, Display, TEXT("TalonControls result %s"), bPassed ? TEXT("PASS") : TEXT("FAIL"));
}

FAutoConsoleCommandWithWorld CheckTalonControls(
    TEXT("IronTalon.CheckControls"), TEXT("Run input checks with -TalonInputTest."),
    FConsoleCommandWithWorldDelegate::CreateStatic(&TestTalonControls));
}
#endif
