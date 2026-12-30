#include "TalonPawn.h"
#include "TalonVisual.h"
#include "TalonBase.h"
#include "TalonLandscape.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "GameFramework/PlayerController.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

ATalonPawn::ATalonPawn()
{
    PrimaryActorTick.bCanEverTick = true;
    SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Airframe")));
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(RootComponent);
    Camera->SetFieldOfView(78.f);
    Visual = CreateDefaultSubobject<UTalonVisual>(TEXT("F16"));
    Visual->SetupAttachment(RootComponent);
    UpdateCamera();
}

void ATalonPawn::BeginPlay()
{
    Super::BeginPlay();
    // Input fixture applies synthetic attitudes and must stay still.
    bFlightActive = !FParse::Param(FCommandLine::Get(), TEXT("TalonInputTest"));
    if (bFlightActive && !FParse::Param(FCommandLine::Get(), TEXT("TalonFlightTest")))
    {
        if (!Visual->LoadAircraft())
        {
            UE_LOG(LogTemp, Error, TEXT("F16 mesh load failed"));
        }
    }
    ResetAircraft();
}

void ATalonPawn::AdvanceFlight(float DeltaSeconds)
{
    constexpr double Step = 1.0 / 120.0;
    Accumulator += FMath::Clamp(double(DeltaSeconds), 0.0, 0.25);
    const auto MouseCommand = [this](double Value)
    {
        return FMath::Sign(Value) * FMath::Pow(FMath::Abs(Value), FMath::Clamp(double(MouseResponseExponent), 1.0, 3.0));
    };
    const Talon::Controls Command{Throttle, FMath::IsNearlyZero(RollKeyboard) ? MouseCommand(AimInput.X) : RollKeyboard,
        FMath::IsNearlyZero(PitchKeyboard) ? MouseCommand(AimInput.Y) : PitchKeyboard, YawInput, BrakeInput, bEngineOn, bGearDown};
    while (Accumulator >= Step)
    {
        const double Surface = TalonLandscape::Elevation(Flight.X, Flight.Y);
        Flight.Step(Step, Command, Surface);
        if (!Flight.Crashed && TalonBase::Obstacle(Flight.X, Flight.Y, Flight.Z))
        {
            Flight.Crashed = true;
            Flight.Speed = Flight.Thrust = 0;
        }
        Accumulator -= Step;
    }
    const FQuat Orientation = Flight.AirStateValid ? FQuat(Flight.Qx, Flight.Qy, Flight.Qz, Flight.Qw)
        : FRotator(Flight.Pitch, Flight.Heading, Flight.Roll).Quaternion();
    SetActorLocationAndRotation(FVector(Flight.X, Flight.Y, Flight.Z) * 100.0, Orientation);
}

void ATalonPawn::SetupPlayerInputComponent(UInputComponent* Input)
{
    Super::SetupPlayerInputComponent(Input);
    Input->BindAxis(TEXT("Yaw"));
    Input->BindAxis(TEXT("Brake"));
    Input->BindAxis(TEXT("AimRight"));
    Input->BindAxis(TEXT("AimUp"));
    Input->BindAxis(TEXT("PitchKeyboard"));
    Input->BindAxis(TEXT("RollKeyboard"));
    Input->BindAction(TEXT("FreeLook"), IE_Pressed, this, &ATalonPawn::StartLook);
    Input->BindAction(TEXT("FreeLook"), IE_Released, this, &ATalonPawn::StopLook);
    Input->BindAction(TEXT("ChangeCamera"), IE_Pressed, this, &ATalonPawn::ToggleCamera);
    Input->BindAction(TEXT("Engine"), IE_Pressed, this, &ATalonPawn::ToggleEngine);
    Input->BindAction(TEXT("ThrottleUp"), IE_Pressed, this, &ATalonPawn::ThrottleUp);
    Input->BindAction(TEXT("ThrottleDown"), IE_Pressed, this, &ATalonPawn::ThrottleDown);
    Input->BindAction(TEXT("Gear"), IE_Pressed, this, &ATalonPawn::ToggleGear);
    Input->BindAction(TEXT("Restart"), IE_Pressed, this, &ATalonPawn::ResetAircraft);
    Input->BindAction(TEXT("Help"), IE_Pressed, this, &ATalonPawn::ToggleHelp);
    Input->BindAction(TEXT("PauseMenu"), IE_Pressed, this, &ATalonPawn::TogglePauseMenu).bExecuteWhenPaused = true;
    Input->BindAction(TEXT("VolumeDown"), IE_Pressed, this, &ATalonPawn::Quieter).bExecuteWhenPaused = true;
    Input->BindAction(TEXT("VolumeUp"), IE_Pressed, this, &ATalonPawn::Louder).bExecuteWhenPaused = true;
}

void ATalonPawn::TogglePauseMenu()
{
    auto* PC = Cast<APlayerController>(GetController());
    if (!PC) return;
    PC->SetPause(!bPauseMenu);
    bPauseMenu = PC->IsPaused();
    if (JetAudio) JetAudio->SetPaused(bPauseMenu);
}

void ATalonPawn::Louder()
{
    if (bPauseMenu) AudioLevel = FMath::Min(10, AudioLevel + 1);
}

void ATalonPawn::Quieter()
{
    if (bPauseMenu) AudioLevel = FMath::Max(0, AudioLevel - 1);
}

void ATalonPawn::UpdateSound()
{
    if (!JetAudio)
    {
        if (!GetWorld()->AllowAudioPlayback()) return;
        JetWave = NewObject<USoundWaveProcedural>(this);
        JetWave->SetSampleRate(FTalonSound::SampleRate);
        JetWave->NumChannels = 1;
        JetWave->Duration = INDEFINITELY_LOOPING_DURATION;
        JetWave->bLooping = false;
        JetAudio = NewObject<UAudioComponent>(this);
        JetAudio->bAutoActivate = false;
        JetAudio->bAllowSpatialization = false;
        JetAudio->SetSound(JetWave);
        JetAudio->RegisterComponent();
    }
    JetAudio->SetVolumeMultiplier(AudioLevel * .1f);
    // Keep a short lookahead so render frame times do not modulate the pitch.
    if (JetWave->GetAvailableAudioByteCount() < 4096)
    {
        TArray<int16> Buffer;
        Buffer.SetNumUninitialized(2048);
        Sound.Generate(Buffer, Flight.Speed, Throttle, bEngineOn && !Flight.Crashed &&
            Flight.Damage != Talon::Impact::Heavy, bCockpit);
        JetWave->QueueAudio(reinterpret_cast<const uint8*>(Buffer.GetData()), Buffer.Num() * sizeof(int16));
    }
    if (!JetAudio->IsPlaying()) JetAudio->Play();
}

void ATalonPawn::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (bPauseMenu) return;
    if (!InputComponent || !IsLocallyControlled())
    {
        return;
    }

    YawInput = InputComponent->GetAxisValue(TEXT("Yaw"));
    BrakeInput = InputComponent->GetAxisValue(TEXT("Brake"));
    PitchKeyboard = InputComponent->GetAxisValue(TEXT("PitchKeyboard"));
    RollKeyboard = InputComponent->GetAxisValue(TEXT("RollKeyboard"));

    const FVector2D Mouse(InputComponent->GetAxisValue(TEXT("AimRight")),
                          InputComponent->GetAxisValue(TEXT("AimUp")));
    // Axis values are relative mouse deltas. They are consumed only in this frame.
    if (bFreeLook)
    {
        LookOffset += Mouse * 0.2;
        LookOffset.X = FMath::Clamp(LookOffset.X, -150.0, 150.0);
        LookOffset.Y = FMath::Clamp(LookOffset.Y, -80.0, 80.0);
    }
    else
    {
        const double Sensitivity = FMath::Clamp(double(MouseSensitivity), 0.0001, 0.1);
        AimInput += FVector2D(Mouse.X * (bInvertMouseYaw ? -1.0 : 1.0), Mouse.Y * (bInvertMousePitch ? -1.0 : 1.0)) * Sensitivity;
        AimInput = AimInput.GetClampedToMaxSize(1.0);
    }
    if (bFlightActive)
    {
        const double OldHeading = Flight.Heading;
        AdvanceFlight(DeltaSeconds);
        Visual->Pose(AimInput.X, AimInput.Y, YawInput, bGearDown, bCockpit, Flight.Speed, DeltaSeconds);
        // Consume the horizontal error as the jet actually reaches the requested heading.
        if (!Flight.Grounded && !bFreeLook && FMath::IsNearlyZero(YawInput) && FMath::IsNearlyZero(RollKeyboard))
        {
            const double Turn = FMath::FindDeltaAngleDegrees(OldHeading, Flight.Heading);
            const double Error = AimInput.X;
            AimInput.X -= FMath::Clamp(Turn / 45.0, FMath::Min(0., Error), FMath::Max(0., Error));
        }
    }
    UpdateSmoke(DeltaSeconds);
    UpdateSound();
    UpdateCamera();
}

void ATalonPawn::UpdateSmoke(float Seconds)
{
    if (!Flight.Crashed) return;
    if (Smoke.IsEmpty())
    {
        auto* Shape = LoadObject<UStaticMesh>(nullptr,TEXT("/Engine/BasicShapes/Sphere.Sphere"));
        auto* Surface = LoadObject<UMaterialInterface>(nullptr,TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
        if (!Shape || !Surface) return;
        bCockpit = false;
        for (int32 I = 0; I < 18; ++I)
        {
            auto* Puff = NewObject<UStaticMeshComponent>(this);
            Puff->SetCollisionEnabled(ECollisionEnabled::NoCollision);
            Puff->SetCanEverAffectNavigation(false);
            Puff->SetCastShadow(false);
            Puff->SetStaticMesh(Shape);
            auto* Tint = UMaterialInstanceDynamic::Create(Surface, Puff);
            const float Shade = .024f + .009f * (I%5);
            Tint->SetVectorParameterValue(TEXT("Color"), FLinearColor(Shade, Shade, Shade*1.12f));
            Puff->SetMaterial(0, Tint);
            Puff->RegisterComponent();
            Smoke.Add(Puff);
        }
    }
    SmokeTime = FMath::Fmod(SmokeTime + Seconds, 5.f);
    // The rising column stays vertical even if the aircraft stops on a wing.
    for (int32 I = 0; I < Smoke.Num(); ++I)
    {
        const float T = FMath::Frac(SmokeTime / 5.f + float(I) / Smoke.Num());
        const float Width = (1.3f + 6.f*T) * FMath::Clamp((1.f-T)*4.f,0.f,1.f);
        const FVector Drift(1.6*T*T + T*FMath::Sin(I*2.4f), 3*T*T + T*FMath::Cos(I*2.4f), 2.1+14*T);
        Smoke[I]->SetWorldLocation(GetActorLocation() + Drift*100);
        Smoke[I]->SetWorldScale3D(FVector(Width, Width*.92, Width*1.18));
    }
}

void ATalonPawn::StartLook()
{
    bFreeLook = true;
}

void ATalonPawn::StopLook()
{
    bFreeLook = false;
    LookOffset = FVector2D::ZeroVector;
    UpdateCamera();
}

void ATalonPawn::ToggleCamera()
{
    bCockpit = !bCockpit;
    UpdateCamera();
}

void ATalonPawn::UpdateCamera()
{
    const FRotator View(LookOffset.Y, LookOffset.X, 0);
    const FVector Eye = bCockpit ? Visual->Pilot : FVector(-1980,0,565);
    const FRotator Sight = bCockpit ? View : View + FRotator(-9,0,0);
    UWorld* World = GetWorld();
    if (bCockpit || !World || !Camera->IsRegistered())
    {
        bChaseCameraInitialized = false;
        Camera->SetRelativeLocationAndRotation(bCockpit ? Eye : View.RotateVector(Eye), Sight);
    }
    else
    {
        // The old aircraft-relative offset rotates below the ground during rotation
        // and bank. Constrain the camera in world space without moving the aircraft.
        const FVector Anchor = GetActorLocation() + FVector(0, 0, 250);
        FVector Desired = GetActorTransform().TransformPosition(View.RotateVector(Eye));
        const auto AboveTerrain = [](FVector& Point)
        {
            const double Ground = TalonLandscape::Elevation(Point.X / 100.0, Point.Y / 100.0) * 100.0;
            Point.Z = FMath::Max(Point.Z, Ground + 120.0);
        };
        AboveTerrain(Desired);
        FHitResult Hit;
        FCollisionQueryParams Params(SCENE_QUERY_STAT(TalonCamera), false, this);
        if (World->SweepSingleByChannel(Hit, Anchor, Desired, FQuat::Identity,
                ECC_Camera, FCollisionShape::MakeSphere(30.f), Params))
        {
            Desired = Hit.Location;
            AboveTerrain(Desired);
        }
        if (!bChaseCameraInitialized)
        {
            ChaseCameraPosition = Desired;
            bChaseCameraInitialized = true;
        }
        else
        {
            ChaseCameraPosition = FMath::VInterpTo(ChaseCameraPosition, Desired,
                World->GetDeltaSeconds(), 8.f);
            // Clamp after interpolation too, including when terrain rises suddenly.
            AboveTerrain(ChaseCameraPosition);
        }
        // The interpolated position can cross an obstruction even when the
        // desired endpoint is clear, so collision-test the actual camera too.
        if (World->SweepSingleByChannel(Hit, Anchor, ChaseCameraPosition, FQuat::Identity,
                ECC_Camera, FCollisionShape::MakeSphere(30.f), Params))
        {
            ChaseCameraPosition = Hit.Location;
            AboveTerrain(ChaseCameraPosition);
        }
        Camera->SetWorldLocation(ChaseCameraPosition);
        Camera->SetRelativeRotation(Sight);
    }
    if (Visual->PartCount > 0)
    {
        Visual->Pose(AimInput.X, AimInput.Y, YawInput, bGearDown, bCockpit, Flight.Speed, 0.f);
    }
}

void ATalonPawn::ToggleEngine()
{
    bEngineOn = !bEngineOn;
}

void ATalonPawn::ThrottleUp()
{
    if (!bPauseMenu) Throttle = FMath::Clamp(Throttle + FMath::Clamp(ThrottleStep, 0.01f, 1.f), 0.f, 1.f);
}

void ATalonPawn::ThrottleDown()
{
    if (!bPauseMenu) Throttle = FMath::Clamp(Throttle - FMath::Clamp(ThrottleStep, 0.01f, 1.f), 0.f, 1.f);
}

void ATalonPawn::ToggleGear()
{
    if (!bFlightActive || !Flight.Grounded)
    {
        bGearDown = !bGearDown;
    }
}

void ATalonPawn::ToggleHelp()
{
    bShowHelp = !bShowHelp;
}

void ATalonPawn::ResetAircraft()
{
    for (UStaticMeshComponent* Puff : Smoke) Puff->DestroyComponent();
    Smoke.Reset();
    SmokeTime = 0;
    Flight = Talon::Flight{};
    Flight.Experimental = FParse::Param(FCommandLine::Get(), TEXT("TalonExperimentalFlight"));
    Accumulator = 0;
    if (bFlightActive)
    {
        const TCHAR* Args = FCommandLine::Get();
        if (!FParse::Param(Args, TEXT("TalonModelTest")) && !FParse::Param(Args, TEXT("TalonFlightTest")))
        {
            Flight.X = 130;
            Flight.Y = -150;
            Flight.Heading = 90;
        }
        SetActorLocationAndRotation(FVector(Flight.X,Flight.Y,Flight.Z)*100.0, FRotator(0, Flight.Heading, 0));
    }
    Throttle = 0.0f;
    BrakeInput = 0.0f;
    YawInput = 0.0f;
    bEngineOn = false;
    bGearDown = true;
    AimInput = FVector2D::ZeroVector;
    // A restart must not release a held free-look binding.
    LookOffset = FVector2D::ZeroVector;
    UpdateCamera();
}
