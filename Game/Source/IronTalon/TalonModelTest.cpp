#include "TalonPawn.h"

#if 0 // Preserved legacy procedural model checks.

#include "TalonHUD.h"
#include "TalonVisual.h"
#include "Camera/CameraComponent.h"
#include "Components/InputComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerInput.h"
#include "InputKeyEventArgs.h"
#include "HAL/IConsoleManager.h"
#include "ProceduralMeshComponent.h"

namespace
{
void CheckModel(UWorld* World)
{
    if (!World || !FParse::Param(FCommandLine::Get(), TEXT("TalonModelTest"))) return;
    APlayerController* PC = World->GetFirstPlayerController();
    ATalonPawn* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    if (!Pawn || !PC->PlayerInput || !Pawn->Visual) return;
    UTalonVisual* Jet = Pawn->Visual;
    bool Ok = true;
    auto Assert = [&](bool Value, const TCHAR* Name)
    {
        UE_LOG(LogTemp, Display, TEXT("TalonModel %s %s"), Name, Value ? TEXT("PASS") : TEXT("FAIL"));
        Ok &= Value;
    };
    TInlineComponentArray<UProceduralMeshComponent*> Pieces(Pawn);
    auto Find = [&](const TCHAR* Fragment) -> UProceduralMeshComponent*
    {
        for (auto* Part : Pieces)
            if (Part->GetName().Contains(Fragment)) return Part;
        return nullptr;
    };
    auto* Gear = Find(TEXT("Gear_N"));
    auto* Tail = Find(TEXT("Tail_L"));
    auto* Wheel = Find(TEXT("Wheel_N"));
    auto* Glass = Find(TEXT("Glass"));
    // Camera/frustum and other helpers are not part of the airframe envelope.
    FBox Bounds(ForceInit), WorldBounds(ForceInit);
    const FTransform JetTransform = Jet->GetComponentTransform();
    int32 Faces = 0, InvalidFaces = 0;
    for (auto* Piece : Pieces)
    {
        const FTransform ToWorld = Piece->GetComponentTransform();
        for (int32 Section = 0; Section < Piece->GetNumSections(); ++Section)
        {
            const FProcMeshSection* Mesh = Piece->GetProcMeshSection(Section);
            if (!Mesh) continue;
            const auto& V = Mesh->ProcVertexBuffer;
            const auto& I = Mesh->ProcIndexBuffer;
            for (const auto& Vertex : V)
            {
                const FVector WorldVertex = ToWorld.TransformPosition(Vertex.Position);
                WorldBounds += WorldVertex;
                Bounds += JetTransform.InverseTransformPosition(WorldVertex);
            }
            for (int32 Index = 0; Index + 2 < I.Num(); Index += 3)
            {
                const auto& A = V[I[Index]];
                const auto& B = V[I[Index+1]];
                const auto& C = V[I[Index+2]];
                // The Y reflection makes UE's front normal (C-A) x (B-A).
                const FVector Face = FVector::CrossProduct(C.Position - A.Position, B.Position - A.Position);
                if (!(FVector::DotProduct(Face, A.Normal + B.Normal + C.Normal) > 0)) ++InvalidFaces;
                ++Faces;
            }
        }
    }
    Assert(Faces == 7776 && InvalidFaces == 0, TEXT("FM-01 winding and normals"));
    if (!Bounds.IsValid || !WorldBounds.IsValid) return;
    const FVector Span = Bounds.GetSize();
    UE_LOG(LogTemp, Display, TEXT("TalonModel extent %s world %s ground %.4f cm"),
        *Span.ToString(), *WorldBounds.GetSize().ToString(), Bounds.Min.Z);
    Assert(Jet->PartCount == 13 && Jet->TriangleCount == 7776 && Pieces.Num() == 13 &&
           Span.Equals(FVector(1517.0, 988.2, 502.85), 1.0) &&
           FMath::Abs(Bounds.Min.Z)<0.3 && Jet->Pilot.Equals(FVector(380,0,273),0.1), TEXT("FM-01 dimensions"));
    if (!Gear || !Wheel || !Tail || !Glass) return;
    Jet->Pose(0.5,0.8,0.3,false,false,90,2.f);
    Assert(!Gear->IsVisible() && !Wheel->IsVisible() && !Tail->GetRelativeRotation().IsNearlyZero(),TEXT("FM-01 surfaces"));
    Jet->Pose(0,0,0,true,false,0,2.f);
    Assert(Gear->IsVisible() && Wheel->IsVisible() && Tail->GetRelativeRotation().IsNearlyZero(),TEXT("FM-01 deployed"));
    Pawn->Flight.Z=300;
    Pawn->Flight.Speed=100;
    Pawn->Flight.Grounded=false;
    Pawn->Flight.Roll=30;
    Pawn->AdvanceFlight(0);
    const FTransform Start=Pawn->GetActorTransform();
    TArray<UInputComponent*> Stack{Pawn->FindComponentByClass<UInputComponent>()};
    if (!Stack[0]) return;
    auto Key = [&](FKey Button, EInputEvent Event)
    {
        PC->PlayerInput->InputKey(FInputKeyEventArgs::CreateSimulated(Button, Event, Event==IE_Pressed ? 1.f : 0.f));
        PC->PlayerInput->ProcessInputStack(Stack, 1.f/60, false);
    };
    for (int i=0; i<2; ++i)
    {
        Jet->Pose(0,0,0,true,Pawn->bCockpit,100,0.f);
        Assert(Glass->IsVisible() != Pawn->bCockpit, TEXT("FM-01 canopy"));
        const auto Values=ATalonHUD::Readouts(*Pawn);
        const FVector Eye=Pawn->Camera->GetRelativeLocation();
        Assert(Values.Equals(FVector2D(360,300),0.01) &&
            (Pawn->bCockpit ? Eye.Equals(Jet->Pilot,1.) : Eye.X < -890), TEXT("AS-02 instruments and eye"));
        const FVector2D Target=Pawn->AimInput;
        Key(EKeys::C, IE_Pressed);
        PC->PlayerInput->InputKey(FInputKeyEventArgs::CreateSimulated(EKeys::MouseX, IE_Axis, 16.f, 1));
        PC->PlayerInput->ProcessInputStack(Stack, 1.f/60, false);
        Pawn->Tick(0.f);
        Assert(!Pawn->LookOffset.IsNearlyZero() && Pawn->AimInput.Equals(Target),TEXT("KK-02"));
        Key(EKeys::C, IE_Released);
        const bool Previous = Pawn->bCockpit;
        Key(EKeys::V, IE_Pressed);
        Key(EKeys::V, IE_Released);
        Assert(Previous != Pawn->bCockpit && Start.Equals(Pawn->GetActorTransform()) &&
            Pawn->Flight.Speed == 100 && Pawn->Flight.Roll == 30, TEXT("KK-03"));
    }
    const Talon::Flight Initial = Pawn->Flight;
    auto Replay = [&](bool Show)
    {
        Pawn->Flight = Initial;
        Pawn->Accumulator = 0;
        Pawn->AdvanceFlight(0);
        Pawn->Throttle = 0.6f;
        Pawn->bEngineOn = true;
        Pawn->bGearDown = true;
        Pawn->AimInput = FVector2D(0.35, 0.1);
        Pawn->YawInput = Pawn->BrakeInput = 0;
        Jet->SetVisibility(Show, true);
        bool Correct = Pieces.Num() == 13;
        for (int32 Frame = 0; Frame < 120; ++Frame)
        {
            Pawn->AdvanceFlight(1.f / 60);
            for (const auto* Piece : Pieces) Correct &= Piece->IsVisible() == Show;
        }
        Assert(Correct, Show ? TEXT("TM-01 visible 13") : TEXT("TM-01 hidden 13"));
        return Pawn->Flight;
    };
    const Talon::Flight A = Replay(true);
    const Talon::Flight B = Replay(false);
    Jet->SetVisibility(true, true);
    Assert(A.X != Initial.X && A.X == B.X && A.Y == B.Y && A.Z == B.Z &&
           A.Speed == B.Speed && A.Heading == B.Heading && A.Pitch == B.Pitch && A.Roll == B.Roll &&
           A.Path == B.Path && A.VerticalSpeed == B.VerticalSpeed && A.Thrust == B.Thrust &&
           A.TouchdownVz == B.TouchdownVz && A.Grounded == B.Grounded && A.Stalled == B.Stalled &&
           A.Crashed == B.Crashed, TEXT("TM-01 F16 visual independence"));
    UE_LOG(LogTemp, Display, TEXT("TalonModel result %s"), Ok ? TEXT("PASS") : TEXT("FAIL"));
}

FAutoConsoleCommandWithWorld ModelCheck(TEXT("IronTalon.CheckModel"), TEXT("Validate aircraft in game"),
    FConsoleCommandWithWorldDelegate::CreateStatic(&CheckModel));
}
#endif

#if WITH_DEV_AUTOMATION_TESTS
#include "TalonVisual.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"

namespace
{
void CheckImportedModel(UWorld* World)
{
    if (!World || !FParse::Param(FCommandLine::Get(), TEXT("TalonModelTest"))) return;
    APlayerController* PC = World->GetFirstPlayerController();
    ATalonPawn* Pawn = PC ? Cast<ATalonPawn>(PC->GetPawn()) : nullptr;
    bool Ok = true;
    auto Check = [&](bool Value, const TCHAR* Name)
    {
        UE_LOG(LogTemp, Display, TEXT("TalonModel %s %s"), Name, Value ? TEXT("PASS") : TEXT("FAIL"));
        Ok &= Value;
    };
    if (!Pawn || !Pawn->Visual || !Pawn->Camera)
    {
        Check(false, TEXT("pawn"));
        UE_LOG(LogTemp, Display, TEXT("TalonModel result FAIL"));
        return;
    }
    TInlineComponentArray<UStaticMeshComponent*> Components(Pawn);
    UStaticMeshComponent* Aircraft = nullptr;
    for (auto* Component : Components)
        if (Component->GetName().Contains(TEXT("ImportedF16"))) Aircraft = Component;
    Check(Aircraft && Aircraft->GetStaticMesh() &&
        Aircraft->GetStaticMesh()->GetPathName() == TEXT("/Game/Aircraft/F16/SM_F16_Body.SM_F16_Body"),
        TEXT("selected asset"));
    Check(Aircraft && Aircraft->GetCollisionEnabled() == ECollisionEnabled::NoCollision,
        TEXT("visual collision disabled"));
    Check(Pawn->Visual->PartCount == 3, TEXT("visual loaded"));
    UStaticMeshComponent* Down = nullptr;
    UStaticMeshComponent* Up = nullptr;
    for (auto* Component : Components)
    {
        if (Component->GetName().Contains(TEXT("ImportedGearDown"))) Down = Component;
        if (Component->GetName().Contains(TEXT("ImportedGearUp"))) Up = Component;
    }
    Pawn->Visual->Pose(0,0,0,true,false,0,0);
    Check(Down && Up && Down->IsVisible() && !Up->IsVisible(), TEXT("gear deployed"));
    Pawn->Visual->Pose(0,0,0,false,false,0,0);
    Check(Down && Up && !Down->IsVisible() && Up->IsVisible(), TEXT("gear retracted"));
    Pawn->Visual->Pose(0,0,0,true,false,0,0);
    const Talon::Flight Initial = Pawn->Flight;
    auto Replay = [&](bool Visible)
    {
        Pawn->Flight = Initial;
        Pawn->Accumulator = 0;
        Pawn->Throttle = .6f;
        Pawn->bEngineOn = true;
        Pawn->bGearDown = true;
        Pawn->AimInput = FVector2D(.35, .1);
        Pawn->YawInput = Pawn->BrakeInput = 0;
        Pawn->Visual->SetVisibility(Visible, true);
        for (int32 Frame = 0; Frame < 120; ++Frame) Pawn->AdvanceFlight(1.f / 60);
        return Pawn->Flight;
    };
    const Talon::Flight A = Replay(true), B = Replay(false);
    Pawn->Visual->SetVisibility(true, true);
    Check(A.X != Initial.X && A.X == B.X && A.Y == B.Y && A.Z == B.Z &&
        A.Speed == B.Speed && A.Heading == B.Heading && A.Pitch == B.Pitch &&
        A.Roll == B.Roll && A.Grounded == B.Grounded && A.Crashed == B.Crashed,
        TEXT("flight independent of visibility"));
    UE_LOG(LogTemp, Display, TEXT("TalonModel result %s"), Ok ? TEXT("PASS") : TEXT("FAIL"));
}
FAutoConsoleCommandWithWorld ImportedModelCheck(TEXT("IronTalon.CheckModel"),
    TEXT("Validate imported aircraft in game"), FConsoleCommandWithWorldDelegate::CreateStatic(&CheckImportedModel));
}
#endif
