#include "TalonHUD.h"
#include "TalonLandscape.h"
#include "TalonPawn.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "GameFramework/PlayerController.h"

namespace
{
const FLinearColor Mint(0.40f, 1.f, 0.77f);
const FLinearColor Ice(0.92f, 0.98f, 1.f);
const FLinearColor Ink(0.006f, 0.020f, 0.028f, 0.76f);
const FLinearColor Amber(1.f, 0.63f, 0.15f);
const FLinearColor Danger(1.f, 0.25f, 0.17f);

const TCHAR* FlightCue(const ATalonPawn& Jet)
{
    const auto& State = Jet.Flight;
    if (State.Crashed) return TEXT("KRİTİK HASAR    R  /  Yeniden başlat");
    if (State.Damage == Talon::Impact::Heavy) return TEXT("AĞIR HASAR    Frenle   /   R  yeniden başlat");
    if (State.Damage == Talon::Impact::Light) return TEXT("HAFİF HASAR    Teker direnci arttı");
    if (State.Stalled) return TEXT("STALL    Burnu indir, gazı artır");
    if (!State.Grounded)
    {
        if (!Jet.bGearDown && State.VerticalSpeed < -1 && State.Z < 150)
            return TEXT("G  /  İniş takımını aç");
        if (State.Z < 60 && State.VerticalSpeed < -6)
            return TEXT("Alçalmayı yavaşlat");
        if (Jet.bGearDown && State.Z > 100 && State.VerticalSpeed > 0)
            return TEXT("G  /  İniş takımını topla");
        return nullptr;
    }
    if (State.TouchdownVz < 0 && Jet.Throttle < 0.2f)
        return TEXT("BOŞLUK  /  Frenle");
    if (!Jet.bEngineOn) return TEXT("W  /  Motoru çalıştır");
    if (State.Speed < 2) return TEXT("Fare tekerleği  /  Gaz      Z ve X  /  Yönlendir");
    if (State.Speed > 80) return TEXT("Kalkış için fareyi hafifçe yukarı yönelt");
    return nullptr;
}
}

FVector2D ATalonHUD::Readouts(const ATalonPawn& Aircraft)
{
    return FVector2D(3.6 * Aircraft.Flight.Speed, FMath::Max(0.0, Aircraft.Flight.Z - TalonLandscape::Elevation(Aircraft.Flight.X, Aircraft.Flight.Y)));
}

void ATalonHUD::Label(const FString& Value, float X, float Y, float Size, FLinearColor Color, float Anchor)
{
    UFont* Font = GEngine->GetMediumFont();
    float Width = 0, Height = 0;
    GetTextSize(Value, Width, Height, Font, 1.f);
    const float Scale = Size * Unit / FMath::Max(Height, 1.f);
    const float Left = X - Anchor * Width * Scale;
    const float Top = Y - 0.5f * Height * Scale;
    DrawText(Value, Ink, Left + Unit, Top + Unit, Font, Scale);
    DrawText(Value, Color, Left, Top, Font, Scale);
}

void ATalonHUD::Stroke(FVector2D From, FVector2D To)
{
    DrawLine(From.X, From.Y, To.X, To.Y, Ink, 3.f * Unit);
    DrawLine(From.X, From.Y, To.X, To.Y, Mint, 1.3f * Unit);
}

void ATalonHUD::Ring(FVector2D Center, float Radius)
{
    FVector2D Last = Center + FVector2D(Radius, 0);
    for (int32 I = 1; I <= 24; ++I)
    {
        const double Angle = I * UE_DOUBLE_PI / 12.0;
        const FVector2D Next = Center + FVector2D(FMath::Cos(Angle), FMath::Sin(Angle)) * Radius;
        Stroke(Last, Next);
        Last = Next;
    }
}

void ATalonHUD::DrawGuidance(const ATalonPawn& Aircraft, FVector2D Center)
{
    const Talon::Flight& F = Aircraft.Flight;
    const double Bank = FMath::DegreesToRadians(F.Roll);
    const FVector2D Right(FMath::Cos(Bank), -FMath::Sin(Bank));
    const FVector2D Down(-Right.Y, Right.X);
    const FVector2D Horizon = Center + Down * FMath::Clamp(F.Pitch * 6.0, -120., 120.) * Unit;
    for (double Side : {-1., 1.})
    {
        Stroke(Horizon + Right * (54 * Unit * Side), Horizon + Right * (130 * Unit * Side));
    }
    const FVector2D Path = Center + Down * ((F.Pitch - F.Path) * 6 * Unit);
    Ring(Path, 6 * Unit);
    for (double Side : {-1., 1.})
    {
        Stroke(Path + FVector2D(Side * 6, 0) * Unit, Path + FVector2D(Side * 19, 0) * Unit);
    }
    Stroke(Path - FVector2D(0, 6) * Unit, Path - FVector2D(0, 12) * Unit);
    const FVector2D Target = Center + FVector2D(Aircraft.AimInput.X, -Aircraft.AimInput.Y) * (148 * Unit);
    Ring(Target, 11 * Unit);
    Label(TEXT("HEDEF"), Target.X, Target.Y - 21 * Unit, 12, Ice);
    FVector2D Nose;
    if (PlayerOwner && PlayerOwner->ProjectWorldLocationToScreen(
            Aircraft.GetActorLocation() + Aircraft.GetActorForwardVector() * 1000000.f, Nose, false))
    {
        Stroke(Nose - FVector2D(9 * Unit, 0), Nose + FVector2D(9 * Unit, 0));
        Stroke(Nose - FVector2D(0, 9 * Unit), Nose + FVector2D(0, 9 * Unit));
        Label(TEXT("UCAK"), Nose.X, Nose.Y + 20 * Unit, 12, Ice);
    }
}

void ATalonHUD::DrawGuide(float Left, float Top)
{
    static const TCHAR* Lines[] = {
        TEXT("W                  Motor aç / kapat"),
        TEXT("Fare tekeri    Gaz artır / azalt"),
        TEXT("Fare              Uçuş yönü"),
        TEXT("Q / E  pitch    A / D  roll"),
        TEXT("Z / X              Sapma / yerde yön"),
        TEXT("Boşluk          Tekerlek freni"),
        TEXT("G                  İniş takımı"),
        TEXT("V                  Kokpit / dış kamera"),
        TEXT("C  basılı        Serbest bakış"),
        TEXT("R                  Yeniden başlat"),
        TEXT("F1                Rehberi kapat")
    };
    DrawRect(Ink, Left, Top, 330 * Unit, 354 * Unit);
    Label(TEXT("UÇUŞ KUMANDALARI"), Left + 18 * Unit, Top + 29 * Unit, 18, Mint, 0);
    for (int32 I = 0; I < UE_ARRAY_COUNT(Lines); ++I)
    {
        Label(Lines[I], Left + 18 * Unit, Top + (65 + 26 * I) * Unit, 16, Ice, 0);
    }
}

void ATalonHUD::DrawHUD()
{
    Super::DrawHUD();
    const ATalonPawn* Jet = PlayerOwner ? Cast<ATalonPawn>(PlayerOwner->GetPawn()) : nullptr;
    if (!Canvas || !Jet || !GEngine || Canvas->SizeX <= 0 || Canvas->SizeY <= 0) return;
    const Talon::Flight& F = Jet->Flight;
    const float W = Canvas->SizeX, H = Canvas->SizeY;
    const float CX = W / 2, CY = H / 2;
    Unit = FMath::Min(W / 1280.f, H / 720.f);
    const FVector2D Data = Readouts(*Jet);
    const int32 Heading = (FMath::RoundToInt(F.Heading) % 360 + 360) % 360;
    Label(FString::Printf(TEXT("%03d°"), Heading), CX, 38 * Unit, 23, Mint);
    Label(FString::Printf(TEXT("YATIŞ  %+.0f°"), F.Roll), CX, 62 * Unit, 14, Ice);
    const float Side = FMath::Min(CX * 0.63f, 366.f * Unit);
    Label(TEXT("HIZ   km/h"), CX - Side, CY - 24 * Unit, 15, Ice);
    Label(TEXT("AGL   m"), CX + Side, CY - 24 * Unit, 15, Ice);
    Label(FString::FromInt(FMath::RoundToInt(Data.X)), CX - Side, CY + 6 * Unit, 32, Mint);
    Label(FString::FromInt(FMath::RoundToInt(Data.Y)), CX + Side, CY + 6 * Unit, 32, Mint);
    Label(FString::Printf(TEXT("%+.1f m/s"), F.VerticalSpeed), CX + Side, CY + 35 * Unit, 15, Ice);
    if (!Jet->bFreeLook && !F.Crashed) DrawGuidance(*Jet, FVector2D(CX, CY));

    const float Footer = H - 41 * Unit;
    const float Margin = 32 * Unit;
    Label(Jet->bEngineOn ? TEXT("MOTOR AÇIK") : TEXT("MOTOR KAPALI"), Margin, Footer - 23 * Unit, 15, Ice, 0);
    Label(FString::Printf(TEXT("GAZ  %d%%"), FMath::RoundToInt(Jet->Throttle * 100.f)), Margin, Footer, 20, Mint, 0);
    Label(Jet->bGearDown ? TEXT("TAKIM AÇIK") : TEXT("TAKIM KAPALI"), Margin + 145 * Unit, Footer, 16, Ice, 0);
    if (Jet->BrakeInput > 0 && F.Grounded) Label(TEXT("FREN"), Margin + 145 * Unit, Footer - 23 * Unit, 16, Amber, 0);
    Label(TEXT("F1   TUŞLAR"), W - Margin, Footer, 16, Ice, 1);
    if (const TCHAR* Cue = FlightCue(*Jet))
    {
        const bool Alert = F.Crashed || F.Stalled || (!F.Grounded && F.VerticalSpeed < -6);
        DrawRect(Ink, CX - 210 * Unit, Footer - 20 * Unit, 420 * Unit, 40 * Unit);
        Label(Cue, CX, Footer, 18, Alert || F.Damage == Talon::Impact::Heavy ? Danger :
            F.Damage == Talon::Impact::Light ? Amber : Ice);
    }
    if (Jet->bShowHelp) DrawGuide(W - Margin - 330 * Unit, 85 * Unit);
    if (Jet->bPauseMenu)
    {
        DrawRect(FLinearColor(0.002f,.008f,.014f,.52f),0,0,W,H);
        DrawRect(Ink,CX-220*Unit,CY-104*Unit,440*Unit,208*Unit);
        DrawRect(Mint,CX-220*Unit,CY-104*Unit,440*Unit,3*Unit);
        Label(TEXT("UÇUŞ DURAKLATILDI"),CX,CY-61*Unit,24,Ice);
        Label(FString::Printf(TEXT("◀     SES    %d%%     ▶"),Jet->AudioLevel*10),CX,CY-12*Unit,19,Mint);
        DrawRect(Ice,CX-120*Unit,CY+17*Unit,240*Unit,3*Unit);
        DrawRect(Mint,CX-120*Unit,CY+17*Unit,24*Jet->AudioLevel*Unit,3*Unit);
        Label(TEXT("ESC    Uçuşa devam et"),CX,CY+62*Unit,17,Ice);
    }
}
