#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "FlightModel.h"
#include "TalonSound.h"
#include "TalonPawn.generated.h"

class UCameraComponent;
class UTalonVisual;
class UStaticMeshComponent;
class UAudioComponent;
class USoundWaveProcedural;

UCLASS(config=Input)
class IRONTALON_API ATalonPawn : public APawn
{
    GENERATED_BODY()

public:
    ATalonPawn();
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* Input) override;
    void ResetAircraft();
    Talon::Flight Flight;
    void AdvanceFlight(float DeltaSeconds);
    double Accumulator = 0;
    bool bFlightActive = false;

    UPROPERTY(VisibleAnywhere, Category="View")
    TObjectPtr<UCameraComponent> Camera;

    UPROPERTY(VisibleAnywhere, Category="Aircraft")
    TObjectPtr<UTalonVisual> Visual;

    float Throttle = 0.0f;
    float YawInput = 0.0f;
    float BrakeInput = 0.0f;
    float PitchKeyboard = 0.0f;
    float RollKeyboard = 0.0f;
    UPROPERTY(Config, EditAnywhere, Category="Controls", meta=(ClampMin="0.0001", ClampMax="0.1"))
    float MouseSensitivity = 0.005f;
    UPROPERTY(Config, EditAnywhere, Category="Controls")
    bool bInvertMouseYaw = false;
    UPROPERTY(Config, EditAnywhere, Category="Controls")
    bool bInvertMousePitch = false;
    UPROPERTY(Config, EditAnywhere, Category="Controls", meta=(ClampMin="1.0", ClampMax="3.0"))
    float MouseResponseExponent = 1.35f;
    UPROPERTY(Config, EditAnywhere, Category="Controls", meta=(ClampMin="0.01", ClampMax="1.0"))
    float ThrottleStep = 0.05f;
    bool bEngineOn = false;
    bool bGearDown = true;
    bool bShowHelp = false;
    bool bFreeLook = false;
    bool bCockpit = false;
    bool bPauseMenu = false;
    int32 AudioLevel = 7;

    // Normalized control target, then camera-only displacement in degrees.
    FVector2D AimInput = FVector2D::ZeroVector;
    FVector2D LookOffset = FVector2D::ZeroVector;

private:
    UPROPERTY(Transient)
    TObjectPtr<UAudioComponent> JetAudio;
    UPROPERTY(Transient)
    TObjectPtr<USoundWaveProcedural> JetWave;
    FTalonSound Sound;
    void UpdateSound();
    void TogglePauseMenu();
    void Louder();
    void Quieter();
    UPROPERTY(Transient)
    TArray<TObjectPtr<UStaticMeshComponent>> Smoke;
    float SmokeTime = 0;
    FVector ChaseCameraPosition = FVector::ZeroVector;
    bool bChaseCameraInitialized = false;
    void UpdateSmoke(float Seconds);
    void UpdateCamera();
    void StartLook();
    void StopLook();
    void ToggleCamera();
    void ToggleEngine();
    void ThrottleUp();
    void ThrottleDown();
    void ToggleGear();
    void ToggleHelp();
};
