#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TalonGameMode.generated.h"

UCLASS()
class IRONTALON_API ATalonGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ATalonGameMode();
    virtual void StartPlay() override;
};
