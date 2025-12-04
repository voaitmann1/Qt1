#include "tests1.h"

//tests1::tests1()
//{
//
//}

double fRungeTest1RPE1(int n, double t, const double*y){
    double g=9.81;
    return -g;
}

double fRungeTest1RPE2(int n, double t, const double*y){
    return 0;
}

double fRungeTest1RPE3(int n, double t, const double*y){
    return 0;
}

double fRungeTest1RPE4(int n, double t, const double*y){
    return 0;
}

void TestRungeSimple(){
    double V=20, AngleDeg=30, g=9.81, Tfin0=10, dt0=0.25, Tfin=10, dt=0.25;
    ODEFunc fArray[]={fRungeTest1RPE1, fRungeTest1RPE2, fRungeTest1RPE3, fRungeTest1RPE4};
    std::cout<<"Testing RungeKutta method UDE integrating"<<std::endl;
    std::cout<<"Corp thrown by angle to horisont, V="<<V<<" AngleDeg="<<AngleDeg<<std::endl;
    std::cout<<"Ini sys of 2nd order:"<<std::endl;
    std::cout<<"d2y/dt2=G"<<std::endl;
    std::cout<<"d2x/dt2=0"<<std::endl;
    std::cout<<"Eqv sys of 1st order:"<<std::endl;
    std::cout<<"dVy/dt=-G/m=-g"<<std::endl;
    std::cout<<"dVx/dt=0"<<std::endl;
    std::cout<<"dx/dt=Vx"<<std::endl;
    std::cout<<"dy/dt=Vy"<<std::endl;
    std::cout<<"Solution:"<<std::endl;

}
