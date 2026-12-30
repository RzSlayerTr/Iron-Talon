#include "TalonGameMode.h"
#include "TalonBase.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "HAL/FileManager.h"
#include "Engine/GameViewportClient.h"
#include "UnrealClient.h"
#include "TimerManager.h"
#include "GameFramework/PlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TalonLandscape.h"
#include "TalonPawn.h"
#include "TalonHUD.h"

ATalonGameMode::ATalonGameMode()
{
    HUDClass = ATalonHUD::StaticClass();
    DefaultPawnClass = ATalonPawn::StaticClass();
}

void ATalonGameMode::StartPlay()
{
    const TCHAR* Args = FCommandLine::Get();
    if (!FParse::Param(Args,TEXT("TalonInputTest")) &&
        !FParse::Param(Args,TEXT("TalonFlightTest")) &&
        !FParse::Param(Args,TEXT("TalonModelTest")))
    {
        TalonLandscape::Create(GetWorld());
        TalonBase::Build(GetWorld());
    }
    Super::StartPlay();
#if WITH_DEV_AUTOMATION_TESTS
    if (FParse::Param(Args, TEXT("TalonCapture")))
    {
        auto* PC = GetWorld()->GetFirstPlayerController();
        auto* Pilot = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
        if (!Pilot || !GEngine->GameViewport) return;
        Pilot->bFlightActive = false;
        FTimerHandle Photos;
        const FString Dir = FPaths::ConvertRelativePathToFull(FPaths::ProjectSavedDir() / TEXT("QA"));
        IFileManager::Get().MakeDirectory(*Dir, true);
        GetWorldTimerManager().SetTimer(Photos, FTimerDelegate::CreateWeakLambda(this,[Pilot,Dir,Index=0]() mutable
        {
            if (FScreenshotRequest::IsScreenshotRequested()) return;
            static const TCHAR* Names[] = {TEXT("Hangar"),TEXT("Taxi"),TEXT("Runway"),TEXT("Cockpit"),TEXT("Coast"),TEXT("Approach")};
            static const TCHAR* SafetyNames[] = {TEXT("FinalCockpit"),TEXT("CriticalSmoke"),TEXT("RestartClear")};
            const bool Safety = FParse::Param(FCommandLine::Get(),TEXT("TalonSafetyCapture"));
            if (Index >= (Safety ? 6 : 12))
            {
                FPlatformMisc::RequestExit(false);
                return;
            }
            const int Shot = Index / 2;
            if (Index % 2 == 0)
            {
                if (Safety)
                {
                    if (Shot == 2) Pilot->ResetAircraft();
                    else
                    {
                        Pilot->bCockpit = Shot == 0;
                        Pilot->Flight.X = Shot == 0 ? -1480 : 720;
                        Pilot->Flight.Y = 0;
                        Pilot->Flight.Z = Shot == 0 ? 81 : .01;
                        Pilot->Flight.Grounded = false;
                        Pilot->Flight.Heading = 0;
                        Pilot->Flight.Path = Shot == 0 ? -3 : -10;
                        Pilot->Flight.Speed = 92;
                        Pilot->bEngineOn = Shot == 0;
                        Pilot->AdvanceFlight(1.f/120);
                    }
                    Pilot->Tick(0);
                    ++Index;
                    return;
                }
                // Fixed camera route for visual comparison, never applied to a normal session.
                const FVector Metres[] = {{130,-150,0},{130,-62,0},{148,0,0},{360,0,0},{-580,-720,520},{-1480,0,81}};
                const FRotator Poses[] = {{0,90,0},{0,90,0},{0,0,0},{0,0,0},{-9,28,12},{-3,0,0}};
                const FVector At=Metres[Shot];
                Pilot->SetActorLocationAndRotation(At*100,Poses[Shot]);
                Pilot->Flight.X=At.X; Pilot->Flight.Y=At.Y; Pilot->Flight.Z=At.Z;
                Pilot->Flight.Heading=Poses[Shot].Yaw;
                Pilot->Flight.Grounded=At.Z<1;
                Pilot->Flight.Speed=At.Z>0 ? 92 : 0;
                Pilot->bEngineOn=Shot!=0;
                Pilot->bCockpit=Shot==3;
                Pilot->Tick(0);
            }
            else
            {
                const TCHAR* Label = Safety ? SafetyNames[Shot] : Names[Shot];
                if (Safety)
                {
                    TInlineComponentArray<UStaticMeshComponent*> Parts(Pilot);
                    UE_LOG(LogTemp, Display, TEXT("TalonCapture %s crash=%d smoke=%d cockpit=%d"),
                        Label, int(Pilot->Flight.Crashed),Parts.Num(),int(Pilot->bCockpit));
                }
                FScreenshotRequest::RequestScreenshot(Dir / (FString(Label)+TEXT(".png")),true,false);
                UE_LOG(LogTemp, Display, TEXT("TalonCapture %s frame %.2f ms"), Label,FApp::GetDeltaTime()*1000.);
            }
            ++Index;
        }), 1.8f, true, 4.f);
    }
#endif
}
