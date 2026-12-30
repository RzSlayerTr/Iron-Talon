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

UCLASS()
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
    void UpdateSmoke(float Seconds);
    void UpdateCamera();
    void StartLook();
    void StopLook();
    void ToggleCamera();
    void ToggleEngine();
    void ToggleGear();
    void ToggleHelp();
};
