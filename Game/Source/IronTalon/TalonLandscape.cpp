#include "TalonLandscape.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralMeshComponent.h"

namespace
{
double Ridge(double X, double Y)
{
    const double Range = FMath::Clamp((FMath::Abs(Y) - 1700) / 5500., 0., 1.);
    const double Valley = FMath::Clamp((FMath::Abs(X-1650)-5500)/4500.,0.,1.);
    const double Crest = 720 + 200*FMath::Sin(.0016*X + .001*Y) +
        96*FMath::Cos(.003*Y-.0043*X) + 50*FMath::Sin(.008*X+.006*Y);
    return FMath::Max(Range*Range,Valley*Valley) * Crest;
}
double Coast(double X)
{
    return 4500 + 640*FMath::Sin(X*0.0007) + 233*FMath::Cos(X*0.0018);
}

template<class T>
T* AddPart(AActor* Owner)
{
    auto* Part = NewObject<T>(Owner);
    Part->SetMobility(EComponentMobility::Movable);
    Part->SetupAttachment(Owner->GetRootComponent());
    Part->RegisterComponent();
    return Part;
}

struct Mesh
{
    TArray<FVector> Points;
    TArray<int32> Indices;
    TArray<FLinearColor> Colors;

    void Triangle(FVector A, FVector B, FVector C, FLinearColor Tint)
    {
        const int32 I = Points.Num();
        Points.Add(A); Points.Add(B); Points.Add(C);
        Indices.Add(I); Indices.Add(I+2); Indices.Add(I+1);
        Colors.Add(Tint); Colors.Add(Tint); Colors.Add(Tint);
    }
    void Bake(AActor* Owner, UMaterialInterface* Surface)
    {
        auto* Section = AddPart<UProceduralMeshComponent>(Owner);
        Section->SetCastShadow(false);
        TArray<FVector> Normals;
        Normals.Reserve(Points.Num());
        for (int32 I=0; I<Points.Num(); I+=3)
        {
            const FVector N = FVector::CrossProduct(Points[I+1]-Points[I],Points[I+2]-Points[I]).GetSafeNormal();
            for (int32 J=0; J<3; ++J) Normals.Add(N);
        }
        Section->CreateMeshSection_LinearColor(0,Points,Indices,Normals,{},Colors,{},false,false);
        Section->SetMaterial(0,Surface);
    }
};
}

double TalonLandscape::Elevation(double X, double Y)
{
    if (Y > Coast(X)) return -6.0;
    if (FMath::Abs(Y)<1700 && FMath::Abs(X-1650)<5500) return 0;
    return Ridge(X,Y);
}

void TalonLandscape::Create(UWorld* World)
{
    AActor* Env = World->SpawnActor<AActor>();
    auto* Root = NewObject<USceneComponent>(Env, TEXT("Environment"));
    Env->SetRootComponent(Root);
    Root->RegisterComponent();

    auto* Sun = AddPart<UDirectionalLightComponent>(Env);
    Sun->SetWorldRotation(FRotator(-31, -46, 0));
    Sun->SetAtmosphereSunLight(true);
    Sun->SetIntensity(8.f);
    Sun->SetLightColor(FLinearColor(1,.91f,.76f));
    Sun->SetDynamicShadowDistanceMovableLight(85000);
    AddPart<USkyAtmosphereComponent>(Env);
    auto* Fill = AddPart<USkyLightComponent>(Env);
    Fill->SetIntensity(1.1f);
    auto* Haze = AddPart<UExponentialHeightFogComponent>(Env);
    Haze->SetFogDensity(0.012f);
    Haze->SetStartDistance(18000);
    Haze->SetFogInscatteringColor(FLinearColor(.32f,.51f,.66f));

    UMaterialInterface* Surface = LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Talon.M_Talon"));
    if (!Surface) return;
    Mesh Land;
    FRandomStream Rng(1616);
    auto Point = [](double X, double Y)
    {
        return FVector(X,Y,TalonLandscape::Elevation(X,Y)-0.14) * 100;
    };
    constexpr int Spacing = 180;
    for (int X=-18000; X<18000; X+=Spacing)
    {
        for (int Y=-18000; Y<18000; Y+=Spacing)
        {
            const FVector A=Point(X,Y), B=Point(X+Spacing,Y), C=Point(X+Spacing,Y+Spacing), D=Point(X,Y+Spacing);
            const float Shade = Rng.FRandRange(.88f,1.06f);
            const auto Tint = (Y>Coast(X) ? FLinearColor(.033f,.16f,.24f) :
                A.Z > 41000 ? FLinearColor(.24f,.241f,.235f) :
                FMath::Abs(Y-Coast(X))<260 ? FLinearColor(.59f,.49f,.30f) :
                FLinearColor(.164f,.216f,.124f)) * Shade;
            Land.Triangle(A,B,C,Tint);
            Land.Triangle(A,C,D,Tint);
        }
    }
    Land.Bake(Env, Surface);

    // Group trees and buildings so they do not become thousands of actors.
    Mesh Village;
    for (int I=0; I<1700; ++I)
    {
        const double X=Rng.FRandRange(-1650,4900);
        const double Y=Rng.FRandRange(0,700) + (I%2 ? 760 : -1530);
        const FVector Base=Point(X,Y);
        const double H=Rng.FRandRange(490,1490);
        const float Value=Rng.FRandRange(.50,1.12);
        const FVector Tip=Base+FVector(0,0,H);
        for(int J=0; J<5; ++J)
        {
            auto Corner=[&](double A){return Base+FVector(FMath::Cos(A)*H*.24,FMath::Sin(A)*H*.24,0);};
            Village.Triangle(Corner(J*2*PI/5),Corner((J+1)*2*PI/5),Tip,FLinearColor(.045f,.124f,.085f)*Value);
        }
    }
    for (int Town=0; Town<2; ++Town)
    {
        for (int I=0; I<(Town ? 264 : 55); ++I)
        {
            const double X=(Town ? 2150 : -1400)+(I%18)*45;
            const double Y=(Town ? 2050 : -1250)+(I/18)*38;
            const FVector A=Point(X,Y), B=A+FVector(2300,0,0), C=B+FVector(0,2100,0), D=A+FVector(0,2100,0);
            const FVector H(0,0,Town ? Rng.FRandRange(700,4700) : 620);
            const FLinearColor Wall(.42f,.39f,.31f);
            const FLinearColor Roof=Town ? FLinearColor(.28f,.31f,.315f) : FLinearColor(.48f,.17f,.088f);
            auto Quad=[&](FVector P,FVector Q,FVector U,FVector V,const FLinearColor& Color)
            {
                Village.Triangle(P,Q,U,Color);
                Village.Triangle(P,U,V,Color);
            };
            Quad(A,B,B+H,A+H,Wall); Quad(B,C,C+H,B+H,Wall);
            Quad(C,D,D+H,C+H,Wall); Quad(D,A,A+H,D+H,Wall);
            Quad(A+H,B+H,C+H,D+H,Roof);
        }
    }
    Village.Bake(Env, Surface);
}
