#include "TalonPawn.h"

#if WITH_DEV_AUTOMATION_TESTS
#include "TalonBase.h"
#include "TalonLandscape.h"
#include "TalonVisual.h"
#include "Camera/CameraComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "ProceduralMeshComponent.h"

namespace
{
void CheckAirfield(UWorld* World)
{
    if (!World || !FParse::Param(FCommandLine::Get(), TEXT("TalonAirfieldTest"))) return;
    auto* PC = World->GetFirstPlayerController();
    auto* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    if (!Pawn || !Pawn->Camera || !Pawn->Visual) return;
    bool Passed = true;
    auto Check = [&](bool Valid, const TCHAR* Label)
    {
        UE_LOG(LogTemp, Display, TEXT("TalonAirfield %s %s"), Label, Valid ? TEXT("PASS") : TEXT("FAIL"));
        Passed &= Valid;
    };
    int32 Sections = 0, Faces = 0, RunwayFaces = 0, StructureFaces = 0;
    bool Sun = false, Sky = false, Fill = false;
    double Highest = 0, Lowest = 0;
    TArray<FVector> Samples;
    auto Sample = [&](double X, double Y, double Heading)
    {
        const FVector Right = FRotator(0, Heading, 0).RotateVector(FVector::RightVector);
        for (double Offset : {-5.0, 0.0, 5.0})
        {
            Samples.Add(FVector(X,Y,0) + Right*Offset);
        }
    };
    for (int Y=-150; Y<-30; Y+=2) Sample(130,Y,90);
    for (int I=0; I<=24; ++I)
    {
        const double Angle = I * UE_HALF_PI / 24;
        Sample(160-30*FMath::Cos(Angle), -30+30*FMath::Sin(Angle), 90-I*3.75);
    }
    for (int X=160; X<=3400; X+=10) Sample(X,0,0);
    TBitArray<> Covered(false,Samples.Num());
    for (TActorIterator<AActor> It(World); It; ++It)
    {
        if (*It == Pawn) continue;
        if (auto* Light = It->FindComponentByClass<UDirectionalLightComponent>())
            Sun |= Light->IsRegistered() && Light->IsVisible() && Light->Intensity > 0;
        if (auto* Light = It->FindComponentByClass<USkyLightComponent>())
            Fill |= Light->IsRegistered() && Light->IsVisible() && Light->Intensity > 0;
        if (auto* Atmosphere = It->FindComponentByClass<USkyAtmosphereComponent>())
            Sky |= Atmosphere->IsRegistered() && Atmosphere->IsVisible();
        TInlineComponentArray<UProceduralMeshComponent*> Meshes(*It);
        for (auto* Component : Meshes)
        {
            if (!Component->IsRegistered() || !Component->IsVisible()) continue;
            const bool Runway = Component->GetName().Contains(TEXT("Runway09_27"));
            const bool Building = Component->GetName().Contains(TEXT("FlightLineStructures"));
            const FTransform Transform = Component->GetComponentTransform();
            for (int32 Slot=0; Slot<Component->GetNumSections(); ++Slot)
            {
                const auto* Section = Component->GetProcMeshSection(Slot);
                if (!Section || !Section->bSectionVisible || !Component->GetMaterial(Slot)) continue;
                ++Sections;
                const auto& Vertices = Section->ProcVertexBuffer;
                const auto& T = Section->ProcIndexBuffer;
                Faces += T.Num()/3;
                if (Building) StructureFaces += T.Num()/3;
                auto Point = [&](int32 Index) { return Transform.TransformPosition(Vertices[Index].Position) / 100.; };
                if (!Runway)
                {
                    if (!Building)
                    {
                        for (const auto& Vertex : Vertices)
                        {
                            const double Z = Transform.TransformPosition(Vertex.Position).Z / 100.;
                            Highest = FMath::Max(Highest, Z);
                            Lowest = FMath::Min(Lowest, Z);
                        }
                    }
                    continue;
                }
                RunwayFaces += T.Num()/3;
                // Project each asphalt/concrete triangle onto the horizontal test plane.
                for (int32 K=0; K+2<T.Num(); K+=3)
                {
                    FVector A = Point(T[K]), B = Point(T[K+1]), C = Point(T[K+2]);
                    if (FMath::Max3(FMath::Abs(A.Z), FMath::Abs(B.Z), FMath::Abs(C.Z)) > .1) continue;
                    A.Z = B.Z = C.Z = 0;
                    const double Area = FVector::CrossProduct(B-A,C-A).Z;
                    if (FMath::IsNearlyZero(Area)) continue;
                    for (int32 J=0; J<Samples.Num(); ++J)
                    {
                        if (Covered[J]) continue;
                        const FVector& P = Samples[J];
                        const double U = FVector::CrossProduct(B-P,C-P).Z / Area;
                        const double V = FVector::CrossProduct(C-P,A-P).Z / Area;
                        Covered[J] = FMath::Min3(U, V, 1.0-U-V) >= -1.e-6;
                    }
                }
            }
        }
    }
    UE_LOG(LogTemp, Display, TEXT("TalonAirfield sections=%d faces=%d pavement=%d structures=%d min=%.2f max=%.2f"),
           Sections,Faces,RunwayFaces,StructureFaces,Lowest,Highest);
    Check(Sun && Sky && Fill,TEXT("DY-01 lighting"));
    Check(RunwayFaces > 0 && StructureFaces > 0, TEXT("DY-01 base mesh"));
    int32 Clear = 0;
    for (int32 I=0; I<Samples.Num(); ++I)
    {
        const auto& P = Samples[I];
        if (Covered[I] && FMath::IsNearlyZero(TalonLandscape::Elevation(P.X,P.Y))
            && !TalonBase::Obstacle(P.X,P.Y,0)) ++Clear;
    }
    UE_LOG(LogTemp, Display, TEXT("TalonAirfield taxi wing samples %d/%d"), Clear,Samples.Num());
    Check(Clear == Samples.Num(), TEXT("DY-01 taxi turn runway"));
    Check(TalonBase::Obstacle(149,-158,0) && TalonBase::Obstacle(415,-137,0) &&
          !TalonBase::Obstacle(415,-137,40), TEXT("DY-01 hangar tower"));
    Check(Highest > 100 && Lowest < 0 && TalonLandscape::Elevation(0,6000)<0,
          TEXT("DY-01 mountains coast"));
    Pawn->ResetAircraft();
    Check(Pawn->GetActorLocation().Equals(FVector(13000,-15000,0),1.) &&
          Pawn->GetActorForwardVector().Equals(FVector::RightVector,.001), TEXT("DY-01 spawn"));
    for (bool Cockpit : {false,true})
    {
        Pawn->bCockpit = Cockpit;
        bool ClearView = true;
        auto View = [&](double X, double Y, double Heading)
        {
            Pawn->Flight.X = X;
            Pawn->Flight.Y = Y;
            Pawn->Flight.Heading = Heading;
            Pawn->AdvanceFlight(0);
            Pawn->Tick(0);
            const FVector Eye = Pawn->Camera->GetComponentLocation() / 100;
            const FVector Sight = Pawn->Camera->GetForwardVector();
            const FVector Target = FVector(X,Y,0) + FRotator(0,Heading,0).Vector()*120;
            ClearView &= FVector::DotProduct(Sight,(Target-Eye).GetSafeNormal()) > .95 && Eye.Z > 1 &&
                !TalonBase::Obstacle(Eye.X,Eye.Y,Eye.Z);
        };
        for (int Y=-150; Y<=-30; Y+=5) View(130,Y,90);
        View(160,0,0);
        View(2200,0,0);
        Check(ClearView, Cockpit ? TEXT("AS-02 cockpit geometry") : TEXT("AS-02 chase geometry"));
    }
    UE_LOG(LogTemp, Display, TEXT("TalonAirfield result %s"), Passed ? TEXT("PASS") : TEXT("FAIL"));
}

FAutoConsoleCommandWithWorld AirfieldCheck(TEXT("IronTalon.CheckAirfield"), TEXT("Check airfield geometry"),
    FConsoleCommandWithWorldDelegate::CreateStatic(&CheckAirfield));
}
#endif
