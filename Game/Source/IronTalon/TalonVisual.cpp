#include "TalonVisual.h"
#include "Dom/JsonObject.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "ProceduralMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Serialization/JsonReader.h"
#include "Serialization/JsonSerializer.h"

namespace
{
using FJetArray = TArray<TSharedPtr<FJsonValue>>;

// Blender Y points left. Reflection already changes CCW to UE winding.
FVector JetVector(const FJetArray& V)
{
    return FVector(V[0]->AsNumber(), -V[1]->AsNumber(), V[2]->AsNumber());
}
}

bool UTalonVisual::LoadAircraft()
{
    if (ImportedAircraft) return true;
    constexpr const TCHAR* AssetPath = TEXT("/Game/Aircraft/F16/SM_F16_Body.SM_F16_Body");
    UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, AssetPath);
    UStaticMesh* Down = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Aircraft/F16/SM_F16_GearDown.SM_F16_GearDown"));
    UStaticMesh* Up = LoadObject<UStaticMesh>(nullptr, TEXT("/Game/Aircraft/F16/SM_F16_GearUp.SM_F16_GearUp"));
    if (!GetOwner() || !Mesh || !Down || !Up)
    {
        UE_LOG(LogTemp, Error, TEXT("Selected F16 asset missing. Body=%d GearDown=%d GearUp=%d Owner=%d (folder /Game/Aircraft/F16)"),
            int(Mesh != nullptr), int(Down != nullptr), int(Up != nullptr), int(GetOwner() != nullptr));
        return false;
    }
    ImportedAircraft = NewObject<UStaticMeshComponent>(GetOwner(), TEXT("ImportedF16"));
    ImportedAircraft->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    ImportedAircraft->SetCanEverAffectNavigation(false);
    ImportedAircraft->SetStaticMesh(Mesh);
    ImportedAircraft->SetupAttachment(this);
    // Imported mesh origin is near the airframe center; wheels rest 189 cm below it.
    ImportedAircraft->SetRelativeLocation(FVector(0, 0, 189));
    ImportedAircraft->RegisterComponent();
    auto CreateGear = [&](const TCHAR* Name, UStaticMesh* Asset)
    {
        auto* Component = NewObject<UStaticMeshComponent>(GetOwner(), FName(Name));
        Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Component->SetCanEverAffectNavigation(false);
        Component->SetStaticMesh(Asset);
        Component->SetupAttachment(ImportedAircraft);
        Component->RegisterComponent();
        return Component;
    };
    GearDownMesh = CreateGear(TEXT("ImportedGearDown"), Down);
    GearUpMesh = CreateGear(TEXT("ImportedGearUp"), Up);
    GearUpMesh->SetVisibility(false);
    PartCount = 3;
    Pilot = FVector(315, 0, 280);
    return true;
}

bool UTalonVisual::LoadLegacyAircraft()
{
    if (!Parts.IsEmpty()) return PartCount == 13 && TriangleCount == 7776;
    FString Source;
    TSharedPtr<FJsonObject> Data;
    const FString File = FPaths::ProjectContentDir() / TEXT("Data/F16.json");
    if (!GetOwner() || !FFileHelper::LoadFileToString(Source, *File)
        || !FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Source), Data)
        || !Data.IsValid() || Data->GetStringField(TEXT("units")) != TEXT("m"))
    {
        UE_LOG(LogTemp, Error, TEXT("F16 source missing or invalid: %s"), *File);
        return false;
    }

    UMaterialInterface* Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Game/Art/M_Talon.M_Talon"));
    const bool Fallback = !Base;
    if (Fallback)
    {
        Base = LoadObject<UMaterialInterface>(nullptr, TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    }
    if (!Base) return false;
    Pilot = JetVector(Data->GetArrayField(TEXT("pilot"))) * 100;
    TArray<FLinearColor> Colors;
    TArray<UMaterialInstanceDynamic*> Surfaces;
    for (const auto& Entry : Data->GetArrayField(TEXT("materials")))
    {
        const auto& Mat = Entry->AsObject();
        const auto& RGB = Mat->GetArrayField(TEXT("color"));
        const FLinearColor Tint(RGB[0]->AsNumber(), RGB[1]->AsNumber(), RGB[2]->AsNumber(), RGB[3]->AsNumber());
        auto* MID = UMaterialInstanceDynamic::Create(Base, this);
        if (Fallback) MID->SetVectorParameterValue(TEXT("Color"), Tint);
        else
        {
            MID->SetScalarParameterValue(TEXT("Metallic"), Mat->GetNumberField(TEXT("metallic")));
            MID->SetScalarParameterValue(TEXT("Roughness"), Mat->GetNumberField(TEXT("roughness")));
        }
        Colors.Add(Tint);
        Surfaces.Add(MID);
    }

    for (const auto& Entry : Data->GetArrayField(TEXT("meshes")))
    {
        const auto& Item = Entry->AsObject();
        const FString Label = Item->GetStringField(TEXT("name"));
        const FName Id(*Label);
        const FVector Pivot = JetVector(Item->GetArrayField(TEXT("pivot"))) * 100;
        const auto& Vertices = Item->GetArrayField(TEXT("vertices"));
        const auto& Normals = Item->GetArrayField(TEXT("normals"));
        const auto& Faces = Item->GetArrayField(TEXT("triangles"));
        if (Vertices.Num() != Normals.Num() || Faces.IsEmpty() || Parts.Contains(Id)) return false;

        auto* Mesh = NewObject<UProceduralMeshComponent>(GetOwner(), Id);
        Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Mesh->SetCanEverAffectNavigation(false);
        USceneComponent* Parent = this;
        if (Label.StartsWith(TEXT("Wheel_")))
        {
            Parent = Parts.FindRef(FName(*(FString(TEXT("Gear_")) + Label.Right(1)))).Get();
            if (!Parent) return false;
        }
        Mesh->SetupAttachment(Parent);
        Mesh->SetRelativeLocation(Parent == this ? Pivot : Pivot - Parent->GetRelativeLocation());
        Mesh->RegisterComponent();
        Parts.Add(Id, Mesh);
        ++PartCount;

        TArray<TArray<int32>> Sections;
        Sections.SetNum(Surfaces.Num());
        for (const auto& Face : Faces)
        {
            const auto& Indices = Face->AsArray();
            if (Indices.Num() != 4) return false;
            const int32 Mat = int32(Indices[3]->AsNumber());
            if (!Sections.IsValidIndex(Mat)) return false;
            for (int32 Corner = 0; Corner < 3; ++Corner)
            {
                const int32 Index = int32(Indices[Corner]->AsNumber());
                if (!Vertices.IsValidIndex(Index)) return false;
                Sections[Mat].Add(Index);
            }
            ++TriangleCount;
        }
        int32 Slot = 0;
        for (int32 Material = 0; Material < Sections.Num(); ++Material)
        {
            if (Sections[Material].IsEmpty()) continue;
            TArray<FVector> Positions, Directions;
            TArray<int32> Triangles;
            TArray<FLinearColor> VertexColors;
            TMap<int32, int32> Remap;
            for (const int32 Index : Sections[Material])
            {
                if (!Remap.Contains(Index))
                {
                    Remap.Add(Index, Positions.Add(JetVector(Vertices[Index]->AsArray()) * 100 - Pivot));
                    Directions.Add(JetVector(Normals[Index]->AsArray()));
                    VertexColors.Add(Colors[Material]);
                }
                Triangles.Add(Remap.FindChecked(Index));
            }
            Mesh->CreateMeshSection_LinearColor(Slot, Positions, Triangles, Directions, {}, VertexColors, {}, false, false);
            Mesh->SetMaterial(Slot++, Surfaces[Material]);
        }
    }
    return PartCount == 13 && TriangleCount == 7776;
}

void UTalonVisual::Pose(double RollInput, double PitchInput, double YawInput, bool Gear,
                        bool Cockpit, double Speed, float DeltaTime)
{
    if (GearDownMesh) GearDownMesh->SetVisibility(Gear);
    if (GearUpMesh) GearUpMesh->SetVisibility(!Gear);
    auto Rotate = [&](FName Id, double Pitch, double Yaw)
    {
        if (auto* Part = Parts.FindRef(Id).Get())
        {
            Part->SetRelativeRotation(FRotator(Pitch, Yaw, 0));
        }
    };
    Rotate(TEXT("Flaperon_L"), -18 * RollInput, 0);
    Rotate(TEXT("Flaperon_R"), 18 * RollInput, 0);
    Rotate(TEXT("Tail_L"), 14 * PitchInput - 5 * RollInput, 0);
    Rotate(TEXT("Tail_R"), 14 * PitchInput + 5 * RollInput, 0);
    Rotate(TEXT("Rudder"), 0, 20 * YawInput);
    if (auto* Glass = Parts.FindRef(TEXT("Glass")).Get()) Glass->SetVisibility(!Cockpit);

    // No modeled internal bays. Hide the assembly once it has folded.
    Retraction = FMath::FInterpConstantTo(Retraction, Gear ? 0.0 : 1.0, double(DeltaTime), 0.8);
    if (Retraction == 0) WheelTravel = FMath::Fmod(WheelTravel + Speed * DeltaTime, 10000.0);
    auto GearPose = [&](FName LegName, FName WheelName, double Sweep, double Radius)
    {
        Rotate(LegName, Sweep * Retraction, 0);
        Rotate(WheelName, -FMath::RadiansToDegrees(WheelTravel / Radius), 0);
        if (auto* Leg = Parts.FindRef(LegName).Get()) Leg->SetVisibility(Retraction < 1, true);
    };
    GearPose(TEXT("Gear_N"), TEXT("Wheel_N"), -90, 0.245);
    GearPose(TEXT("Gear_L"), TEXT("Wheel_L"), 90, 0.347);
    GearPose(TEXT("Gear_R"), TEXT("Wheel_R"), 90, 0.347);
}
