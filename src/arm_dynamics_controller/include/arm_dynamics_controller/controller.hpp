#pragma once
#include "arm_pd_controller/controller.hpp"
#include <array>
namespace arm_controller {
struct DynamicsModel
{
    GravityModel gravity{Joints{0.246127,0.352242,0.590735},
        Joints{0.149983,0.240000,0.033667},
        Joints{0.000420,-0.005204,-0.005644},9.81};
    Joints inertia_com_kg_m2{0.004571,0.001000,0.000685};
};

// Historical implementation: 38286b4 control_math.cpp, Jacobian mass matrix.
// q is radians internally; all public motion inputs remain degrees.
inline Eigen::Matrix3d massMatrixRadians(const Joints& q,const DynamicsModel& model) {
    constexpr double lengths[2]={0.320,0.240};
    std::array<Eigen::Vector2d,3> origins{Eigen::Vector2d::Zero(),Eigen::Vector2d::Zero(),Eigen::Vector2d::Zero()};
    Joints phi;
    for(int i=0;i<3;++i) {
        phi(i)=q.head(i+1).sum();
        if(i>0) origins[i]=origins[i-1]+lengths[i-1]*Eigen::Vector2d(std::cos(phi(i-1)),std::sin(phi(i-1)));
    }
    Eigen::Matrix3d mass=Eigen::Matrix3d::Zero();
    for(int i=0;i<3;++i) {
        const double c=std::cos(phi(i)),s=std::sin(phi(i));
        const Eigen::Vector2d center=origins[i]+Eigen::Vector2d(
            c*model.gravity.com_along_m(i)-s*model.gravity.com_offset_m(i),
            s*model.gravity.com_along_m(i)+c*model.gravity.com_offset_m(i));
        Eigen::Matrix<double,2,3> jv=Eigen::Matrix<double,2,3>::Zero();
        Joints jw=Joints::Zero();
        for(int j=0;j<=i;++j) {
            const Eigen::Vector2d arm=center-origins[j];
            jv.col(j)=Eigen::Vector2d(-arm.y(),arm.x());jw(j)=1;
        }
        mass+=model.gravity.mass_kg(i)*jv.transpose()*jv+
            model.inertia_com_kg_m2(i)*jw*jw.transpose();
    }
    return mass;
}
inline Joints inverseDynamics(const Joints& qdeg,const Joints& dqdeg,
                              const Joints& ddqdeg,const DynamicsModel& model) {
    constexpr double rad=3.14159265358979323846/180.0;
    const Joints q=qdeg*rad,v=dqdeg*rad;
    std::array<Eigen::Matrix3d,3> derivative;
    constexpr double h=1e-6;
    for(int k=0;k<3;++k) {
        Joints plus=q,minus=q;plus(k)+=h;minus(k)-=h;
        derivative[k]=(massMatrixRadians(plus,model)-massMatrixRadians(minus,model))/(2*h);
    }
    Joints cv=Joints::Zero();
    for(int i=0;i<3;++i) for(int j=0;j<3;++j) for(int k=0;k<3;++k)
        cv(i)+=.5*(derivative[k](i,j)+derivative[j](i,k)-derivative[i](j,k))*v(j)*v(k);
    return massMatrixRadians(q,model)*(ddqdeg*rad)+cv+gravityTorque(qdeg,model.gravity);
}
namespace dynamics {
struct Settings { DynamicsModel model; Joints kp,kd; double velocity_filter_alpha; };
class Controller {
    Joints filtered_velocity_=Joints::Zero();
    bool initialized_=false;
public:
    void reset() { initialized_=false; }
    void reset(const Joints& velocity) { filtered_velocity_=velocity;initialized_=true; }
    // Pure joint torque: M(q)*(qdd_ref+Kp*e+Kd*edot)+C(q,qd)+G(q).
    // No MIT velocity offset, no native damping, no duplicated friction.
    Joints update(const Joints& q,const Joints& velocity,const Reference& ref,
                  const Settings& s,double blend) {
        if(!initialized_) reset(velocity);
        else filtered_velocity_+=s.velocity_filter_alpha*(velocity-filtered_velocity_);
        const Joints u=ref.acceleration+s.kp.cwiseProduct(ref.position-q)+
            s.kd.cwiseProduct(ref.velocity-filtered_velocity_);
        return blend*inverseDynamics(q,filtered_velocity_,u,s.model);
    }
};
}
}
