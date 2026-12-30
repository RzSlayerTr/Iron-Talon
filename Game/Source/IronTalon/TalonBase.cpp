#include "TalonBase.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Materials/MaterialInterface.h"
#include "ProceduralMeshComponent.h"

namespace TalonBase
{
namespace
{
const FLinearColor Asphalt(.064f,.071f,.083f);
const FLinearColor Concrete(.228f,.245f,.25f);
const FLinearColor Paint(.87f,.89f,.84f);
const FLinearColor Yellow(.98f,.56f,.03f);
const FLinearColor Steel(.067f,.095f,.12f);
const FLinearColor Roof(.16f,.22f,.25f);
const FLinearColor Safety(.92f,.108f,.035f);
const FLinearColor Glass(.04f,.18f,.22f);
constexpr double Strip = 3400;
constexpr double Bays[] = {130, 192, 254};

// Shared by rendering and aircraft contact. All dimensions are in metres.
struct Block
{
    FVector Center;
    FVector Size;
    FLinearColor Color;
};

template<typename Visitor>
void Buildings(Visitor Add)
{
    for (double X : Bays)
    {
        for (int Side : {-1, 1})
        {
            Add(Block{{X+Side*19.0,-158,6.5}, {2,58,13}, Roof});
            Add(Block{{X+Side*18.9,-128.7,6.5}, {2.2,0.8,13}, Steel});
        }
        Add(Block{{X,-186,6.5}, {36,2,13}, Roof});
        Add(Block{{X,-157,13.7}, {41,61,1.4}, Steel});
    }
    Add(Block{{415,-137,10}, {10,10,20}, Concrete});
    Add(Block{{415,-137,20}, {17,17,1}, Steel});
    Add(Block{{415,-137,22.5}, {15,15,4}, Glass});
    Add(Block{{415,-137,25}, {18,18,1}, Roof});
    Add(Block{{415,-137,29}, {.45,.45,7}, Safety});
    for (int I=0; I<5; ++I)
        Add(Block{{565.0+I*66,-180,5.5}, {55,26,11}, I%2 ? Concrete : Roof});
}

// One flat-shaded vertex-colour section per batch, including markings.
struct Geometry
{
    TArray<FVector> Verts, Normals;
    TArray<int32> Indices;
    TArray<FLinearColor> Colors;

    void Quad(FVector A, FVector B, FVector C, FVector D, FLinearColor Color)
    {
        const FVector Normal = FVector::CrossProduct(B-A,C-A).GetSafeNormal();
        const int32 Start = Verts.Num();
        for (FVector P : {A,B,C,D})
        {
            Verts.Add(P*100.0);
            Normals.Add(Normal);
            Colors.Add(Color);
        }
        Indices.Append({Start,Start+2,Start+1,Start,Start+3,Start+2});
    }

    void Plane(double X, double Y, double WidthX, double WidthY, double Z, FLinearColor Color)
    {
        const FVector P(X,Y,Z), U(WidthX*0.5,0,0), V(0,WidthY*0.5,0);
        Quad(P-U-V,P+U-V,P+U+V,P-U+V,Color);
    }

    void Box(FVector P, FVector Size, FLinearColor Color)
    {
        const FVector Extents = Size*0.5;
        for (int Axis=0; Axis<3; ++Axis)
        {
            const int A=(Axis+1)%3, B=(Axis+2)%3;
            FVector U(0), V(0), N(0);
            U[A]=Extents[A];
            V[B]=Extents[B];
            N[Axis]=Extents[Axis];
            Quad(P+N-U-V,P+N+U-V,P+N+U+V,P+N-U+V,Color);
            Quad(P-N-U-V,P-N-U+V,P-N+U+V,P-N+U-V,Color);
        }
    }

    void Line(FVector A, FVector B, double Width, FLinearColor Color)
    {
        FVector Side = FVector::CrossProduct(FVector::UpVector,B-A).GetSafeNormal()*(Width/2);
        Quad(A-Side,B-Side,B+Side,A+Side,Color);
    }

    void Upload(AActor* Owner, UMaterialInterface* Material, const TCHAR* Label, bool Shadows)
    {
        auto* Part = NewObject<UProceduralMeshComponent>(Owner,FName(Label));
        Owner->AddInstanceComponent(Part);
        Part->SetupAttachment(Owner->GetRootComponent());
        Part->SetCollisionEnabled(ECollisionEnabled::NoCollision);
        Part->SetCanEverAffectNavigation(false);
        Part->SetCastShadow(Shadows);
        Part->RegisterComponent();
        Part->CreateMeshSection_LinearColor(0,Verts,Indices,Normals,{},Colors,{},false,false);
        Part->SetMaterial(0,Material);
    }
};

// Seven strokes, arranged in the pilot's plane of view. Same masks for the
// reciprocal runway numbers and the remaining-distance boards.
void Digit(Geometry& G, FVector Origin, FVector Right, FVector Up, int Number)
{
    constexpr int Masks[] = {63,6,91,79,102,109,125,7,127,111};
    const int Bits = Masks[Number];
    for (int I=0; I<7; ++I)
    {
        if (!(Bits & (1<<I))) continue;
        const bool Horizontal = I==0 || I==3 || I==6;
        const double Row = I==0 ? 1 : I==3 ? -1 : I==6 ? 0 : I==1 || I==5 ? 0.5 : -0.5;
        const FVector P = Origin + Up*Row + Right*(Horizontal ? 0.0 : I<=2 ? .5 : -.5);
        const FVector U = Right*(Horizontal ? .61 : .11);
        const FVector V = Up*(Horizontal ? .11 : .49);
        G.Quad(P-U-V,P+U-V,P+U+V,P-U+V,Paint);
    }
}

void Runway(Geometry& G)
{
    G.Plane(Strip/2,0,Strip+12,70,.02,Concrete);
    G.Plane(Strip/2,0,Strip,60,.04,Asphalt);
    for (int Side : {-1,1})
    {
        G.Plane(Strip/2,Side*29,Strip,.9,.06,Paint);
        for (int X=20; X<Strip; X+=60)
            G.Box(FVector(X,Side*31,0.16),FVector(.44,.44,.32),Paint);
    }
    for (int X=175; X<Strip-130; X+=60)
        G.Plane(X,0,30,.92,.065,Paint);

    for (int Direction : {1,-1})
    {
        const double Threshold = Direction==1 ? 0 : Strip;
        const FVector Right(0,Direction*5.0,0), Up(Direction*8.0,0,0);
        for (int Side : {-1,1})
        {
            for (int Line=0; Line<8; ++Line)
                G.Plane(Threshold+Direction*24, Side*(3.0+Line*3.15),32,1.85,.065,Paint);
            G.Plane(Threshold+Direction*320,Side*13,46,6,.065,Paint);
            for (int Row=1; Row<=5; ++Row)
            {
                if (Row==2) continue;
                for (int Stripe=0; Stripe<4-(Row+1)/2; ++Stripe)
                    G.Plane(Threshold+Direction*150*Row,Side*(9+Stripe*3),21,1.4,.065,Paint);
            }
            for (int Remaining=1; Remaining<=3; ++Remaining)
            {
                const double X = Threshold+Direction*(Strip-Remaining*1000);
                G.Box({X,Side*42.0,1.4},{.3,3,2.8},Steel);
                Digit(G,{X-Direction*.17,Side*42.0,1.45},FVector(0,Direction*1.05,0),
                      FVector(0,0,1.02),Remaining);
            }
        }
        const FVector Marker(Threshold+Direction*83,0,.065);
        Digit(G,Marker-Right*.85,Right,Up,Direction>0 ? 0 : 2);
        Digit(G,Marker+Right*.85,Right,Up,Direction>0 ? 9 : 7);
    }
}

void Apron(Geometry& G)
{
    G.Plane(192,-151,242,100,.016,Concrete);
    G.Plane(130,-69,28,68,.024,Asphalt);
    for (int Side : {-1,1})
        G.Plane(130+Side*13,-69,.20,68,.032,Yellow);
    // A quarter-turn fillet, tangent to +Y out of the hangar, then +X.
    G.Plane(130,-99,.39,138,.075,Yellow);
    FVector Prior(130,-30,.075);
    for (int I=1; I<=24; ++I)
    {
        const double Angle = I*UE_HALF_PI/24;
        const FVector Next(160-30*FMath::Cos(Angle),-30+30*FMath::Sin(Angle),.075);
        G.Line(Prior,Next,.39,Yellow);
        Prior=Next;
    }
    for (int Sign : {-1,1})
        G.Plane(160,Sign*7.0,.95,10,.08,Yellow);
    for (int I=0; I<12; ++I)
        G.Plane(119.0+2*I,-60,.95,.58,.055,Yellow);
    for (double X : Bays)
    {
        if (X!=130) G.Plane(X,-139,.32,68,.044,Yellow);
        for (int Side : {-1,1})
        {
            G.Plane(X+Side*12,-150,.20,50,.045,Paint);
            G.Plane(X+Side*10,-156,4,.2,.046,Paint);
            G.Plane(X+Side*10,-130,4,.2,.046,Paint);
        }
    }
}

void Structures(Geometry& G)
{
    Buildings([&](const Block& B){ G.Box(B.Center,B.Size,B.Color); });
    for (double X : Bays)
    {
        G.Box({X,-128.85,13.25},{39,.6,1.5},Roof);
        G.Box({X,-128.49,13.65},{39,.18,.32},Yellow);
        G.Box({X,-184.8,6},{35,.15,1.15},Safety);
        for (int Side : {-1,1})
        {
            for (int Rib=0; Rib<9; ++Rib)
                G.Box({X+Side*17.78,-182.0+Rib*6,6.5},{.4,.5,13},Steel);
            G.Box({X+Side*17.96,-157,3},{.1,54,.52},Yellow);
            for (int Band=0; Band<7; ++Band)
                G.Box({X+Side*18.9,-128.26,.5+Band},{2.1,.13,.85},Band%2 ? Steel : Yellow);
        }
        for (int Beam=0; Beam<6; ++Beam)
        {
            G.Box({X,-132.0-Beam*9.5,12.7},{36,.4,.59},Roof);
            for (int Side : {-1,1})
                G.Box({X+Side*9,-132.0-Beam*9.5,12.38},{6,.38,.08},Paint);
        }
    }
    for (int Row=1; Row<5; ++Row)
        G.Box({415,-137,Row*4.0},{10.4,10.4,.22},Steel);
    for (int I=-3; I<=3; ++I)
    {
        G.Box({415.0+2*I,-137,22.5},{.19,15.5,4.0},Steel);
        G.Box({415,-137.0+2*I,22.5},{15.5,.19,4.0},Steel);
    }
    G.Box({415,-137,25.4},{18.1,18.1,.4},Safety);
    for (int I=0; I<5; ++I)
    {
        const double X = 565.0+I*66;
        G.Box({X,-180,11.4},{56,27,.82},Steel);
        G.Box({X,-166.85,4.6},{47,.4,8.8},Roof);
        G.Box({X,-166.60,7.7},{46,.12,1.6},Glass);
        G.Box({X,-166.54,10.1},{55,.3,.45},Safety);
    }
}
}

bool Obstacle(double X, double Y, double Z)
{
    if (X < 75 || X > 850 || Y < -215 || Y > -90 || Z > 34) return false;
    // Conservative swept footprint for the 15 m fuselage and 10 m span.
    bool Hit = false;
    Buildings([&](const Block& B)
    {
        const FVector Delta = (FVector(X,Y,Z) - B.Center).GetAbs();
        Hit |= Delta.X <= B.Size.X*.5+7.6 && Delta.Y <= B.Size.Y*.5+7.6
            && Z <= B.Center.Z+B.Size.Z*.5 && Z+5.1 >= B.Center.Z-B.Size.Z*.5;
    });
    return Hit;
}

void Build(UWorld* World)
{
    if (!World) return;
    AActor* Site = World->SpawnActor<AActor>();
    if (!Site) return;
    USceneComponent* Root = NewObject<USceneComponent>(Site,TEXT("FlightLine"));
    Site->SetRootComponent(Root);
    Root->RegisterComponent();
    auto* Material = LoadObject<UMaterialInterface>(nullptr,TEXT("/Game/Art/M_Talon.M_Talon"));
    if (!Material) return;
    Geometry Pavement, Hangars;
    Runway(Pavement);
    Apron(Pavement);
    Structures(Hangars);
    Pavement.Upload(Site,Material,TEXT("Runway09_27"),false);
    Hangars.Upload(Site,Material,TEXT("FlightLineStructures"),true);
}
}
