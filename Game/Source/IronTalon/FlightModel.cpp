#include "FlightModel.h"
#include <algorithm>
#include <cmath>

namespace Talon
{
namespace
{
constexpr double Rad = 0.017453292519943295;
constexpr double Gravity = 9.81;
// Prototype tuning, not manufacturer data. Effective wing loading includes
// the assumed mass and sea-level density. At max lift, level flight needs ~62 m/s.
constexpr double LiftFactor = 0.0015;
constexpr double PeakCL = 1.7;
constexpr double FullThrust = 11.8; // thrust per unit mass, m/s^2

double Approach(double current, double target, double rate, double dt)
{
    return current + std::clamp(target - current, -rate * dt, rate * dt);
}
}

void Flight::GroundStep(double dt, const Controls& u, double ground)
{
    if (Crashed || dt <= 0) return;
    const double density = std::exp(-std::max(Z, 0.0) / 9000.0);
    const double pressure = LiftFactor * Speed * Speed * density;
    const bool disabled = Damage == Impact::Heavy;
    const double power = u.Engine && !disabled ? std::clamp(u.Throttle, 0.0, 1.0) : 0.0;
    Thrust += (FullThrust * power * std::sqrt(density) - Thrust) * (1 - std::exp(-dt * 2.5));
    const double steer = std::clamp(u.Yaw, -1.0, 1.0);
    const double up = std::clamp(u.AimY, -1.0, 1.0);
    const double right = std::clamp(u.AimX, -1.0, 1.0);
    const double authority = std::clamp(pressure / 10.0, 0.12, 1.0);
    const double targetRoll = Grounded ? 0.0 : right * 68.0 * authority;
    Roll = Approach(Roll, targetRoll, 90 * authority, dt);
    const double bank = Roll * Rad;
    const double gamma = Path * Rad;
    const double bankCos = std::max(std::cos(bank), 0.25);
    const double trim = Gravity * std::cos(gamma) / bankCos;
    // Mouse aim requests a climb angle. Compute the normal acceleration needed
    // to track that target, then limit it by available lift at this airspeed.
    const double demand = trim + Speed * (up * 27.0 - Path) * Rad * 1.25;
    if (Grounded)
    {
        Z = ground;
        Stalled = false;
        Path = 0;
        Pitch = Approach(Pitch, std::max(up, 0.0) * 12 * authority, 18, dt);
        const double steering = disabled ? 0.0 : std::clamp(steer + right, -1.0, 1.0);
        Heading += steering * std::min(Speed * 2.2, 34.0) / (1.0 + Speed*Speed/500.0) * dt;
    }
    else
    {
        const double capacity = pressure * PeakCL;
        if (capacity < trim * 0.98 && up >= 0) Stalled = true;
        if (capacity > trim * 1.12 || up < -0.1) Stalled = false;
    }

    const double maxCL = Stalled ? PeakCL * 0.66 : PeakCL;
    const double cl = Grounded ? 0.15 + Pitch * 0.117
                               : std::clamp(demand / std::max(pressure, 0.01), -0.85, maxCL);
    const double lift = pressure * cl;
    const double drag = pressure * (0.042 + 0.073 * cl * cl + (u.Gear ? 0.048 : 0.0));
    const double friction = Grounded ? 0.23 + 6.7 * std::clamp(u.Brake, 0.0, 1.0)
        + (Damage == Impact::Light ? 0.8 : disabled ? 3.0 : 0.0) : 0;
    Speed = std::max(0.0, Speed + (Thrust - drag - Gravity * std::sin(gamma) - friction) * dt);
    if (Grounded && !disabled && lift > Gravity && Pitch > 2 && up > 0)
    {
        Grounded = false;
    }
    if (!Grounded)
    {
        const double effectiveSpeed = std::max(Speed, 12.0);
        const double pull = std::clamp(lift * bankCos - Gravity * std::cos(gamma), -28.0, 37.0);
        Path = std::clamp(Path + pull / effectiveSpeed / Rad * dt, -78.0, 70.0);
        Heading += (lift * std::sin(bank) / effectiveSpeed / Rad + steer * 6 * authority) * dt;
        Pitch = Approach(Pitch, Path + (cl - 0.15) * 6.0, 32.0, dt);
    }
    Heading = std::remainder(Heading, 360.0);
    const double travel = Speed * std::cos(Path * Rad) * dt;
    X += travel * std::cos(Heading * Rad);
    Y += travel * std::sin(Heading * Rad);
    VerticalSpeed = Speed * std::sin(Path * Rad);
    Z += VerticalSpeed * dt;
    if (!Grounded && Z <= ground && VerticalSpeed <= 0)
    {
        TouchdownVz = VerticalSpeed;
        // Prototype damage bands (m/s), independent of the normal flight response.
        if (!u.Gear || VerticalSpeed < -12.0 || std::abs(Roll) > 16.0)
            Damage = Impact::Critical;
        else if (VerticalSpeed < -6.5)
            Damage = Impact::Heavy;
        else if (VerticalSpeed < -3.5 && Damage == Impact::Normal)
            Damage = Impact::Light;
        Crashed = Damage == Impact::Critical;
        if (Damage == Impact::Heavy) Thrust = 0;
        Grounded = true;
        Stalled = false;
        Z = ground;
        VerticalSpeed = Path = 0.0;
        if (Crashed) Speed = Thrust = 0;
    }
}
namespace {
struct Vec { double x,y,z; Vec operator+(Vec b)const{return{x+b.x,y+b.y,z+b.z};} Vec operator-(Vec b)const{return{x-b.x,y-b.y,z-b.z};} Vec operator*(double k)const{return{x*k,y*k,z*k};} };
double dot(Vec a, Vec b){return a.x*b.x+a.y*b.y+a.z*b.z;}
Vec cross(Vec a,Vec b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
}
void Flight::Step(double dt, const Controls& u, double ground)
{
    if (dt <= 0 || Crashed) return;
    if (!Experimental) { GroundStep(dt, u, ground); return; }
    if (Grounded) {
        AirStateValid=false;
        const double rho=std::exp(-std::max(ground,0.)/9000.);
        const double pressure=LiftFactor*Speed*Speed*rho;
        const double authority=std::clamp(pressure/10.,0.12,1.);
        const bool disabled=Damage==Impact::Heavy;
        const double power=u.Engine && !disabled ? std::clamp(u.Throttle,0.,1.) : 0.;
        Thrust+=(FullThrust*power*std::sqrt(rho)-Thrust)*(1.-std::exp(-2.5*dt));
        const double pitchCommand=std::clamp(u.AimY,0.,1.);
        Pitch=Approach(Pitch,pitchCommand*12.*authority,18.,dt);
        Roll=Approach(Roll,0.,90.*authority,dt);
        const double steering=disabled ? 0. : std::clamp(u.Yaw+u.AimX,-1.,1.);
        Heading=std::remainder(Heading+steering*std::min(Speed*2.2,34.)/(1.+Speed*Speed/500.)*dt,360.);
        const double cl=std::clamp(Tuning.ZeroLift+Tuning.LiftSlope*Pitch*Rad,-1.1,Tuning.MaximumLift);
        const double lift=pressure*cl*std::cos(Pitch*Rad)*std::cos(Roll*Rad);
        const double normal=std::max(0.,Gravity-lift-Thrust*std::sin(Pitch*Rad));
        const double drag=pressure*(0.042+0.073*cl*cl+(u.Gear ? 0.048 : 0.));
        const double friction=(0.23+6.7*std::clamp(u.Brake,0.,1.)
            +(Damage==Impact::Light ? 0.8 : disabled ? 3.0 : 0.))*normal/Gravity;
        Speed=std::max(0.,Speed+(Thrust*std::cos(Pitch*Rad)-drag-friction)*dt);
        X+=Speed*std::cos(Heading*Rad)*dt;
        Y+=Speed*std::sin(Heading*Rad)*dt;
        Z=ground; Path=VerticalSpeed=0.; Stalled=false;
        const double verticalAcceleration=lift+Thrust*std::sin(Pitch*Rad)-Gravity;
        if (!disabled && verticalAcceleration>0.) {
            Grounded=false;
            VerticalSpeed=verticalAcceleration*dt;
            Z+=VerticalSpeed*dt;
            Path=std::atan2(VerticalSpeed,Speed)/Rad;
        }
        return;
    }
    if (!AirStateValid) {
        // Unreal's positive roll lowers the right wing, opposite the
        // mathematical +X quaternion convention used by this integrator.
        const double y=Heading*Rad/2, p=Pitch*Rad/2, r=-Roll*Rad/2;
        const double cy=cos(y),sy=sin(y),cp=cos(p),sp=sin(p),cr=cos(r),sr=sin(r);
        Qw=cy*cp*cr-sy*sp*sr; Qx=cy*cp*sr+sy*sp*cr;
        Qy=-cy*sp*cr+sy*cp*sr; Qz=sy*cp*cr+cy*sp*sr;
        Vx=Speed*cos(Path*Rad)*cos(Heading*Rad); Vy=Speed*cos(Path*Rad)*sin(Heading*Rad); Vz=Speed*sin(Path*Rad);
        RollRate=PitchRate=YawRate=0; AirStateValid=true;
    }
    const Vec q{Qx,Qy,Qz};
    const auto rotate=[&](Vec a){Vec t=cross(q,a)*2.;return a+t*Qw+cross(q,t);};
    const Vec forward=rotate({1,0,0}), right=rotate({0,1,0}), up=rotate({0,0,1});
    Vec vel{Vx,Vy,Vz}; const double speed=std::sqrt(dot(vel,vel));
    const Vec flow=speed>0.01 ? vel*(1.0/speed) : forward;
    const double fwd=dot(vel,forward), lateral=dot(vel,right), vertical=dot(vel,up);
    // atan2 retains the quadrant in reverse flight and avoids inventing forward speed.
    const double aoa=std::atan2(-vertical,fwd);
    const double sideslip=std::atan2(lateral,std::hypot(fwd,vertical));
    const double density=std::exp(-std::max(Z,0.)/9000.);
    const double pressure=LiftFactor*speed*speed*density;
    const double authority=std::clamp(pressure/10.,0.,1.);
    // Simplified angular accelerations combine control, aerodynamic stability and
    // rate damping. Coefficients include effective inverse inertia; they are
    // gameplay tuning values rather than a validated aircraft inertia tensor.
    RollRate += (Tuning.RollMoment*std::clamp(u.AimX,-1.,1.)*authority
                 - Tuning.RollDamping*RollRate*authority)*dt;
    PitchRate += (Tuning.PitchMoment*std::clamp(u.AimY,-1.,1.)*authority
                  - Tuning.PitchDamping*PitchRate*authority
                  - Tuning.PitchStability*aoa*authority)*dt;
    YawRate += (Tuning.YawMoment*std::clamp(u.Yaw,-1.,1.)*authority
                - Tuning.YawDamping*YawRate*authority
                - Tuning.SideslipStability*sideslip*authority)*dt;
    // Integrate body angular velocity with q'=1/2 q omega. Nose-up is -Y.
    const double ax=-RollRate, ay=-PitchRate, az=YawRate;
    const double nw=Qw+0.5*(-Qx*ax-Qy*ay-Qz*az)*dt;
    const double nx=Qx+0.5*(Qw*ax+Qy*az-Qz*ay)*dt;
    const double ny=Qy+0.5*(Qw*ay-Qx*az+Qz*ax)*dt;
    const double nz=Qz+0.5*(Qw*az+Qx*ay-Qy*ax)*dt;
    const double norm=std::sqrt(nw*nw+nx*nx+ny*ny+nz*nz);
    Qw=nw/norm; Qx=nx/norm; Qy=ny/norm; Qz=nz/norm;
    const double power=u.Engine && Damage!=Impact::Heavy ? std::clamp(u.Throttle,0.,1.) : 0.;
    Thrust+=(FullThrust*power*std::sqrt(density)-Thrust)*(1-std::exp(-dt*2.5));
    const double absAoA=std::abs(aoa);
    // Stall is aerodynamic separation, not synonymous with low airspeed.
    if (absAoA > Tuning.StallEnter) Stalled=true;
    else if (absAoA < Tuning.StallRecover) Stalled=false;
    double cl=std::clamp(Tuning.ZeroLift+Tuning.LiftSlope*aoa,-1.1,Tuning.MaximumLift);
    // Blend the attached-flow curve towards a simple flat-plate approximation
    // in deep stall. This avoids full positive lift in reverse flight.
    const double separated=std::clamp((absAoA-Tuning.StallEnter)*Tuning.StallLoss,0.,1.);
    cl = cl*(1.-separated) + 1.1*std::sin(2.*aoa)*separated;
    Vec liftDir=up-flow*dot(up,flow); const double liftNorm=std::sqrt(dot(liftDir,liftDir));
    if(liftNorm>0.001) liftDir=liftDir*(1./liftNorm);
    const double drag=pressure*(0.042+0.073*cl*cl+(u.Gear?0.048:0.)
                                 + separated*1.2*std::sin(aoa)*std::sin(aoa));
    const Vec acc=forward*Thrust + liftDir*(pressure*cl) - flow*drag - right*(lateral*0.15*authority) + Vec{0,0,-Gravity};
    vel=vel+acc*dt; Vx=vel.x;Vy=vel.y;Vz=vel.z; Speed=std::sqrt(dot(vel,vel));
    X+=Vx*dt;Y+=Vy*dt;Z+=Vz*dt;VerticalSpeed=Vz;
    Path=std::atan2(Vz,std::hypot(Vx,Vy))/Rad;
    const Vec q2{Qx,Qy,Qz}; const auto rot2=[&](Vec a){Vec t=cross(q2,a)*2.;return a+t*Qw+cross(q2,t);};
    const Vec f=rot2({1,0,0}), rr=rot2({0,1,0}), uu=rot2({0,0,1});
    Heading=std::atan2(f.y,f.x)/Rad; Pitch=std::asin(std::clamp(f.z,-1.,1.))/Rad; Roll=-std::atan2(rr.z,uu.z)/Rad;
    if(Z<=ground && Vz<=0){
       TouchdownVz=Vz;
       if(!u.Gear || Vz < -12 || std::abs(Roll)>16) Damage=Impact::Critical;
       else if(Vz < -6.5) Damage=Impact::Heavy;
       else if(Vz < -3.5 && Damage==Impact::Normal) Damage=Impact::Light;
       Crashed=Damage==Impact::Critical; Grounded=true; AirStateValid=false; Z=ground; VerticalSpeed=Path=0;
       // The inelastic runway constraint removes the vertical velocity component.
       Speed=std::hypot(Vx,Vy); Vz=0.;
       if(Crashed) Speed=Thrust=0; if(Damage==Impact::Heavy) Thrust=0;
    }
}
}
