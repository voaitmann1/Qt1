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
    return y[1-1];
}

double fRungeTest1RPE4(int n, double t, const double*y){
    return y[2-1];
}

void TestRungeSimple(){
    double V=4/sqrt(2)*2.0,//4,//20,
           AngleDeg=45,//30,
           g=9.81,
           Tfin0=2,
           dt0=0.1,
           H=6,
           Tfin=2, dt=0.1, tCur=0;
    ODEFunc fArray[]={fRungeTest1RPE1, fRungeTest1RPE2, fRungeTest1RPE3, fRungeTest1RPE4};
    std::cout<<"Testing RungeKutta method UDE integrating"<<std::endl;
    std::cout<<"Corp thrown by angle to horisont, V="<<V<<" AngleDeg="<<AngleDeg<<std::endl;
    std::cout<<"t0="<<Tfin<<" dt=h="<<dt<<std::endl;
    std::cout<<"Ini sys of 2nd order:"<<std::endl;
    std::cout<<"d2y/dt2=G"<<std::endl;
    std::cout<<"d2x/dt2=0"<<std::endl;
    std::cout<<"Eqv sys of 1st order:"<<std::endl;
    std::cout<<"dVy/dt=-G/m=-g"<<std::endl;
    std::cout<<"dVx/dt=0"<<std::endl;
    std::cout<<"dx/dt=Vx"<<std::endl;
    std::cout<<"dy/dt=Vy"<<std::endl;
    std::cout<<"Solution:"<<std::endl;
    double Vy, Vx, Y, X;
    int Q=2*2, StepN=0;
    std::vector<double>yr, yr0;
    double ymin, ymax;
    //double*y=new double[Q];
    std::cout<<"Vars Zug are: Vy, Vx, y, x"<<std::endl;
    Vy=V*sin(AngleDeg*M_PI/180);
    Vx=V*cos(AngleDeg*M_PI/180);
    Y=H;
    X=0;
    yr.push_back(Vy);
    yr.push_back(Vx);
    yr.push_back(Y);
    yr.push_back(X);
    ymin=Y;
    ymax=X;
    //
    //std::vector<double> RungeFull(      int Q, double*y, ODEFunc*fArray, double h, double t0, double t);
    //RungeFull(                                Q,        y,         fArray, dt,               0,     Tfin);
    std::cout<<"StepN"<<StepN<<" tCur="<<tCur<<" Vy="<<yr[1-1]<<" Vx="<<yr[2-1]<<" y="<<yr[3-1]<<" x="<<yr[4-1]<<std::endl;
    for(StepN=1; StepN<=20; StepN++){
        tCur+=dt;
        //yr0=yr;
        yr=RungeSingleStep(Q, yr.data(), fArray, dt, tCur);
        Vy=yr[1-1];
        Vx=yr[2-1];
        Y =yr[3-1];
        X =yr[4-1];
        std::cout<<"StepN"<<StepN<<" tCur="<<tCur<<" Vy="<<Vy<<" Vx="<<Vx<<" y="<<Y<<" x="<<X<<std::endl;
        if(Y<ymin){
            ymin=Y;
        }
        if(Y>ymax){
            ymax=Y;
        }
    }
    std::cout<<std::endl;
    std::cout<<"SingleProcess result:"<<std::endl;
    StepN=0;
    tCur=0;
    Vy=V*sin(AngleDeg*M_PI/180);
    Vx=V*cos(AngleDeg*M_PI/180);
    Y=H;
    X=0;
    yr.clear();
    yr.push_back(Vy);
    yr.push_back(Vx);
    yr.push_back(Y);
    yr.push_back(X);
    std::cout<<"StepN"<<StepN<<" t="<<Tfin<<" Vy="<<Vy<<" Vx="<<Vx<<" y="<<Y<<" x="<<X<<std::endl;
    yr=RungeFull(Q, yr.data(), fArray, dt0, tCur, Tfin);
    Vy=yr[1-1];
    Vx=yr[2-1];
    Y =yr[3-1];
    X =yr[4-1];
    std::cout<<" t="<<Tfin<<" Vy="<<Vy<<" Vx="<<Vx<<" y="<<Y<<" x="<<X<<std::endl;
}//

void TestPolynomialEqsPowerFrom2To4(){
    std::cout<<"Testing equations: generation and solving"<<std::endl;
    std::vector<double>ReX, C, ImX;
    int order, ErrN;
    double cc;
    ReX.push_back(5);
    ReX.push_back(6);
    ReX.push_back(7);
    ReX.push_back(4);
    order=ReX.size();
    std::cout<<"Equation of "<<order<<": "<<std::endl;
    std::cout<<"Let roots be:"<<std::endl;
    for(int i=1; i<=order-1; i++){
        std::cout<<ReX[i-1];
        std::cout<<"; ";
    }
    std::cout<<ReX[order-1]<<std::endl;
    //
    std::cout<<"Generating equation:"<<std::endl;
    //
    C=PolynomeEqGenerator(ReX.data(), ReX.size());
    //
    ReX.clear();
    //
    for(int ordN=order; ordN>=0; ordN--){
        cc=C[ordN];
        if(C[ordN]!=0){
            if(cc>=0 && ordN<order){
                std::cout<<" + ";
            }
            if(C[ordN-1]!=1.0){
                std::cout<<cc;
            }
            if(ordN>=1){
                std::cout<<"X";
                if(ordN>=2){
                    std::cout<<"^"<<ordN;
                }
            }
        }
    }
    std::cout<<" = 0 "<<std::endl;
    //
    std::cout<<"Solving equation:"<<std::endl;
    //
    switch(order){
        case 2:
            EquationQuadratic(C.data(), ReX, ImX);//works well
            //EquationQuadratic(C, ReX, ImX);//works well
        break;
        case 3:
            EquationCubic(C.data(), ReX, ImX);
        break;
        case 4:
            ErrN=EquationOf4thPower(C.data(), ReX, ImX);
        break;
    }
    //
    std::cout<<"Answer:"<<std::endl;
    //
    for(int i=1; i<=order; i++){
        std::cout<<i<<") ReX="<<ReX[i-1]<<"; ImX="<<ImX[i-1]<<std::endl;
    }
}

void TestPolynomialEqsPowerFrom2To4_AsClass(){
    std::cout<<"Testing equations: generation and solving - As class"<<std::endl;
    PolyEq eqn;
    std::vector<double>ReX, C, ImX;
    int order, ErrN;
    double cc;
    ReX.push_back(5);
    ReX.push_back(6);
    ReX.push_back(7);
    ReX.push_back(4);
    order=ReX.size();
    std::cout<<"Generating equation of "<<order<<" power, whish has roots:"<<std::endl;
    for(int i=1; i<=order; i++){
        std::cout<<ReX[i-1]<<"; ";
    }
    std::cout<<std::endl;
    //
    eqn.SetEquationAndCalcSolution(ReX.data(), ReX.size(), false);
    std::cout<<"Equation generated:"<<std::endl;
    std::cout<<eqn.EquationToString().toStdString()<<std::endl;
    std::cout<<"Answer:"<<std::endl;
    ReX.clear();
    ImX.clear();
    C.clear();
    eqn.GetRoots(ReX, ImX);
    //
    for(int i=1; i<=order; i++){
        std::cout<<i<<") ReX="<<ReX[i-1]<<"; ImX="<<ImX[i-1]<<std::endl;
    }
    std::cout<<eqn.SolutionToString().toStdString()<<std::endl;
    //
    std::cout<<std::endl<<"Solving 2nd equation of "<<order<<" power, whish has coefs:"<<std::endl;
    C.clear();
    //C.push_back(1);
    //C.push_back(-22);
    //C.push_back(179);
    //C.push_back(-638);
    //C.push_back(840);
    //
    C.push_back(840);
    C.push_back(-638);
    C.push_back(179);
    C.push_back(-22);
    C.push_back(1);
    eqn.SetEquationAndCalcSolution(C.data(), C.size());
    std::cout<<"Equation given:"<<std::endl;
    std::cout<<eqn.EquationToString().toStdString()<<std::endl;
    std::cout<<"Answer:"<<std::endl;
    ReX.clear();
    ImX.clear();
    C.clear();
    eqn.GetRoots(ReX, ImX);
    //
    for(int i=1; i<=order; i++){
        std::cout<<i<<") ReX="<<ReX[i-1]<<"; ImX="<<ImX[i-1]<<std::endl;
    }
    std::cout<<eqn.SolutionToString().toStdString()<<std::endl;
    //
    std::cout<<std::endl<<"Solving 3rd equation of "<<order<<" power, whish has coefs:"<<std::endl;
    C.clear();
    C.push_back(1);
    C.push_back(-22);
    C.push_back(179);
    C.push_back(-638);
    C.push_back(840);
    //
    //C.push_back(840);
    //C.push_back(-638);
    //C.push_back(179);
    //C.push_back(-22);
    //C.push_back(1);
    eqn.SetEquationAndCalcSolution(C.data(), C.size());
    std::cout<<"Equation given:"<<std::endl;
    std::cout<<eqn.EquationToString().toStdString()<<std::endl;
    std::cout<<"Answer:"<<std::endl;
    ReX.clear();
    ImX.clear();
    C.clear();
    eqn.GetRoots(ReX, ImX);
    //
    for(int i=1; i<=order; i++){
        std::cout<<i<<") ReX="<<ReX[i-1]<<"; ImX="<<ImX[i-1]<<std::endl;
    }
    std::cout<<eqn.SolutionToString().toStdString()<<std::endl;
    //
    order=3;
    ReX.clear();
    ImX.clear();
    C.clear();
    std::cout<<std::endl<<"Solving 4th equation of "<<order<<" power, by its functions, working with data not only of class, but also external:"<<std::endl;
    std::cout<<"Equation of 3th power: X^3+3*X^2+3*X+1=0"<<std::endl;
    eqn.EquationCubic(1, 3, 3, 1, ReX, ImX);
    std::cout<<"Answer:"<<std::endl;
    for(int i=1; i<=order; i++){
        std::cout<<i<<") ReX="<<ReX[i-1]<<"; ImX="<<ImX[i-1]<<std::endl;
    }
    //
    order=4;
    ReX.clear();
    ImX.clear();
    C.clear();
    std::cout<<std::endl<<"Solving 5th equation of "<<order<<" power, by its functions, working with data not only of class, but also external:"<<std::endl;
    std::cout<<"Equation of 4th power: X^4 + 20*X^3 + 1*X^2 + 10*X + 180 =0"<<std::endl;
    eqn.EquationOf4thPower(1, 20, 1, 10, 180, ReX, ImX);
    std::cout<<"Answer:"<<std::endl;
    for(int i=1; i<=order; i++){
        std::cout<<i<<") ReX="<<ReX[i-1]<<"; ImX="<<ImX[i-1]<<std::endl;
    }
}

void TestComplexNum(){
    double k=20;
    ComplexNum x1(3, 2), x2(4,-1);
    std::cout<<"x1="<<x1.ToString().toStdString()<<" x2="<<x2.ToString().toStdString()<<" k="<<FloatToStr(k).toStdString()<<std::endl;
    ComplexNum
        ya=x1+x2,
        ys=x1-x2,
        ym=x1*x2,
        ymr1=x1*k,
        ymr2=k*x2,
        yd=x1/x2;
    //x1/=x2;
    //std::cout<<"x1="<<x1.ToString().toStdString()<<" x2="<<x2.ToString().toStdString()<<" k="<<FloatToStr(k).toStdString()<<std::endl;
    std::cout<<"ya=x1+x2="<<ya.ToString().toStdString()<<std::endl;
    std::cout<<"ys=x1-x2="<<ys.ToString().toStdString()<<std::endl;
    std::cout<<"ym=x1*x2="<<ym.ToString().toStdString()<<std::endl;
    std::cout<<"yd=x1/x2="<<yd.ToString().toStdString()<<std::endl;
    std::cout<<"ymr1=x1*k="<<ymr1.ToString().toStdString()<<std::endl;
    std::cout<<"ymr2=k*x2="<<ymr2.ToString().toStdString()<<std::endl;
    x1/=x2;
    std::cout<<"x1/=x2="<<x1.ToString().toStdString()<<std::endl;
}


void TestFlutterModel_SingleIsolatedBladeNoFriction_part1(){
    bool b;
    Flutter_IsolatedBladeNoFriction_Data data(b);
}
