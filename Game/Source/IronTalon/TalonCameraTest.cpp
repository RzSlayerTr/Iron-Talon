#include "TalonPawn.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "Camera/CameraComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "TalonLandscape.h"

namespace
{
void TestTalonCamera(UWorld* World)
{
    APlayerController* PC = World ? World->GetFirstPlayerController() : nullptr;
    ATalonPawn* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    if (!Pawn || !Pawn->Camera || !FParse::Param(FCommandLine::Get(), TEXT("TalonInputTest")))
    {
        UE_LOG(LogTemp, Error, TEXT("TalonCamera missing pawn or -TalonInputTest"));
        return;
    }
    Pawn->bFlightActive = false;
    Pawn->bCockpit = false;
    Pawn->bFreeLook = false;
    Pawn->LookOffset = FVector2D::ZeroVector;
    const FVector Location(14800, 0, TalonLandscape::Elevation(148, 0) * 100.0);
    const FRotator Attitudes[] = {{0,0,0}, {20,0,0}, {0,0,90}, {-20,0,0}, {0,0,180}};
    bool Passed = true;
    for (const FRotator& Attitude : Attitudes)
    {
        Pawn->SetActorLocationAndRotation(Location, Attitude);
        const FTransform Aircraft = Pawn->GetActorTransform();
        const Talon::Flight Before = Pawn->Flight;
        for (int Frame = 0; Frame < 30; ++Frame) Pawn->Tick(1.f / 60.f);
        const FVector Eye = Pawn->Camera->GetComponentLocation();
        const double Ground = TalonLandscape::Elevation(Eye.X / 100.0, Eye.Y / 100.0) * 100.0;
        const bool Ok = Eye.Z >= Ground + 119.0 && Pawn->GetActorTransform().Equals(Aircraft)
            && Pawn->Flight.X == Before.X && Pawn->Flight.Y == Before.Y && Pawn->Flight.Z == Before.Z;
        UE_LOG(LogTemp, Display, TEXT("TalonCamera pitch=%.0f roll=%.0f clearance=%.2f %s"),
            Attitude.Pitch, Attitude.Roll, Eye.Z - Ground, Ok ? TEXT("PASS") : TEXT("FAIL"));
        Passed &= Ok;
    }
    UE_LOG(LogTemp, Display, TEXT("TalonCamera result %s"), Passed ? TEXT("PASS") : TEXT("FAIL"));
}

FAutoConsoleCommandWithWorld CheckTalonCamera(TEXT("IronTalon.CheckCamera"),
    TEXT("Check chase camera terrain clearance with -TalonInputTest."),
    FConsoleCommandWithWorldDelegate::CreateStatic(&TestTalonCamera));
}
#endif
