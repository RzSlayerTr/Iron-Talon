#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "TalonVisual.generated.h"

class UProceduralMeshComponent;
class UStaticMeshComponent;

UCLASS()
class IRONTALON_API UTalonVisual : public USceneComponent
{
    GENERATED_BODY()

public:
    bool LoadAircraft();
    void Pose(double RollInput, double PitchInput, double YawInput, bool Gear,
              bool Cockpit, double Speed, float DeltaTime);

    FVector Pilot = FVector::ZeroVector;
    int32 PartCount = 0;
    int32 TriangleCount = 0;

private:
    bool LoadLegacyAircraft();

    UPROPERTY(Transient)
    TObjectPtr<UStaticMeshComponent> ImportedAircraft;

    UPROPERTY(Transient)
    TObjectPtr<UStaticMeshComponent> GearDownMesh;

    UPROPERTY(Transient)
    TObjectPtr<UStaticMeshComponent> GearUpMesh;

    UPROPERTY(Transient)
    TMap<FName, TObjectPtr<UProceduralMeshComponent>> Parts;

    double WheelTravel = 0;
    double Retraction = 0;
};
