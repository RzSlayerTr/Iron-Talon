#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "TalonHUD.generated.h"

class ATalonPawn;

UCLASS()
class IRONTALON_API ATalonHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void DrawHUD() override;

    // Ground datum is the wheel contact plane. Distances in Flight are SI.
    static FVector2D Readouts(const ATalonPawn& Aircraft);

private:
    void Label(const FString& Value, float X, float Y, float Size, FLinearColor Color, float Anchor = 0.5f);
    void Stroke(FVector2D From, FVector2D To);
    void Ring(FVector2D Center, float Radius);
    void DrawGuidance(const ATalonPawn& Aircraft, FVector2D Center);
    void DrawGuide(float Left, float Top);
    float Unit = 1.f;
};
