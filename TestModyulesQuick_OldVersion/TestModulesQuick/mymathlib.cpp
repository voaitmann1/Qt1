#include "mymathlib.h"

//MyMathLib::MyMathLib()
//{

//}

//const double PI= 3.1415927;

TPosInSucc PosInSucc1(double*X, int Q, double x, double eps){
    TPosInSucc pos;
    MathApprox appr(eps);
    pos.isLess=false;
    pos.isGreater=false;
    pos.isWithin-false;
    pos.EqualN=0;
    pos.lessN=0;
    //
    if(x<X[1-1]){
        pos.isLess=true;
    }else if(x>X[Q-1]){
       pos.isGreater=true;
    }else{
        pos.isWithin=true;
        for(int i=1; i<=Q; i++){
            if(appr.ET(X[i-1], x)){
                pos.EqualN=i;
                break;
            }
        }
        if(pos.EqualN==0){
            for(int i=1; i<=Q-1; i++){
                if(appr.LT(X[i-1], x) && appr.GT(X[i+1-1], x)){
                    pos.lessN=i;
                    break;
                }
            }
        }
    }
    return pos;
}

TPosInSucc PosInSucc(std::vector<double>X, double x, double eps){
    TPosInSucc pos;
    MathApprox appr(eps);
    int Q=X.size();
    pos.isLess=false;
    pos.isGreater=false;
    pos.isWithin-false;
    pos.EqualN=0;
    pos.lessN=0;
    //
    if(x<X[1-1]){
        pos.isLess=true;
    }else if(x>X[Q-1]){
       pos.isGreater=true;
    }else{
        pos.isWithin=true;
        for(int i=1; i<=Q; i++){
            if(appr.ET(X[i-1], x)){
                pos.EqualN=i;
                break;
            }
        }
        if(pos.EqualN==0){
            for(int i=1; i<=Q-1; i++){
                if(appr.LT(X[i-1], x) && appr.GT(X[i+1-1], x)){
                    pos.lessN=i;
                    break;
                }
            }
        }
    }
    return pos;
}

double LinInterp(double*X, double*Y, int Q, double x, double eps){
    TPosInSucc pos=PosInSucc1(X, Q, x, eps);
    double y=0, y1, y2, x1, x2, k;
    if(pos.EqualN>0){
        y=Y[pos.EqualN-1];
    }else{
        if(pos.isLess){
            x1=X[1-1];
            x2=X[2-1];
            y1=Y[1-1];
            y2=Y[2-1];
        }else if(pos.isGreater){
            x1=X[Q-1-1];
            x2=X[Q-1];
            y1=Y[Q-1-1];
            y2=Y[Q-1];
        }else if(pos.lessN>0){
            x1=X[pos.lessN-1];
            x2=X[pos.lessN+1-1];
            y1=X[pos.lessN-1];
            y2=X[pos.lessN+1-1];
        }
        k=(y2-y1)/(x2-x1);
        y=k*(x-x1)+y1;
    }
    return y;
}

double LinInterp(std::vector<double>X, std::vector<double>Y, double x, double eps){
    int Q=X.size();
    TPosInSucc pos=PosInSucc(X, x, eps);
    double y=0, y1, y2, x1, x2, k;
    if(pos.EqualN>0){
        y=Y[pos.EqualN-1];
    }else{
        if(pos.isLess){
            x1=X[1-1];
            x2=X[2-1];
            y1=Y[1-1];
            y2=Y[2-1];
        }else if(pos.isGreater){
            x1=X[Q-1-1];
            x2=X[Q-1];
            y1=Y[Q-1-1];
            y2=Y[Q-1];
        }else if(pos.lessN>0){
            x1=X[pos.lessN-1];
            x2=X[pos.lessN+1-1];
            y1=X[pos.lessN-1];
            y2=X[pos.lessN+1-1];
        }
        k=(y2-y1)/(x2-x1);
        y=k*(x-x1)+y1;
    }
    return y;
}

double LinInterp2D(std::vector<std::vector<double>>Arr2D, std::vector<double>Xext, std::vector<double>Xine, double xe, double xi, double eps){
    TPosInSucc posExt=PosInSucc(Xext, xe, eps), posIne=PosInSucc(Xine, xi, eps);
    double y0, y;
    std::vector<double>X0, X, Y0, Y;
    int Q=Arr2D.size(), L=Arr2D[1-1].size();
    X=Xine;
    if(posExt.EqualN>0){
        Y=Arr2D[posExt.EqualN-1];
    }else{
        if(posExt.isLess){
            X0.clear();
            X0.push_back(Xext[1-1]);
            X0.push_back(Xext[2-1]);
            for(int i=1; i<=L; i++){
                Y0.clear();
                Y0.push_back(Arr2D[1-1][i-1]);
                Y0.push_back(Arr2D[2-1][i-1]);
                //
                y0=LinInterp(X0, Y0, xe, eps);
                Y.push_back(y0);
            }
        }else if(posExt.isGreater){
            X0.clear();
            X0.push_back(Xext[Q-1-1]);
            X0.push_back(Xext[Q-1]);
            for(int i=1; i<=L; i++){
                Y0.clear();
                Y0.push_back(Arr2D[Q-1-1][i-1]);
                Y0.push_back(Arr2D[Q-1][i-1]);
                //
                y0=LinInterp(X0, Y0, xe, eps);
                Y.push_back(y0);
            }
        }else if(posExt.lessN>0){
            X0.clear();
            X0.push_back(Xext[posExt.lessN-1]);
            X0.push_back(Xext[posExt.lessN+1-1]);
            for(int i=1; i<=L; i++){
                Y0.clear();
                Y0.push_back(Arr2D[posExt.lessN-1][i-1]);
                Y0.push_back(Arr2D[posExt.lessN+1-1][i-1]);
                //
                y0=LinInterp(X0, Y0, xe, eps);
                Y.push_back(y0);
            }
        }
        y=LinInterp(X, Y, xi, eps);
    }
    return y;
}

std::vector<double>GetSectionsBounds(double LB, double HB, int Q, bool QOfSectsNotSectsBounds=true){
    std::vector<double>Y;
    int QSects, QSectsBounds;
    double SectL, y;
    QSects = QOfSectsNotSectsBounds==true ? Q : Q-1;
    QSectsBounds=QSects+1;
    SectL=(HB-LB)/QSects;
    Y.push_back(LB);
    for(int SectBoundN=1; SectBoundN<=QSectsBounds; SectBoundN++){
        y=LB+SectL*(SectBoundN-1);
        if(SectBoundN>1 && SectBoundN<QSectsBounds){
            Y.push_back(y);
        }
    }
    Y.push_back(HB);
    return Y;
}


double Integr_Trapez_SimpleByElementsArray(std::vector<double>X, std::vector<double>Y){
    double ys=0, c1, c2, dx;
    int Q=Y.size();
    for(int i=1; i<=Q-1; i++){
        dx=X[i+1-1]-X[i-1];
        c1=(Y[i+1-1]+Y[i-1])/2;
        c2=c1*dx;
        ys+=c2;
    }
    return ys;
}

double Integr_Trapez_SimpleByElementsArray(double*X, double*Y, int Q){
    double ys=0, c1, c2, dx;
    //int Q=Y.size();
    for(int i=1; i<=Q-1; i++){
        dx=X[i+1-1]-X[i-1];
        c1=(Y[i+1-1]+Y[i-1])/2;
        c2=c1*dx;
        ys+=c2;
    }
    return ys;
}

//void CalcDigits(int num, int digits[], /*int&order,*/ int SysBase, bool AsInNum){
void CalcDigits(int num, int digits[], int&order, int SysBase, TValsShowHide*vsh){//, bool AsInNum){
    int digit, z;
    z=num>=0?num:-num;
    //if(z>SysBase)
    order=-1;
    writeln(vsh,"CalcDigits starts working. Try number "+IntToStr(z));
    while(z>=SysBase){
        order++;
        digit=z%SysBase;
        digits[order]=digit;
        writeln(vsh,"z="+IntToStr(z)+" > Sys base="+IntToStr(SysBase)+" => digit="+IntToStr(digit));
        z=(z-digit)/SysBase;
    }
    order++;
    digit=z;
    digits[order]=digit;
    writeln(vsh,"z="+IntToStr(z)+" > Sys base="+IntToStr(SysBase)+" => digit="+IntToStr(digit)+" order="+IntToStr(order));
}

double IntPower(double a, int b){
    double y=1;
    if(b>=0){
        for(int i=1; i<=b; i++){
            y*=a;
        }
    }else{
        for(int i=1; i<=b; i++){
            y/=a;
        }
    }
    return y;
}

int NaturalPower(int a, int b){
   int y=1;
   for(int i=1; i<=b; i++){
       y*=a;
   }
   return y;
}

QString ComplexNumberToString(double ReX, double ImX){
    QString s, sRe, sIm;
    sRe.setNum(ReX);
    sIm.setNum(ImX);
    if(ImX!=0){
        s+="(";
        s+=sRe;
        if(ImX>=0){
            s+=" + ";
        }
        s+=sIm;
        s+="*i)";
    }else{
        s=sRe;
    }
    return s;
}

//class TItersPrecision{
//public:
//    double precision;
//    int MaxQIters;
//    int Priority_1QI2Eps3And4Or;
TItersPrecision::TItersPrecision(double precision, int MaxQIters, int Priority_1QI2Eps3And4Or){
    this->precision=precision;
    this->MaxQIters=MaxQIters;
    this->Priority_1QI2Eps3And4Or=Priority_1QI2Eps3And4Or;
}
bool TItersPrecision::ContinieIterations(double precision, int QIters){
    bool contin=true;
    switch(this->Priority_1QI2Eps3And4Or){
        case 1:
            contin=(QIters>=this->MaxQIters);
        break;
        case 2:
            contin=(precision<=this->precision);
        break;
        case 3:
            contin=(QIters>=this->MaxQIters && QIters>=this->MaxQIters);
        break;
        case 4:
            contin=(QIters>=this->MaxQIters || QIters>=this->MaxQIters);
        break;
    }
    return contin;
}
//};

//class MathApprox{
//public:
//    double precision=1E-9;
    MathApprox::MathApprox(double precision){
        this->precision=precision;
    }
    bool MathApprox::ET(double x1, double x2){
        bool verdict=false;
        if(fabs(x1-x2)<this->precision){
            verdict=true;
        }
        return verdict;
    }
    bool MathApprox::GT(double x1, double x2){
        bool verdict=false;
        if(x1>x2 && fabs(x1-x2)>this->precision){
            verdict=true;
        }
        return verdict;
    }
    bool MathApprox::LT(double x1, double x2){
        bool verdict=false;
        if(x1<x2 && fabs(x2-x1)>this->precision){
            verdict=true;
        }
        return verdict;
    }
    bool MathApprox::NE(double x1, double x2){ return(!(this->ET(x1, x2)));}
    bool MathApprox::GE(double x1, double x2){ return(!(this->LT(x1, x2)));}
    bool MathApprox::LE(double x1, double x2){ return(!(this->GT(x1, x2)));}

    bool MathApprox::isPositive(double x){ return this->GT(x, 0); }
    bool MathApprox::isNegative(double x){ return this->LT(x, 0); }
    bool MathApprox::isZero(double x){ return this->ET(x, 0); }
    bool MathApprox::isNonZero(double x){ return this->NE(x, 0); }

    //

    bool fApprET(double x1, double x2, double precision){
        bool verdict=false;
        if(fabs(x1-x2)<precision){
            verdict=true;
        }
        return verdict;
    }
    bool fApprGT(double x1, double x2, double precision){
        bool verdict=false;
        if(x1>x2 && fabs(x1-x2)>precision){
            verdict=true;
        }
        return verdict;
    }
    bool fApprLT(double x1, double x2, double precision){
        bool verdict=false;
        if(x1<x2 && fabs(x2-x1)>precision){
            verdict=true;
        }
        return verdict;
    }
    bool fApprNE(double x1, double x2, double precision){ return(!(fApprET(x1, x2, precision))); }
    bool fApprGE(double x1, double x2, double precision){ return(!(fApprLT(x1, x2, precision))); }
    bool fApprLE(double x1, double x2, double precision){ return(!(fApprGT(x1, x2, precision))); }
    //
    bool fApprPositive(double x, double precision){ return(!(fApprGT(x, 0, precision))); }
    bool fApprNegative(double x, double precision){ return(!(fApprLT(x, 0, precision))); }
    bool fApprZero(double x, double precision){ return(!(fApprET(x, 0, precision))); }
    bool fApprNonZero(double x, double precision){ return(!(fApprNE(x, 0, precision))); }


    void EquationQuadratic(std::vector<double>C, std::vector<double>&ReX, std::vector<double>&ImX){
        double a, b, c, d, re_x, im_x;
        ReX.clear();
        ImX.clear();
        a=C[2];
        b=C[1];
        c=C[0];
        d=b*b-4*a*c;
        if(a!=0){
            if(d<0){
                re_x=-b/2/a;
                ReX.push_back(re_x);
                ReX.push_back(re_x);
                im_x=sqrt(-d)/2/a;
                ImX.push_back(-im_x);
                ImX.push_back(im_x);
            }
        }
    }
    void EquationQuadratic(double C[], std::vector<double>&ReX, std::vector<double>&ImX){
        double a, b, c;//, d, re_x, im_x;
        ReX.clear();
        ImX.clear();
        a=C[2];
        b=C[1];
        c=C[0];
        EquationQuadratic(a, b, c, ReX, ImX);
    }
    void EquationQuadratic(double BToA, double CToA, std::vector<double>&ReX, std::vector<double>&ImX){
        double a, b, c;//, d, re_x, im_x;
        ReX.clear();
        ImX.clear();
        a=1;
        b=BToA;
        c=CToA;
        EquationQuadratic(a, b, c, ReX, ImX);
    }
    void EquationQuadratic(double a, double b, double c, std::vector<double>&ReX, std::vector<double>&ImX){
        //double a, b, c;
        double d, re_x, im_x;
        ReX.clear();
        ImX.clear();
        //a=C[2];
        //b=C[1];
        //c=C[0];
        d=b*b-4*a*c;
        if(a!=0){
            if(d<0){
                re_x=-b/2/a;
                ReX.push_back(re_x);
                ReX.push_back(re_x);
                im_x=sqrt(-d)/2/a;
                ImX.push_back(-im_x);
                ImX.push_back(im_x);
            }else{
                re_x=(-b-sqrt(d))/2/a;
                ReX.push_back(re_x);
                re_x=(-b+sqrt(d))/2/a;
                ReX.push_back(re_x);
                ImX.push_back(0);
                ImX.push_back(0);
            }
        }
    }
    void EquationCubic(std::vector<double>C, std::vector<double>&ReX, std::vector<double>&ImX){
        double c3, c2, c1, c0;
        c0=C[0];
        c1=C[1];
        c2=C[2];
        c3=C[3];
        EquationCubic(c3, c2, c1, c0, ReX, ImX);
    }
    void EquationCubic(double C[], std::vector<double>&ReX, std::vector<double>&ImX){
        double c3, c2, c1, c0;
        c0=C[0];
        c1=C[1];
        c2=C[2];
        c3=C[3];
        EquationCubic(c3, c2, c1, c0, ReX, ImX);
    }
void EquationCubic(double c3, double c2, double c1, double c0, std::vector<double>&ReX, std::vector<double>&ImX){
    double d, re_x, im_x, Re1, Re2, Im2, Re3, Im3;
    //s=new string[6];
    //s[1-1]="c3="+c3.ToString()+" c2="+c2.ToString()+" c1="+c1.ToString()+" c0="+c0.ToString();
    double a, b, c, A, B, p, q, Q, alfa, CosAlfa, ReY1, ReY2, ReY3;
    a=c2/c3; b=c1/c3; c=c0/c3;
    p=-a*a/3+b;
    q=2*a*a*a/27-a*b/3+c;
    Q=p*p*p/27+q*q/4;
    B = 0;
    CosAlfa = 0;
    alfa = 0;
    A = 0;
    //s[2-1]="p="+p.ToString()+" q="+q.ToString()+" Q="+Q.ToString();
    if(Q<0){
       // s[3-1]="Equation has 3 real not equal roots";
        CosAlfa=-q/(2*sqrt(-(p/3)*(p/3)*(p/3)));
        alfa=acos(CosAlfa);
        ReY1 = 2.0 * sqrt(-(p / 3.0)) * cos(alfa / 3.0);
        ReY2 = 2 * sqrt(-(p / 3)) * cos(alfa / 3 + 2 *M_PI / 3);
        ReY3 = 2 * sqrt(-(p / 3)) * cos(alfa / 3 - 2 *M_PI / 3);
        Im2=0;
        Im3=0;
    }else{
        //if(Q>0)s[3-1]="Equation has 1 real and 2 complex roots";
        //else  s[3-1]="Equation has 3 real roots, min 2 of them are equal";
        if ((-q / 2 + sqrt(Q)) >= 0){
            A = pow((-q / 2 + sqrt(Q)), 1 / 3.0);
        }else{
            A = -pow(-(-q / 2 + sqrt(Q)), 1 / 3.0);
        }
        if ((-q / 2 - sqrt(Q)) >= 0){
            B = pow((-q / 2 - sqrt(Q)), 1 / 3.0);
        }else{
            B = -pow(-(-q / 2 - sqrt(Q)), 1 / 3.0);
        }
        ReY1=A+B;
        //Im1=0;
        ReY2=-(A+B)/2;
        Im2 = (A - B) / 2.0 * sqrt(3);
        ReY3=ReY2;
        Im3=-Im2;
    }
    //s[4-1]="-(p/3)*(p/3)*(p/3)="+(-(p/3)*(p/3)*(p/3)).ToString()+" ";
    //if(!(Q<0))s[4-1]+=" A="+A.ToString()+" B="+B.ToString();
    //else s[4-1]+=" can't calculate A & B ";
    //if (!(Q > 0)) s[4 - 1] += " Cos(alfa)= " + (CosAlfa).ToString() + " alfa=" + (alfa).ToString();
    //else s[4-1]+=" can't calculate cos & alfa ";
    //s[5 - 1] += " ReY1=" + (ReY1).ToString() + " ReY2=" + (ReY2).ToString() + " ReY3=" + (ReY3).ToString();
    Re1=ReY1-a/3;
    Re2=ReY2-a/3;
    Re3=ReY3-a/3;
    //s[6 - 1] += " Re1=" + (Re1).ToString() + " Re2=" + (Re2).ToString() + " Re3=" + (Re3).ToString();
    ReX.push_back(Re1);
    ImX.push_back(0);
    ReX.push_back(Re2);
    ImX.push_back(Im2);
    ReX.push_back(Re3);
    ImX.push_back(Im3);
}
void EquationCubic(double C2ToC3, double C1ToC3, double C0ToC3, std::vector<double>&ReX, std::vector<double>&ImX){

}

int EquationOf4thPower(std::vector<double>C, std::vector<double>&ReX, std::vector<double>&ImX){
    double c4, c3, c2, c1, c0;
    c0=C[0];
    c1=C[1];
    c2=C[2];
    c3=C[3];
    c4=C[4];
    int ErrN;
    ErrN= EquationOf4thPower(c4, c3, c2, c1, c0, ReX, ImX);
    return ErrN;
}
int EquationOf4thPower(double C[], std::vector<double>&ReX, std::vector<double>&ImX){
    double c4, c3, c2, c1, c0;
    c0=C[0];
    c1=C[1];
    c2=C[2];
    c3=C[3];
    c4=C[4];
    int ErrN;
    ErrN= EquationOf4thPower(c4, c3, c2, c1, c0, ReX, ImX);
    return ErrN;
}
int EquationOf4thPower(double C3To4, double C2To4, double C1To4, double C0To4, std::vector<double>&ReX, std::vector<double>&ImX){
    double c4, c3, c2, c1, c0;
    c0=C0To4;
    c1=C1To4;
    c2=C2To4;
    c3=C3To4;
    c4=1;
    int ErrN;
    ErrN= EquationOf4thPower(c4, c3, c2, c1, c0, ReX, ImX);
    return ErrN;
}
int EquationOf4thPower(double c4, double c3, double c2, double c1, double c0, std::vector<double>&ReX, std::vector<double>&ImX){
            double e2pD;
            bool AllRight=true;
            int ErrN=0;
            std::vector<double>ResolvRe, ResolvIm;
            std::vector<double> EqPow2N1Re, EqPow2N1Im, EqPow2N2Re,EqPow2N2Im;
            //string[] si=new string[27];
            //string []ResolveStr=null;
            double Re1, Im1, Re2, Im2, Re3, Im3, Re4, Im4;
            double ResolvC3, ResolvC2, ResolvC1, ResolvC0;//, CubicReRoot1;
            double Eq1C2,  Eq1C1, Eq1C0, Eq2C2,  Eq2C1, Eq2C0;
            double Root1Eq1Re1, Root1Eq1Im1, Root2Eq1Re2, Root2Eq1Im2,
               Root3Eq2Re1, Root3Eq2Im1, Root4Eq2Re2, Root4Eq2Im2,
               ResolvRe1, ResolvRe2, ResolvIm2, ResolvRe3, ResolvIm3;
            double p,q,r;
            double a=c3/c4, b=c2/c4, c=c1/c4, d=c0/c4;
            //
            e2pD = 0; ResolvRe1 = 0; ResolvRe2 = 0; ResolvIm2 = 0; ResolvRe3 = 0;
            ResolvIm3 = 0; Root3Eq2Re1 = 0; Root3Eq2Im1 = 0; Root4Eq2Re2 = 0; Root4Eq2Im2 = 0;
            Root1Eq1Re1 = 0; Root1Eq1Im1 = 0; Root2Eq1Re2 = 0; Root2Eq1Im2 = 0;
            //Root1Eq2Re1 = 0; Root1Eq2Im1 = 0; Root2Eq2Re2 = 0; Root2Eq2Im2 = 0;
            //
            p=b-3*a*a/8;
            q=a*a*a/8-a*b/2+c;
            r=-3*a*a*a*a/256+a*a*b/16-c*a/4+d;
            ResolvC3=2;
            ResolvC2=-p;
            ResolvC1=-2*r;
            ResolvC0=r*p-q*q/4;
            //si[1-1]="Supplementary Coefficients p="+p.ToString()+" q="+q.ToString()+" r="+r.ToString();
           // si[2-1]="Cubic resolvent: "+ResolvC3.ToString()+"*y^3+"+ResolvC2.ToString()+"*y^2+"+ResolvC1.ToString()+"*y+"+ResolvC0.ToString()+"=0";
            //CubicEquation(ResolvC3, ResolvC2, ResolvC1, ResolvC0, ref ReolvRe1, ref ResolvRe2, ref ResolvIm2, ref ResolvRe3, ref ResolvIm3, ref ResolveStr);
            EquationCubic(ResolvC3, ResolvC2, ResolvC1, ResolvC0, ResolvRe, ResolvIm);
            ResolvRe1=ResolvRe[1-1];
            ResolvRe2=ResolvRe[2-1];
            ResolvIm2=ResolvIm[2-1];
            ResolvRe3=ResolvRe[3-1];
            ResolvIm3=ResolvIm[3-1];
            //si[3-1]="1st Solution of Cubic Resolvent: "+ResolvRe1.ToString();
            //si[4-1]="Checking: "+(ResolvC3*ResolvRe1*ResolvRe1*ResolvRe1+ResolvC2*ResolvRe1*ResolvRe1+ResolvC1*ResolvRe1+ResolvC0).ToString();
            //si[5-1]=ResolveStr[1-1];
            //si[6-1]=ResolveStr[2-1];
            //    si[7-1]=ResolveStr[3-1];
            //si[8-1]=ResolveStr[4-1];
            //si[9-1]=ResolveStr[5-1];
            //    si[10-1]=ResolveStr[6-1];
            //si[11-1]="It was info from cubic resolvent. Now again equation of 4th power";
            if(ResolvRe1<=p/2){
                //MessageBox.Show("Equation can't be replaced by equivalent quadratic equations with real coefs!");
                AllRight=false;
                Root1Eq1Re1=666; Root1Eq1Im1=666; Root2Eq1Re2=666; Root2Eq1Im2=666;
                Root3Eq2Re1=666; Root3Eq2Im1=666; Root4Eq2Re2=666; Root4Eq2Im2=666;
                //si[12-1]="can't calculate the real coefs of equivalent cuadratic equations";
                //si[13-1]="2y1-p=2*"+ResolvRe1.ToString()+"-"+p.ToString()+"="+(2*ResolvRe1-p).ToString();
                //for(int i=14; i<=27; i++){
                //    si[14-1]=" ";
                //}
            }else{
                //si[12-1]="No problem with solution";
                Eq1C2=1;
                Eq1C1=-sqrt(2*ResolvRe1-p);
                Eq1C0 = q / (2 * sqrt(2 * ResolvRe1 - p)) + ResolvRe1;
                //si[13-1]="First quadratic equation: "+Eq1C2.ToString()+"*x^2+"+Eq1C1.ToString()+"*x+"+Eq1C0.ToString()+"=0";
                Eq2C2=Eq1C2;
                Eq2C1=-Eq1C1;
                Eq2C0=-q/(2*sqrt(2*ResolvRe1-p))+ResolvRe1;
                //si[14-1]="Second quadratic equation: "+Eq2C2.ToString()+"*x^2+"+Eq2C1.ToString()+"*x+"+Eq2C0.ToString()+"=0";
                //QuadraticEquation(Eq1C2, Eq1C1, Eq1C0, ref e2pD,  ref Root1Eq1Re1, ref Root1Eq1Im1, ref Root2Eq1Re2, ref Root2Eq1Im2);
                //QuadraticEquation(Eq2C2, Eq2C1, Eq2C0, ref e2pD,  ref Root3Eq2Re1, ref Root3Eq2Im1, ref Root4Eq2Re2, ref Root4Eq2Im2);
                EquationQuadratic(Eq1C2, Eq1C1, Eq1C0, EqPow2N1Re, EqPow2N1Im);
                EquationQuadratic(Eq2C2, Eq2C1, Eq2C0, EqPow2N2Re, EqPow2N2Im);
                Root1Eq1Re1=EqPow2N1Re[1-1];
                Root1Eq1Im1=EqPow2N1Im[1-1];
                Root2Eq1Re2=EqPow2N1Re[2-1];
                Root2Eq1Im2=EqPow2N1Im[2-1];
                //
                Root3Eq2Re1=EqPow2N2Re[1-1];
                Root3Eq2Im1=EqPow2N2Im[1-1];
                Root4Eq2Re2=EqPow2N2Re[2-1];
                Root4Eq2Im2=EqPow2N2Im[2-1];
                //si[15-1]="ANSWER:";
                //si[16-1]="1st Y: ";
                //if(Root1Eq1Im1==0){
                //    si[16-1]+=Root1Eq1Re1.ToString();
                //}else{
                //    si[16-1]+=Root1Eq1Re1.ToString()+"+i*"+Root1Eq1Im1.ToString();
                //}
                //si[17-1]="2nd Y: ";
                //if(Root2Eq1Im2==0){
                //    si[17-1]+=Root2Eq1Re2.ToString();
                //}else{
                //    si[17-1]+=Root2Eq1Re2.ToString()+"+i*"+Root2Eq1Im2.ToString();
                //}
                //si[18-1]="3rd Y: ";
                //if (Root3Eq2Im1 == 0)
                //{
                //    si[18 - 1] += Root3Eq2Re1.ToString();
                //}
                //else
                //{
                //    si[18 - 1] += Root3Eq2Re1.ToString() + "+i*" + Root3Eq2Im1.ToString();
                //}
                //si[19-1]="4th Y: ";
                //if(Root4Eq2Im2==0){
                //    si[19-1]+=Root4Eq2Re2.ToString();
                //}else{
                //    si[19-1]+=Root4Eq2Re2.ToString()+"+i*"+Root4Eq2Im2.ToString();
                //}
                //
                Root1Eq1Re1-=a/4;
                Root2Eq1Re2-=a/4;
                Root3Eq2Re1-=a/4;
                Root4Eq2Re2-=a/4;
                //si[20-1]="1st Root: ";
                //if(Root1Eq1Im1==0){
                //    si[20-1]+=Root1Eq1Re1.ToString();
                //}else{
                //    si[20-1]+=Root1Eq1Re1.ToString()+"+i*"+Root1Eq1Im1.ToString();
                //}
                //si[21-1]="2nd Root: ";
                //if(Root2Eq1Im2==0){
                //    si[21-1]+=Root2Eq1Re2.ToString();
                //}else{
                //    si[21 - 1] += Root2Eq1Re2.ToString() + "+i*" + Root2Eq1Im2.ToString();
                //}
                //si[22-1]="3rd Root: ";
                //if(Root3Eq2Im1==0){
                //    si[22 - 1] += Root3Eq2Re1.ToString();
                //}else{
                //    si[22-1]+=Root3Eq2Re1.ToString()+"+i*"+Root3Eq2Im1.ToString();
                //}
                //si[23-1]="4th Root: ";
                //if(Root4Eq2Im2==0){
                //    si[23-1]+=Root4Eq2Re2.ToString();
                //}else{
                //    si[23 - 1] += Root4Eq2Re2.ToString() + "+i*" + Root4Eq2Im2.ToString();
                //}
                //
                //if(Root1Eq1Im1==0){
                //    si[24-1]="Checking Root 1: "+(Root1Eq1Re1*Root1Eq1Re1*Root1Eq1Re1*Root1Eq1Re1+a*Root1Eq1Re1*Root1Eq1Re1*Root1Eq1Re1+b*Root1Eq1Re1*Root1Eq1Re1+c*Root1Eq1Re1+d).ToString();
                //}else{
                //    si[24-1]="  ";
                //}
                //if(Root2Eq1Im2==0){
                //    si[25 - 1] = "Checking Root 2: " + (Root2Eq1Re2 * Root2Eq1Re2 * Root2Eq1Re2 * Root2Eq1Re2 + a * Root2Eq1Re2 * Root2Eq1Re2 * Root2Eq1Re2 + b * Root2Eq1Re2 * Root2Eq1Re2 + c * Root2Eq1Re2 + d).ToString();
                //}else{
                //    si[25-1]="  ";
                //}
                //if(Root3Eq2Im1==0){
                //    si[26 - 1] = "Checking Root 3: " + (Root3Eq2Re1 * Root3Eq2Re1 * Root3Eq2Re1 * Root3Eq2Re1 + a * Root3Eq2Re1 * Root3Eq2Re1 * Root3Eq2Re1 + b * Root3Eq2Re1 * Root3Eq2Re1 + c * Root3Eq2Re1 + d).ToString();
                //}else{
                //    si[26-1]="  ";
                //}
                //if(Root4Eq2Im2==0){
                //    si[27 - 1] = "Checking Root 4: " + (Root4Eq2Re2 * Root4Eq2Re2 * Root4Eq2Re2 * Root4Eq2Re2 + a * Root4Eq2Re2 * Root4Eq2Re2 * Root4Eq2Re2 + b * Root4Eq2Re2 * Root4Eq2Re2 + c * Root4Eq2Re2 + d).ToString();
                //}else{
                //    si[27-1]="  ";
                //}
            }
            Re1=Root1Eq1Re1; Im1=Root1Eq1Im1; Re2=Root2Eq1Re2; Im2=Root2Eq1Im2;
            Re3=Root3Eq2Re1; Im3=Root3Eq2Im1; Re4=Root4Eq2Re2; Im4=Root4Eq2Im2;
            //s=si;
            ReX.push_back(Re1);
            ReX.push_back(Re2);
            ReX.push_back(Re3);
            ReX.push_back(Re4);
            ImX.push_back(Im1);
            ImX.push_back(Im2);
            ImX.push_back(Im3);
            ImX.push_back(Im4);
            if(AllRight)ErrN=0;
            return ErrN;
        }

//class PolyEq{
//       std::vector<double>C, ReX, ImX;
  //
PolyEq::PolyEq(){}
PolyEq::PolyEq(std::vector<double>C){
    this->SetEquationAndCalcSolution(C);
}
PolyEq::PolyEq(const PolyEq&obj){
    this->C=obj.C;
}
PolyEq::~PolyEq(){}
void PolyEq::Assign(const PolyEq&obj){
    this->C=obj.C;
    this->ReX=obj.ReX;
    this->ImX=obj.ImX;
}
PolyEq PolyEq::operator =(const PolyEq&obj){
    this->Assign(obj);
    return *this;
}
void PolyEq::SetEquationAndCalcSolution(std::vector<double>C){
    int Q=C.size(), order=Q-1;
    this->ReX.clear();
    this->ImX.clear();
    double val;
    int ErrN;
    switch(order){
        case 1:
            if(this->C[1]!=0){
                val=-this->C[1]/this->C[0];
                ReX.push_back(val);
                ImX.push_back(0);
            }
        break;
        case 2:
            EquationQuadratic(this->C, this->ReX, this->ImX);
        break;
        case 3:
            EquationCubic(this->C, this->ReX, this->ImX);
        break;
        case 4:
            ErrN=EquationOf4thPower(this->C, this->ReX, this->ImX);
        break;
    }
}
void PolyEq::StartGenerator(std::vector<double>ReX){
    int Q=ReX.size(), order=Q-0;
    double K=1,
           c11, c10,
           c22, c21, c20,
           c33, c32, c31, c30,
           c44, c43, c42, c41, c40,
           c55, c54, c53, c52, c51, c50;
    this->ReX=ReX;
    this->C.clear();
    this->ImX.clear();
    for(int i=1; i<=order; i++){
       this->ImX.push_back(0);
    }
    c11=K;
    c10=-ReX[1-1];
    //
    c20=ReX[1-1]*ReX[2-1];
    c21=-(ReX[1-1]+ReX[2-1]);
    c22=K;
    //
    c33 = K * 1;
    c32 = -K * (ReX[1 - 1] + ReX[2 - 1] + ReX[3 - 1]);
    c31 = K * (ReX[1 - 1] + ReX[2 - 1]) * +ReX[3 - 1] + ReX[1 - 1] * ReX[2 - 1];
    c30 = -K * (ReX[1 - 1] * ReX[2 - 1] * ReX[3 - 1]);
    //
    c44 = c33;
    c43 = c32 - ReX[4 - 1] * c33;
    c43 = -K * (ReX[1 - 1] + ReX[2 - 1] + ReX[3 - 1] + ReX[4 - 1]);
    c42 = c31 - ReX[4 - 1] * c32;
    c42 = K * ((ReX[1 - 1] + ReX[2 - 1]) * ReX[3 - 1] + ReX[1 - 1] * ReX[2 - 1] + ReX[4 - 1] * (ReX[1 - 1] + ReX[2 - 1] + ReX[3 - 1]));
    c41 = c30 - ReX[4 - 1] * c31;
    c40 = -ReX[4 - 1] * c30;
    c40 = K * ReX[1 - 1] * ReX[2 - 1] * ReX[3 - 1] * ReX[4 - 1];
    //try by analogy
    c55=c44;
    c54=c43-ReX[5-1]*c44;
    c53=c42-ReX[5-1]*c43;
    c52=c41-ReX[5-1]*c42;
    c51=c40-ReX[5-1]*c41;
    c50= K * ReX[1 - 1] * ReX[2 - 1] * ReX[3 - 1] * ReX[4 - 1]* ReX[5 - 1];
    //
    switch(order){
        case 1:
            if(c11!=0){
                this->ReX.push_back(-c10/c11);
                //this->ReX.push_back(c11);
                this->C.push_back(c10);
                this->C.push_back(c11);
            }
        break;
        case 2:
            if(c22>0){
                this->C.push_back(c20);
                this->C.push_back(c21);
                this->C.push_back(c22);
            }
        break;
        case 3:
            if(c33>0){
                this->C.push_back(c30);
                this->C.push_back(c31);
                this->C.push_back(c32);
                this->C.push_back(c33);
            }
        break;
        case 4:
            if(c44>0){
                this->C.push_back(c40);
                this->C.push_back(c41);
                this->C.push_back(c42);
                this->C.push_back(c43);
                this->C.push_back(c44);
            }
        break;
        case 5:

        break;
    }
    this->SetEquationAndCalcSolution(this->C);
}
std::vector<double> PolyEq::GetReX(){return this->ReX;}
std::vector<double> PolyEq::GetImX(){return this->ImX;}
std::vector<double> PolyEq::GetCoefs(){return this->C;}
void PolyEq::SetOrderAndClear(int order){
    this->ReX.clear();
    this->ImX.clear();
    this->C.clear();
    for(int i=1; i<order; i++){
        this->C.push_back(0);
        this->ReX.push_back(0);
        this->ImX.push_back(0);
    }
    this->C.push_back(0);
}
int PolyEq::GetOrder(){
    int order=0;
    order=this->ReX.size();
    return order;
}
QString PolyEq::EquationToString(){
    int powN, order=this->ReX.size(), Q=order+1;
    QString s="", sC, sPow, snum;
    double val, absVal;
    for(int i=0; i<=order; i++){
        powN=order-i;
        val=this->C[powN];
        absVal=fabs(val);
        //snum.setNum(absVal);
        snum.setNum(val);
        sPow.setNum(powN);
        if(val!=0){
            if(powN>1){//if(powN>0){
                if(powN<order){
                    if(val>=0){
                        s+="+";
                    }
                    s+=snum;
                    s+="*X^";
                    s+=sPow;
                }else{
                    s+=snum;
                    s+="*X^";
                    s+=sPow;
                }
        }else if(powN==1){
            if(powN<order){
                if(val>=0){
                    s+="+";
                }
                s+=snum;
                s+="*X";
                //s+="^";
                 //s+=sPow;
            }else{
                s+=snum;
                s+="*X";
                //s+="^";
                //s+=sPow;
            }
        }else{//nur free member
            if(val>=0){
                s+="+";
            }
            s+=snum;
            //s+="*X^";
            //s+=sPow;
            }
        }
    }
    s+="=0";
    return s;
}
std::string PolyEq::EquationToStdString(){
    std::string ss;
    QString qs;
    qs=this->EquationToString();
    ss=qs.toStdString();
    return ss;
}
QString PolyEq::SolutionToString(){
    QString ss, scur, sn;
    int order=this->ReX.size();
    for(int i=1; i<=order-1; i++){
        scur="";
        sn.setNum(i);
        scur="X["+sn+"]=";
        scur+=ComplexNumberToString(this->ReX[i-1], this->ImX[i-1]);
        ss+=scur;
        ss+="; ";
    }
    sn.setNum(order);
    scur="X["+sn+"]=";
    scur+=ComplexNumberToString(this->ReX[order-1], this->ImX[order-1]);
    ss+=scur;
    return ss;
}
std::string PolyEq::SolutionToToStdString(){
    std::string ss;
    QString qs;
    qs=this->SolutionToString();
    ss=qs.toStdString();
    return ss;
}


void LinearApproximation(double*X, double*Y, int Qini, double&a, double&b){
    double meanY=0, sumSquaredDiff=0, stdDevY;
    int Q;
    std::vector<double> newX, newY;
    double sumX=0;
    double sumY=0;
    double sumXY = 0.0;
    double sumX2 = 0.0;
    for(int i=1; i<=Qini; i++){
        meanY+=Y[i-1];
    }
    meanY/=Q;
    for(int i=1; i<=Qini; i++){
        sumSquaredDiff+=(Y[i-1]-meanY)*(Y[i-1]-meanY);
    }
    stdDevY = sqrt(sumSquaredDiff / Qini);
    const double threshold = 2.0 * stdDevY;
    for(int i=1; i<=Qini; i++){
        if(abs(Y[i] - meanY) <= threshold){
            newX.push_back(X[i-1]);
            newY.push_back(Y[i-1]);
        }
    }
    Q=newX.size();
    for(int i=1; i<=Q; i++){
        sumX+=newX[i-1];
        sumY+=newY[i-1];
        sumXY+=newX[i-1]*newY[i-1];
        sumX2+=newX[i-1]*newX[i-1];
    }
    a = (Q * sumXY - sumX * sumY) / (Q * sumX2 - sumX * sumX);
    b = (sumY - a * sumX) / Q;

}

void LinearApproximation(const std::vector<double>&X, const std::vector<double>&Y, double&a, double&b){
    double meanY, sumSquaredDiff;
    std::vector<double>X1=X, Y1=Y;
    int Q=X.size();
    if(X.size()!=Y.size() || X.empty()){
        //NOp
        a=0;
        b=0;
    }else{
        //void LinearApproximation(double*&X, double*Y, int Qini, double&a, double&b)
        LinearApproximation(X1.data(), Y1.data(), X.size(), a, b);
    }
}


double arctg2(double x, double y){
    double R=0, absval;
    int QuadrantN=0;
    if(x=0 && y!=0){

    }else if(y==0 &&x!=0){
        R=0;
    }else{
        if(x>0 && y>0){
            QuadrantN=1;
        }else if(x<0 && y>0){
            QuadrantN=2;
        }else if(x<0 && y<0){
            QuadrantN=3;
        }else if(x>0 && y<0){
            QuadrantN=4;
        }
        absval=fabs(y/x);
        switch(QuadrantN){
            case 1:
                R=absval;
            break;
            case 2:
                R=M_PI-absval;
            break;
            case 3:
                R=M_PI+absval;
            break;
            case 4:
                R=2*M_PI-absval;
            break;
        }
    }
    return R;
}

//-------------------------------------------------------------------------------------------------------------


//class ComplexNum{
//    double re, im;
//public:
    ComplexNum::ComplexNum(double re, double im){
        this->SetDecart(re, im);
    }

    ComplexNum::ComplexNum(const ComplexNum&obj){
        this->re=re;
        this->im=im;
    }

    void ComplexNum::Assign(const ComplexNum&obj){
        this->SetDecart(re, im);
    }

    ComplexNum::~ComplexNum(){}
    ComplexNum& ComplexNum::operator = (const ComplexNum&obj){
        this->Assign(obj);
        return(*(this));
    }

    double ComplexNum::SetDecart(double re, double im){
        this->re=re;
        this->im=im;
    }

    double ComplexNum::SetPolar(double fi, double r){
        this->re=r*cos(fi);
        this->im=r*sin(fi);
    }

    double ComplexNum::GetRe(){
        return this->re;
    }

    double ComplexNum::GetIm(){
        return this->im;
    }
    void ComplexNum::GetPolar(double&r, double&fi){
        r=sqrt(this->re*this->re + this->im*this->im);
        fi=arctg2(this->re, this->im);
    }

    double ComplexNum::GetFi(){
        double r=0, fi=0;
        this->GetPolar(r, fi);
        return fi;
    }

    double ComplexNum::GetR(){
        double r=0, fi=0;
        this->GetPolar(r, fi);
        return r;
    }
    void ComplexNum::ChangeRe(double val){
        this->re=val;
    }

    void ComplexNum::ChangeIm(double val){
        this->im=val;
    }
    void ComplexNum::ChangeFi(double val){
        double r=GetR();
        this->SetPolar(val, r);
    }
    ComplexNum ComplexNum::GetConjugated(){
        ComplexNum y(this->re, -this->im);
        return y;
    }

    void ComplexNum::ChangeR(double val){
        double fi=GetFi();
        this->SetPolar(fi, val);
    }
    ComplexNum& ComplexNum::operator + (const ComplexNum&obj){
        this->re+=obj.re;
        this->im+=obj.im;
        return*this;
    }

    ComplexNum& ComplexNum::operator - (const ComplexNum&obj){
        this->re-=obj.re;
        this->im-=obj.im;
        return*this;
    }
    ComplexNum& ComplexNum::operator * (const ComplexNum&obj){
        this->re = this->re * obj.re + this->im * obj.im;
        this->im = this->re * obj.im - this->im * obj.re;
        return*this;
    }
    ComplexNum& ComplexNum::operator / (const ComplexNum&obj){
        double denominator=this->re*this->re+this->im*this->im;
        this->re = this->re * obj.re - this->im * obj.im;
        this->im = this->re * obj.im + this->im * obj.re;
        this->re/=denominator;
        this->im/=denominator;
        return*this;
    }
    ComplexNum& ComplexNum::operator * (double val){
        this->re*=val;
        this->im*=val;
        return (*(this));
    }

    bool ComplexNum::operator == (const ComplexNum&obj){
        return (this->re == obj.re && this->im == obj.im);
    }

    bool ComplexNum::operator != (const ComplexNum&obj){
        return !(this->re == obj.re && this->im == obj.im);
    }

    bool ComplexNum::IsConjugated(const ComplexNum&obj){
        return(this->re==obj.re && this->im==-obj.im);
    }

//};



//============================================================================================================================


//};

   // class Matrix{
   //     double**y;
   //     int QLins, QCols;
   //     public:
Matrix_PS::Matrix_PS(int QLins, int QCols){
    std::cout<<"Matrix_PS constr (QL, QC) works"<<std::endl;
    this->Construct();
    this->SetSize(QLins, QCols);
}
Matrix_PS::Matrix_PS(double**y, int QLins, int QCols){
    std::cout<<"Matrix_PS constr (**dbl, QL, QC) works"<<std::endl;
    this->Construct();
    this->Set(y, QLins, QCols);
}
Matrix_PS::Matrix_PS(std::vector<std::vector<double>>y){
    std::cout<<"Matrix_PS constr (vector<<dbl>>, QL, QC) works"<<std::endl;
    this->Construct();
    this->Set(y);
}

Matrix_PS::Matrix_PS(double*y, int Q, bool ColOfVectorNotHorLine){
    std::cout<<"Matrix_PS constr (*dbl, Q, bool) works"<<std::endl;
    this->Construct();
    this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_PS::Matrix_PS(std::vector<double>y, bool ColOfVectorNotHorLine){
    std::cout<<"Matrix_PS constr (vector<dbl>,  bool) works"<<std::endl;
    this->Construct();
    this->Set(y, ColOfVectorNotHorLine);
}
Matrix_PS::Matrix_PS(double x, double y, double z){
    std::cout<<"Matrix_PS constr (x, y, z) works"<<std::endl;
    this->Construct();
    this->Set(x, y, z);
}
Matrix_PS::Matrix_PS(const Matrix_PS&obj){
    std::cout<<"Matrix_PS COPY constr works"<<std::endl;
    this->Construct();
    this->Assign(obj);
}
void Matrix_PS::Construct(){ this->SetNullIni(); }
void Matrix_PS::SetNull(){
    if(this->y!=NULL){
        for(int i=1; i<=this->QLins; i++){
            delete[] this->y[i-1];
        }
        delete[] this->y;
    }
    this->QLins=0;
    this->QCols=0;
}
void Matrix_PS::SetNullIni(){ this->y=NULL; this->QLins=0; this->QCols=0; }
Matrix_PS::~Matrix_PS(){
    std::cout<<"Matrix_PS Destructor works"<<std::endl;
    this->SetNull();
}
void Matrix_PS::Assign(const Matrix_PS&obj){
    this->SetNull();
    this->Set(obj.y, obj.QLins, obj.QCols);
}
Matrix_PS& Matrix_PS::operator = (const Matrix_PS&obj){
    this->Assign(obj);
    return*this;
}
void Matrix_PS::SetSize(int QLins, int QCols){
    double**z=NULL;
    int QLinsMin, QColsMin;
    if(this->QLins!=QLins || this->QCols!=QCols){
        z=new double*[QLins];
        for(int i=1; i<=QLins; i++){
            z[i-1]=new double[QCols];
        }
        //
        if(this->y!=NULL){
            QLinsMin=QLins<=this->QLins ? QLins : this->QLins;
            QColsMin=QLins<=this->QCols ? QCols : this->QCols;
            for(int i=1; i<=QLinsMin; i++){
                for(int j=1; j<=QColsMin; j++){
                    z[i-1][j-1]=y[i-1][j-1];
                }
                for(int j=QColsMin+1; j<=QCols; j++){
                    z[i-1][j-1]=0;
                }
            }
            for(int i=QLinsMin+1; i<=QLins; i++){
                for(int j=1; j<=QCols; j++){
                    z[i-1][j-1]=0;
                }
            }
        }
        //
        if(this->y!=NULL){
            for(int i=1; i<=this->QLins; i++){
                delete[] this->y[i-1];
            }
            delete[] this->y;
        }
        //
        this->y=z;
        //
        this->QLins=QLins;
        this->QCols=QCols;
    }
}
void Matrix_PS::Set(double**y, int QLins, int QCols){
    //this->SetNull();
    this->SetSize(QLins, QCols);
    if(y!=NULL){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->y[i-1][j-1]=y[i-1][j-1];
            }
        }
    }else{
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->y[i-1][j-1]=0;
            }
        }
    }
}
void Matrix_PS::Set(std::vector<std::vector<double>>y){
    //this->SetNull();
    int QLins=y.size(), QCols=y[1-1].size();
    this->SetSize(QLins, QCols);
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            this->y[i-1][j-1]=y[i-1][j-1];
        }
    }
}
void Matrix_PS::Set(double*y, int Q, bool ColOfVectorNotHorLine){
    if(ColOfVectorNotHorLine){
        this->SetSize(Q, 1);
        for(int i=1; i<=Q; i++){
            for(int j=1; j<=1; j++){
                this->y[i-1][j-1]=y[i-1];
            }
        }
        this->QLins=Q;
        this->QCols=1;
    }else{
        this->SetSize(1, Q);
        for(int i=1; i<=1; i++){
            for(int j=1; j<=Q; j++){
                this->y[i-1][j-1]=y[j-1];
            }
        }
        this->QLins=Q;
        this->QCols=1;
    }
}
void  Matrix_PS::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->Set(y.data(), y.size(), ColOfVectorNotHorLine);
}
void Matrix_PS::Set(double x, double y, double z){
     this->SetNull();
     this->SetSize(3, 1);
      this->y[1-1][1-1]=x;
      this->y[2-1][1-1]=y;
      this->y[3-1][1-1]=z;
}
int Matrix_PS::GetQLines() const { return this->QLins; }
int Matrix_PS::GetQColumns() const { return this->QCols; }
double Matrix_PS::GetComponent(int LineN, int ColN) const{
    double y=0;
    if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
        y=this->y[LineN-1][ColN-1];
    }
    return y;
}
void Matrix_PS::SetComponent(double val, int LineN, int ColN){
    if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
        this->y[LineN-1][ColN-1]=val;
    }
}
Matrix_PS Matrix_PS::VectorOfLineN(int LineN){
    Matrix_PS M;
    bool ColOfVectorNotHorLine=true;
    std::vector<double>row;
    if(LineN>=1 && LineN<=this->QLins){
        for(int i=1; i<=this->QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, ColOfVectorNotHorLine);
    return M;
}
Matrix_PS Matrix_PS::MatrixLineN(int LineN){
    Matrix_PS M;
    bool ColOfVectorNotHorLine=false;
    std::vector<double>row;
    if(LineN>=1 && LineN<=this->QLins){
        for(int i=1; i<=this->QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, ColOfVectorNotHorLine);
    return M;
}
Matrix_PS Matrix_PS::VectorOfColN(int ColN){
    Matrix_PS M;
    bool ColOfVectorNotHorLine=true;
    std::vector<double>row;
    if(ColN>=1 && ColN<=this->QCols){
        for(int i=1; i<=this->QLins; i++){
            row.push_back(this->y[i-1][ColN-1]);
        }
    }
    M.Set(row, ColOfVectorNotHorLine);
    return M;
}
std::vector<double> Matrix_PS::GetLineN(int LineN){
    std::vector<double>R;
    if(LineN>=1 && LineN<=this->QLins){
        for(int i=1; i<=this->QCols; i++){
            R.push_back(y[LineN-1][i-1]);
        }
    }
    return R;
}
std::vector<double>Matrix_PS::GetColN(int ColN){
    std::vector<double>R;
    if(ColN>=1 && ColN<=this->QCols){
        for(int i=1; i<=this->QLins; i++){
            R.push_back(y[i-1][ColN-1]);
        }
    }
    return R;
}

Matrix_PS Matrix_PS::operator +(const Matrix_PS&obj){
    double x;
    if(this->QLins==obj.QLins && this->QCols==obj.QCols){
        for(int i=1; i<=this->QLins; i++){
            for(int j=1; j<=this->QCols; j++){
                x=this->y[i-1][j-1]+obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_PS Matrix_PS::operator -(const Matrix_PS&obj){
    double x;
    if(this->QLins==obj.QLins && this->QCols==obj.QCols){
        for(int i=1; i<=this->QLins; i++){
            for(int j=1; j<=this->QCols; j++){
                x=this->y[i-1][j-1]-obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_PS Matrix_PS::operator * (const Matrix_PS&obj){
    double x;
    Matrix_PS MT=obj;
    Matrix_PS M1=(*(this));
    //Matrix *M2=&obj;//invalid conversion from const Matrix_PS* to Matrix_PS* [-fpermissive]
    //Matrix *M2=obj;//cannot convert const Matrix_PS to Matrix_PS* in initialization
    Matrix_PS *M2;
    //M2=&obj;
    //M2=obj;//cannot convert const Matrix to Matrix* in assignment
    //M2=MT;//cannot convert const Matrix to Matrix* in assignment
    M2=&MT;
    //Matrix M3;
    int QL1, QL2, QL3, QC1, QC2, QC3, QM;
    QL1=this->GetQLines(), QL2=obj.GetQLines(), QC1=this->GetQColumns(), QC2=obj.GetQColumns();
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        this->SetSize(QL3, QC3);
        //M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2->GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                //M3.SetComponent(x3, i, j);
                this->SetComponent(x3, i, j);
            }
        }
    }
    //(*(this))=M3;
    return *this;
}
Matrix_PS Matrix_PS::operator / (const Matrix_PS&obj){
    Matrix_PS MR, MI;
    MI = obj.InverseMatrix();
    MR = MI * (*(this));
    return MR;
}

//Matrix_PS& Matrix_PS::operator +(const Matrix_PS&obj){
//    double x;
//    if(this->QLins==obj.QLins && this->QCols==obj.QCols){
//        for(int i=1; i<=this->QLins; i++){
//            for(int j=1; j<=this->QCols; j++){
//                x=this->y[i-1][j-1]+obj.y[i-1][j-1];
//                this->y[i-1][j-1]=x;
//            }
//        }
//    }
//    return *this;
//}
//Matrix_PS& Matrix_PS::operator -(const Matrix_PS&obj){
//    double x;
//    if(this->QLins==obj.QLins && this->QCols==obj.QCols){
//        for(int i=1; i<=this->QLins; i++){
//            for(int j=1; j<=this->QCols; j++){
//                x=this->y[i-1][j-1]-obj.y[i-1][j-1];
//                this->y[i-1][j-1]=x;
//            }
//        }
//    }
//    return *this;
//}
//Matrix_PS& Matrix_PS::operator *(const Matrix_PS&obj){
//    double x;
//    int QM;
//    if(this->QCols==obj.QLins){
//        QM=this->QCols;
//        for(int i=1; i<=this->QLins; i++){
//            for(int j=1; j<=this->QCols; j++){
//                for(int k=1; k<=QM; k++){
//                    x=this->y[i-1][k-1]-obj.y[k-1][j-1];
//                    this->y[i-1][j-1]=x;
//                }
//            }
//        }
//    }
//    return *this;
//}
//Matrix_PS& Matrix_PS::operator /(const Matrix_PS&obj){
//    Matrix_PS MR, MI;
//    MI = obj.InverseMatrix();
//    MR = MI * (*(this));
//    return MR;
//}
/*
Matrix_PS& Matrix_PS::operator *(double x){
    double cur;
    for(int i=1; i<=this->QLins; i++){
        for(int j=1; j<=this->QCols; j++){
           cur=this->y[i-1][j-1]*x;
           this->y[i-1][j-1]=cur;
        }
    }
    return *this;
}
*/

Matrix_PS Matrix_PS::operator *(double x){
    double cur;
    for(int i=1; i<=this->QLins; i++){
        for(int j=1; j<=this->QCols; j++){
           cur=this->y[i-1][j-1]*x;
           this->y[i-1][j-1]=cur;
        }
    }
    return *this;
}


void Matrix_PS::Transpose(){
    //double**z;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    int QColsNew=this->QLins, QLinsNew=this->QCols;
    Array2DSize size(QLins, QCols);
    Array2DTranspose(this->y, size);
    this->QLins=QLinsNew;
    this->QCols=QColsNew;
    //this->y=z;
}
//Matrix_PS& Matrix_PS::TransposeTo(){
//    Matrix_PS M=*this;
//    M.Transpose();
//    return M;
//}
Matrix_PS Matrix_PS::TransposeTo(){
    Matrix_PS M=*this;
    M.Transpose();
    return M;
}

void Matrix_PS::SetX(double val){
    if(this->GetQLines()>=1){
        this->SetComponent(val, 1, 1);
    }
}

void Matrix_PS::SetY(double val){
    if(this->GetQLines()>=2){
        this->SetComponent(val, 2, 1);
    }
}
void Matrix_PS::SetZ(double val){
    if(this->GetQLines()>=3){
        this->SetComponent(3, 1, val);
    }
}
double Matrix_PS::GetX(){
    return this->y[1-1][1-1];
}

double Matrix_PS::GetY(){
   double y;
   if(this->GetQLines()>=2){
       y=this->y[2-1][1-1];
   }
   return y;
}

double Matrix_PS::GetZ(){
    double y;
    if(this->GetQLines()>=3){
        y=this->y[3-1][1-1];
    }
    return y;
}
/*void Matrix::AddLine(std::vector<double>x, int N1){
    int L, Lmin, whereN, whatN;
    this->SetSize(this->QLins+1, this->QCols);
    L=x.size();
    //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
    Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
    for(int i=1; i<=N1-1; i++){
        this->y[this->QLins-1][i-1]=0;
    }
    for(int i=1; i<=Lmin; i++){
        this->y[this->QLins-1][N1-1+i-1]=x[i-1];
    }
    for(int i=Lmin+1; i<=this->QCols; i++){
        this->y[this->QLins-1][i-1]=0;
    }
    //return *this;
}
void Matrix::AddColumn(std::vector<double>x, int N1){
    int L, Lmin, whereN, whatN;
    this->SetSize(this->QLins, this->QCols+1);
    L=x.size();
    //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
    Lmin = L <= this->QLins-N1+1 ? L : this->QLins-N1+1;
    for(int i=1; i<=N1-1; i++){
        this->y[i-1][this->QCols-1]=0;
    }
    for(int i=1; i<=Lmin; i++){
        this->y[N1-1+i-1][this->QCols-1]=x[i-1];
    }
    for(int i=Lmin+1; i<=this->QLins; i++){
        this->y[i-1][this->QCols-1]=0;
    }
    //return *this;
}
void Matrix::InsLine(int N, std::vector<double>x, int N1){
    int L, Lmin;//, whereN, whatN;
    if(N>=1 && N<=this->QLins){
        this->SetSize(this->QLins+1, this->QCols);
        for(int i=QLins-1; i>=N; i--){
            for(int j=1; j<=this->QCols; j++){
                y[i+1-1][j-1]= y[i-1][j-1];
            }
        }
        L=x.size();
        //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
        Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
        for(int i=1; i<=N1-1; i++){
            this->y[N-1][i-1]=0;
        }
        for(int i=1; i<=Lmin; i++){
            this->y[N-1][N1-1+i-1]=x[i-1];
        }
        for(int i=Lmin+1; i<=this->QCols; i++){
            this->y[N-1][i-1]=0;
        }
    }
    //return *this;
}
void Matrix::InsColumn(int N, std::vector<double>x, int N1){
    int L, Lmin;//, whereN, whatN;
    if(N>=1 && N<=this->QCols){
        this->SetSize(this->QLins, this->QCols+1);
        for(int i=QCols-1; i>=N; i--){
            for(int j=1; j<=this->QLins; j++){
                y[j-1][i+1-1]= y[j-1][i-1];
            }
        }
        L=x.size();
        //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
        Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
        for(int i=1; i<=N1-1; i++){
            this->y[N-1][i-1]=0;
        }
        for(int i=1; i<=Lmin; i++){
            this->y[N-1][N1-1+i-1]=x[i-1];
        }
        for(int i=Lmin+1; i<=this->QCols; i++){
            this->y[N-1][i-1]=0;
        }
    }
    //return *this;
}*/
//
void Matrix_PS::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
    //std::vector<double>row;
    int QL=this->GetQLines(), QC=this->GetQColumns();
    Array2DSize size(QL, QC);
    //int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_;
    //int LreqCalcd;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
    //Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, QC, 0, whatFromN, QDefaultValuesBefore);
    double *dflt=new double;
    (*(dflt))=0;
    //template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
    Array2DSetExtRowN(                          this->y,             size,           N,               L,               x,           FromN,             QDefaultBefore,                false,                   dflt,       DefaultValsAreZerosNotOwn);
    delete dflt;
}
void  Matrix_PS::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
    //template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //Array2DSetExtRowN(T**&X,  const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    Array2DSetExtRowN(this->y,                    size,           N,                      x,             defaultVal,      FromN,           QDfltValsBefore, true);
    delete defaultVal;
}
void  Matrix_PS::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
    int QL=this->GetQLines(), QC=this->GetQColumns();
    Array2DSize size(QL,  QC);
    double*dflt=new double;
    (*(dflt))=0;
    //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(                    this->y,              size,           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
    delete dflt;
}
void  Matrix_PS::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
    //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
    //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, std::vector<T>rowParam, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
    //template<typename T> void Array2DSetIneRowN(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IneRowN, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(                    this->y,              size,           N,                      x, whatN1,                   QDfltValsBefore, defaultVal);
    delete defaultVal;
}
//
void Matrix_PS::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
    //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL)
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    Array2DSize size(QLines, QColumns);
    double*defaultVal=new double;
    *defaultVal=0;
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    Array2DAddExtRow(this->y, size, x, L, 1, whatN1, true, defaultVal);
    delete defaultVal;
}
void Matrix_PS::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
   int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    Array2DSize size(QLines, QColumns);
    //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){//44 //better but not checked
    double*defaultVal=new double;
    *defaultVal=0;
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    Array2DAddExtRow(this->y, size, x.data(), x.size(), 1, whatN1, true, defaultVal);
    delete defaultVal;
}
void Matrix_PS::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
    //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    Array2DSize size(QLines, QColumns);
    double*defaultVal=new double;
    *defaultVal=0;
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    Array2DAddExtRow(this->y, size, x, L, 1, whatN1, true, defaultVal);
    delete defaultVal;
}
void Matrix_PS::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
    //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    Array2DSize size(QLines, QColumns);
    double*defaultVal=new double;
    *defaultVal=0;
    if( (QLines==1 && QColumns==1 && L>1) || ((QLines==0||QColumns==0)&&L>0) ){
        this->SetNull();
    }
    //template<typename T>Array2DAddIneRow(T**&X, Array2DSize& size, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DAddIneRow(                    this->y,              size,                      x,                                  0,           FromN,                        0,  defaultVal);
    delete defaultVal;
}

void Matrix_PS::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
    Array2DInsExtRow(                          this->y,              size,           N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
    delete defaultVal;
}
void Matrix_PS::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
     Array2DSize size(this->GetQLines(), this->GetQColumns());
     double*defaultVal=new double;
     *defaultVal=0;
     //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
     Array2DInsExtRow(                          this->y,              size,           N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
     delete defaultVal;
}
void Matrix_PS::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DInsIneRow(                    this->y,              size,              N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
    delete defaultVal;
}
void Matrix_PS::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DInsIneRow(                     this->y,              size,              N,                      x,                                0,       whatFromN,       QDefaultValsBefore,             defaultVal);
}
void Matrix_PS::DelLine(int N){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    //Array1DDelElementFromN(this->y, QLines, N);
    Array2DDelExtRow(this->y, size, N);
}
void Matrix_PS::DelColumn(int N){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    //template<typename T>void Array2DDelIneRow(T**&X, Array2DSize&size, int N)
    Array2DDelIneRow(this->y, size, N);
}


Matrix_PS Matrix_PS::SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N){
    Matrix_PS M;
    int QLins=this->GetQLines(), QCols=this->GetQColumns(), QLinsNew=0, QColsNew=0, LineN, ColN;
    double val;
    if(Line1N>=1 && Line1N<=QLins && Line2N>=1 && Line2N<=QLins && Col1N>=1 && Col1N<=QCols && Col2N>=1 && Col2N<=QCols){
        if(Line1N<=Line2N  && Col1N<=Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            //for(int i=Line1N; i<=Line2N; i++){
            for(int i=1; i<=QLinsNew; i++){
                //LineN=i-Line1N+1;
                LineN=i+Line1N-1;
                for(int j=Col1N; j<=Col2N; j++){
                    ColN=Col1N+j-1;
                    //ColN=j-Col1N+1;
                    val=this->GetComponent(LineN, ColN);
                    //val=this->GetElement(i, j);
                    M.SetComponent(val, i, j);
                    //M.SetElement(val, LineN, ColN);
                }
            }
        }else if(Line1N<=Line2N  && Col1N>Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=i+Line1N-1;
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else if(Line1N>=Line2N  && Col1N<=Col2N){
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col1N+j-1;
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else{//both 1 > 2
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }
    }
    return M;
}



Matrix_PS Matrix_PS::MinorTo(int LineN, int ColN) const
       {
           Matrix_PS M;
           M=*this;
           // M = this.DelLineTo(LineN);
           // M = M.DelColTo(ColN);
           M.DelLine(LineN);
           M.DelColumn(ColN);
           return M;
       }

       void Matrix_PS::Minor(int LineN, int ColumnN)
       {
           this->DelColumn(ColumnN);
           this->DelLine(LineN);
       }
       double Matrix_PS::AlgSuppl(int LineN, int ColumnN) const
       {
           double d, r;
           int QLines=this->GetQLines(), QColumns=this->GetQColumns();
           Matrix_PS M;// in |C# wa M = new Matrix();
           if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
           {
               r = 666;
           }
           else
           {
               M = *this;
               M = MinorTo(LineN, ColumnN);
               d = M.Determinant();
               r = d;
               if ((LineN + ColumnN)%2 != 0)
               {
                   r *= (-1);
               }
           }
           return r;
       }
        double Matrix_PS::Determinant() const
       {
           double r, d, AlgSpl;
           int RowN;
           int QColumns=this->GetQColumns(), QLines=this->GetQLines();
           if (QColumns != QLines) return 666;
           else
           {
               if (QLines == 1)
               {
                   r = this->y[1 - 1][1 - 1];
               }
               else if (QLines == 2)
               {
                   r = this->y[1 - 1][1 - 1] * this->y[2-1][2-1] - this->y[1 - 1][2 - 1] * this->y[2 - 1][1 - 1];
               }
               else if (QLines == 3)
               {
                   r = this->y[1-1][1-1] * this->y[2-1][2-1] * this->y[3-1][3-1] + this->y[1-1][3-1] * this->y[2-1][1-1] * this->y[3-1][2-1] + this->y[3-1][1-1] * this->y[1-1][2-1] * this->y[2-1][3-1] -
                       this->y[1-1][3-1] * this->y[2-1][2-1] * this->y[3-1][1-1] - this->y[1-1][1-1] * this->y[2-1][3-1] * this->y[3-1][2-1] - this->y[3-1][3-1] * this->y[1-1][2-1] * this->y[2-1][1-1];
               }
               else
               {
                   RowN = 1;
                   r = 0;
                   for (int j = 1; j <= QColumns; j++)
                   {
                       //r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                       r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                   }
               }
           }
           return r;
       }

       Matrix_PS Matrix_PS::UnionMatrix() const
       {
           int QLines = this->GetQLines(), QColumns = this->GetQColumns();
           int TQLines = QColumns, TQColumns = QLines;
           //Matrix MT = new Matrix();
           //MT = this.TransposeTo();
           Matrix_PS MUR;//in C# = new Matrix();
           //double[][] c;
           double CurAlgSuppl;//, det = this.Determinant();
          // c = new double[TQLines][];
           //for (int i = 1; i <= TQLines; i++)
           //{
           //    c[i - 1] = new double[TQColumns];
           //}
           MUR.SetSize(TQLines, TQColumns);
           //
           for (int i = 1; i <= QLines; i++)
           {
               for (int j = 1; j <= QColumns; j++)
               {
                   CurAlgSuppl = this->AlgSuppl(i, j);
                   //c[j - 1][i - 1] = CurAlgSuppl;
                   MUR.SetComponent(CurAlgSuppl, j, i);
               }
           }
           //
           //MUR = new Matrix(c, TQLines, TQColumns);
           return MUR;
       }
       Matrix_PS Matrix_PS::InverseMatrix() const
       {
           Matrix_PS MIR;
           double det = this->Determinant();
           MIR = this->UnionMatrix();
           if (det != 0) MIR = MIR * (1 / det);
           return MIR;
       }




Matrix_PS Matrix_PS::GivensRotationTransformMatrix(int N1, int N2, Matrix_PS*M, TValsShowHide*vsh){
    int QL;
    Matrix_PS T(QL,QL);
    if(M==NULL)M=this;
    QL=M->GetQLines();
    double a11=M->GetComponent(N1, N1), a21=M->GetComponent(N2, N1), c12, s12, denom;
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QL; j++){
            T.SetComponent(0, i, j);
        }
    }
    for(int i=1; i<=QL; i++){
        T.SetComponent(1, i, i);
    }
    if(a21==0){
        c12=1;
        s12=0;
    }else{
        denom=sqrt(a11*a11+a21*a21);
        c12=a11/denom;
        s12=a21/denom;
    }
    writeln(vsh, " T=" +M->ToString());
    writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" +FloatToStr(c12) + " s12=" + FloatToStr(s12));
    T.SetComponent(c12, N1, N1);
    T.SetComponent(c12, N2, N2);
    T.SetComponent(s12, N1, N2);
    T.SetComponent(-s12, N2, N1);
    return T;
}
void Matrix_PS::QRDecomposition(Matrix_PS&Q, Matrix_PS&R,  Matrix_PS*M, TValsShowHide* vsh)
{
    writeln(vsh, "QRDecomposition starts working");
    if (M == NULL) M = this;
    int QL = M->GetQLines();
    int*ns=new int[QL-1];
    //int countTsInLine;
    int jn, ii, jj;
    Q.SetSize(QL, QL);
    for (int i = 1; i <= QL; i++){
        Q.SetComponent(1, i, i);
    }
    Matrix_PS**Ts=new Matrix_PS*[QL-1];
    for (int i = 1; i <= QL - 1; i++)
    {
        ns[i-1] = QL - 1 - i + 1;
        Ts[i - 1] = new Matrix_PS[ns[i - 1]];
    }
    Matrix_PS*TL=NULL;
    Matrix_PS T;//, R=new Matrix(QL, QL);
    R.Assign(*M);
    writeln(vsh, "M="+M->ToString());
    writeln(vsh, "ini Q=" + Q.ToString());
    writeln(vsh, "ini R=" + R.ToString());
    for (int i = 1; i <= QL - 1; i++)
    {
        //countTsInLine = 0;
        for (int j = i + 1; j <= QL; j++)
        {
            //countTsInLine++; //in AddToVector
            writeln(vsh, "i=" + IntToStr(i)+" j="+IntToStr(j));
            //Matrix_VB GivensRotationTransformMatrix(int N1, int N2, Matrix_VB*M=NULL, TValsShowHide*vsh=NULL);
            T = R.GivensRotationTransformMatrix(i, j, NULL, vsh);
            writeln(vsh, "T=" + T.ToString());
            R = T * R;
            writeln(vsh, "cur R=" + R.ToString());
            jn = j - i;
            Ts[i - 1][jn - 1] = T;
        }
    }
    //R is completed, beginning wit Q
    for(int i=1; i<=QL-1; i++){
        ii = QL - 1 - i + 1;
        for (int j = 1; j <= ns[ii - 1]; j++){
            jj = ns[ii - 1] - j + 1;
            T = Ts[ii - 1][jj - 1];
            Q = Q * T;
        }
    }
    Q.Transpose();
    //
    delete[]ns;
    if(TL!=NULL)delete[]TL;
    for(int i=1; i<=QL-1; i++){
        delete[]Ts[i-1];
    }
    delete[]Ts;
    //
    writeln(vsh, "Answer:");
    writeln(vsh,"Q="+Q.ToString()+" R="+R.ToString());
    writeln(vsh, "QRDecomposition finishes working");
    //
}//fn QR decomp

Matrix_PS Matrix_PS::CalcMatrixOfDirCossByEulersAngles (Matrix_PS MEulerAngles){
    Matrix_PS MR(3, 3);
    double gamma = MEulerAngles.GetX() * M_PI / 180,
                       psi = MEulerAngles.GetY() * M_PI / 180,
                       theta = MEulerAngles.GetZ() * M_PI / 180;
                MR.SetComponent(cos(psi) * cos(theta), 1, 1);
                MR.SetComponent(sin(psi) * sin(gamma) - cos(psi) * sin(theta) * cos(gamma), 1, 2);
                MR.SetComponent(sin(psi) * cos(gamma) + cos(psi) * sin(theta) * sin(gamma), 1, 3);
                MR.SetComponent(sin(theta), 2, 1);
                MR.SetComponent(cos(theta) * cos(gamma), 2, 2);
                MR.SetComponent(-cos(theta) * sin(gamma), 2, 3);
                MR.SetComponent(-sin(psi) * cos(theta), 3, 1);
                MR.SetComponent(cos(psi) * sin(gamma) + sin(psi) * sin(theta) * cos(gamma), 3, 2);
                MR.SetComponent(cos(psi) * cos(gamma) - sin(psi) * sin(theta) * sin(gamma), 3, 3);
                return MR;
}

Matrix_PS Matrix_PS::CalcCoordsTransformFromOldCSToNew(Matrix_PS*CoordsInOldCSParam, Matrix_PS*EulerAnglesParam, Matrix_PS*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_PS MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix_PS MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew starts working");
    if(CoordsInOldCSParam!=NULL){
        MCoordsInOldCS=(*(CoordsInOldCSParam));
    }
    writeln(vsh, "MCoordsInOldCS");
    MCoordsInOldCS.StdCOut2D();
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    writeln(vsh, "MEulerAngles");
    MCoordsInOldCS.StdCOut2D();
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    writeln(vsh, "MCSOriginOfNewCSInOld");
    MCSOriginOfNewCSInOld.StdCOut2D();
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.InverseMatrix();
    writeln(vsh, "MDirCoss Inverted");
    M1.StdCOut2D();
    M2=MCoordsInOldCS-MCSOriginOfNewCSInOld;
    writeln(vsh, "M2=MCoordsInOldCS-MCSOriginOfNewCSInOld");
    M2.StdCOut2D();
    writeln(vsh, "M3=M1*M2");
    M3=M1*M2;
    M3.StdCOut2D();
    MCoordsInNewCS=M3;
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew finishes working");
    return MCoordsInNewCS;
    /*
        Matrix M6, M7 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        //M7 = M2.TransposeTo();
        M7 = M2.InverseMatrix();
        M6 = M1 - M3;
        M4 = M7 * M6;
    */
}

Matrix_PS Matrix_PS::CalcCoordsTransformFromNewCSToOld(Matrix_PS*CoordsInNewCSParam, Matrix_PS*EulerAnglesParam, Matrix_PS*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_PS MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix_PS MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    if(CoordsInNewCSParam!=NULL){
        MCoordsInNewCS=(*(CoordsInNewCSParam));
    }
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    // Matrix      CalcMatrixOfDirCossByEulersAngles(Matrix MEulerAngles);
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    /*
        Matrix M6 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        M6 = M2 * M1;
        M4 = M6 + M3;
    */
}

/*QString Matrix::ToString(){
    QString str="", cur;
    str="[[";
    for(int i=1; i<=this->QLins-1; i++){
        str+="[";
        for(int j=1; j<=this->QCols-1; j++){
            cur.setNum(this->y[i-1][j-1]);
            str+=cur;
            str+=", ";
            cur="";
        }
        cur.setNum(this->y[i-1][QCols-1]);
        str+=cur;
        str+="];";
    }
    str+="[";
    //LastLine
    for(int j=1; j<=this->QCols-1; j++){
        cur.setNum(this->y[this->QLins-1][j-1]);
        str+=cur;
        str+=", ";
        cur="";
    }
    //LastElt
    cur.setNum(this->y[this->QLins-1-1][QCols-1]);
    str+=cur;
    str+="]]";
    return str;
}
std::string Matrix::ToStdString(){
    std::string ss;
    QString qs;
    qs=this->ToString();
    ss=qs.toStdString();
    return ss;
}*/


QString Matrix_PS::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_PS::ColumnToString(int ColN, QString delim, bool useBrackets){
    int QL=this->GetQLines();
    QString s="", sn;
    if(ColN>=1 && ColN<=this->GetQColumns()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QL-1; i++){
            sn.setNum(this->GetComponent(i, ColN));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(QL, ColN));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_PS::ToString(QString delimElem, QString delimRow, bool useBrackets){
    QString line, s="";
    int QL=this->GetQLines();
    if(useBrackets){
        s=s+"[";
    }
    for(int i=1; i<=QL-1; i++){
        line=LineToString(i, delimElem, useBrackets);
        s=s+line;
        s=s+delimRow;
    }
    line=this->LineToString(QL, delimElem, useBrackets);
    s=s+line;
    if(useBrackets){
        s=s+"]";
    }
}
void Matrix_PS::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn
void Matrix_PS::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    QString QS=this->ToString( delimElem, delimRow, useBrackets);
    std::string ss=QS.toStdString();
    std::cout<<ss<<std::endl;
}

// }


//-------------------------------------------------------------------------------------------------------------------------

//};

   // class Matrix{
   //     double**y;
   //     int QLins, QCols;
   //     public:
Matrix_PL::Matrix_PL(int QLins, int QCols){
    this->Construct();
    this->SetSize(QLins, QCols);
}
Matrix_PL::Matrix_PL(double**y, int QLins, int QCols){
    this->Construct();
    this->Set(y, QLins, QCols);
}
Matrix_PL::Matrix_PL(std::vector<std::vector<double>>y){
    this->Construct();
    this->Set(y);
}

Matrix_PL::Matrix_PL(double*y, int Q, bool ColOfVectorNotHorLine){
    this->Construct();
    this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_PL::Matrix_PL(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->Construct();
    this->Set(y, ColOfVectorNotHorLine);
}
Matrix_PL::Matrix_PL(double x, double y, double z){
    this->Construct();
    this->Set(x, y, z);
}
Matrix_PL::Matrix_PL(const Matrix_PL&obj){
    this->Construct();
    this->Assign(obj);
}
void Matrix_PL::Construct(){ this->SetNullIni(); }
void Matrix_PL::SetNull(){
    if(this->y!=NULL){
        for(int i=1; i<=this->QLins; i++){
            delete[] this->y[i-1];
        }
        delete[] this->y;
    }
    this->QLins=0;
    this->QCols=0;
}
void Matrix_PL::SetNullIni(){ this->y=NULL; this->QLins=0; this->QCols=0; }
Matrix_PL::~Matrix_PL(){
    this->SetNull();
}
void Matrix_PL::Assign(const Matrix_PL&obj){
    this->SetNull();
    int QLins=obj.GetQLines(), QCols=obj.GetQColumns();
    this->SetSize(QLins, QCols);
    for(int i=1; i<=obj.QLins; i++){
        for(int j=1; j<=obj.QCols; j++){
            this->y[i-1][j-1]=obj.GetComponent(i, j);
        }
     }
     this->QLins=QLins;
     this->QCols=QCols;
}
Matrix_PL Matrix_PL::operator = (const Matrix_PL&obj){
    this->Assign(obj);
    return*this;
}
void Matrix_PL::SetSize(int QLins, int QCols){
    double**z;
    int QLinsMin, QColsMin;
    z=new double*[QLins];
    for(int i=1; i<=QLins; i++){
        z[i-1]=new double[QCols];
    }
    //
    if(this->y!=NULL){
        QLinsMin=QLins<=this->QLins ? QLins : this->QLins;
        QColsMin=QLins<=this->QCols ? QCols : this->QCols;
        for(int i=1; i<=QLinsMin; i++){
            for(int j=1; j<=QColsMin; j++){
                z[i-1][j-1]=y[i-1][j-1];
            }
            for(int j=QColsMin+1; j<=QCols; j++){
                z[i-1][j-1]=0;
            }
        }
        for(int i=QLinsMin+1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                z[i-1][j-1]=0;
            }
        }
    }
    //
    if(this->y!=NULL){
         for(int i=1; i<=this->QLins; i++){
             delete[] this->y[i-1];
         }
          delete[] this->y;
    }
    //
    y=z;
    //
    this->QLins=QLins;
    this->QCols=QCols;
}
void Matrix_PL::Set(double**y, int QLins, int QCols){
    //this->SetNull();
    this->SetSize(QLins, QCols);
    if(y!=NULL){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->y[i-1][j-1]=y[i-1][j-1];
            }
        }
    }else{
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->y[i-1][j-1]=0;
            }
        }
    }
}
void Matrix_PL::Set(std::vector<std::vector<double>>y){
    //this->SetNull();
    int QLins=y.size(), QCols=y[1-1].size();
    this->SetSize(QLins, QCols);
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            this->y[i-1][j-1]=y[i-1][j-1];
        }
    }
}
void Matrix_PL::Set(double*y, int Q, bool ColOfVectorNotHorLine){
    if(ColOfVectorNotHorLine){
        this->SetSize(Q, 1);
        for(int i=1; i<=Q; i++){
            for(int j=1; j<=1; j++){
                this->y[i-1][j-1]=y[i-1];
            }
        }
        this->QLins=Q;
        this->QCols=1;
    }else{
        this->SetSize(1, Q);
        for(int i=1; i<=1; i++){
            for(int j=1; j<=Q; j++){
                this->y[i-1][j-1]=y[j-1];
            }
        }
        this->QLins=Q;
        this->QCols=1;
    }
}
void  Matrix_PL::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->Set(y.data(), y.size(), ColOfVectorNotHorLine);
}
void Matrix_PL::Set(double x, double y, double z){
     this->SetNull();
     this->SetSize(3, 1);
      this->y[1-1][1-1]=x;
      this->y[2-1][1-1]=y;
      this->y[3-1][1-1]=z;
}
int Matrix_PL::GetQLines() const { return this->QLins; }
int Matrix_PL::GetQColumns() const { return this->QCols; }
double Matrix_PL::GetComponent(int LineN, int ColN) const{
    double y=0;
    if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
        y=this->y[LineN-1][ColN-1];
    }
    return y;
}
void Matrix_PL::SetComponent(double val, int LineN, int ColN){
    if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
        this->y[LineN-1][ColN-1]=val;
    }
}
Matrix_PL Matrix_PL::VectorOfLineN(int LineN){
    Matrix_PL M;
    bool ColOfVectorNotHorLine=true;
    std::vector<double>row;
    if(LineN>=1 && LineN<=this->QLins){
        for(int i=1; i<=this->QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, ColOfVectorNotHorLine);
    return M;
}
Matrix_PL Matrix_PL::Matrix_PLLineN(int LineN){
    Matrix_PL M;
    bool ColOfVectorNotHorLine=false;
    std::vector<double>row;
    if(LineN>=1 && LineN<=this->QLins){
        for(int i=1; i<=this->QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, ColOfVectorNotHorLine);
    return M;
}
Matrix_PL Matrix_PL::VectorOfColN(int ColN){
    Matrix_PL M;
    bool ColOfVectorNotHorLine=true;
    std::vector<double>row;
    if(ColN>=1 && ColN<=this->QCols){
        for(int i=1; i<=this->QLins; i++){
            row.push_back(this->y[i-1][ColN-1]);
        }
    }
    M.Set(row, ColOfVectorNotHorLine);
    return M;
}
std::vector<double> Matrix_PL::GetLineN(int LineN){
    std::vector<double>R;
    if(LineN>=1 && LineN<=this->QLins){
        for(int i=1; i<=this->QCols; i++){
            R.push_back(y[LineN-1][i-1]);
        }
    }
    return R;
}
std::vector<double>Matrix_PL::GetColN(int ColN){
    std::vector<double>R;
    if(ColN>=1 && ColN<=this->QCols){
        for(int i=1; i<=this->QLins; i++){
            R.push_back(y[i-1][ColN-1]);
        }
    }
    return R;
}
Matrix_PL Matrix_PL::operator +(const Matrix_PL&obj){
    double x;
    if(this->QLins==obj.QLins && this->QCols==obj.QCols){
        for(int i=1; i<=this->QLins; i++){
            for(int j=1; j<=this->QCols; j++){
                x=this->y[i-1][j-1]+obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_PL Matrix_PL::operator -(const Matrix_PL&obj){
    double x;
    if(this->QLins==obj.QLins && this->QCols==obj.QCols){
        for(int i=1; i<=this->QLins; i++){
            for(int j=1; j<=this->QCols; j++){
                x=this->y[i-1][j-1]-obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_PL Matrix_PL::operator *(const Matrix_PL&obj){
    /*double x;
    int QM;
    if(this->QCols==obj.QLins){
        QM=this->QCols;
        for(int i=1; i<=this->QLins; i++){
            for(int j=1; j<=this->QCols; j++){
                for(int k=1; k<=QM; k++){
                    x=this->y[i-1][k-1]-obj.y[k-1][j-1];
                    this->y[i-1][j-1]=x;
                }
            }
        }
    }
    return *this;*/
    //
    double x;
    Matrix_PL MT=obj;
    Matrix_PL M1=(*(this));
    //Matrix *M2=&obj;//invalid conversion from const Matrix_PS* to Matrix_PS* [-fpermissive]
    //Matrix *M2=obj;//cannot convert const Matrix_PS to Matrix_PS* in initialization
    Matrix_PL *M2;
    //M2=&obj;
    //M2=obj;//cannot convert const Matrix to Matrix* in assignment
    //M2=MT;//cannot convert const Matrix to Matrix* in assignment
    M2=&MT;
    //Matrix M3;
    int QL1, QL2, QL3, QC1, QC2, QC3, QM;
    QL1=this->GetQLines(), QL2=obj.GetQLines(), QC1=this->GetQColumns(), QC2=obj.GetQColumns();
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        this->SetSize(QL3, QC3);
        //M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2->GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                //M3.SetComponent(x3, i, j);
                this->SetComponent(x3, i, j);
            }
        }
    }
    //(*(this))=M3;
    return *this;
}
Matrix_PL Matrix_PL::operator /(const Matrix_PL&obj){
    Matrix_PL MR, MI;
    MI = obj.InverseMatrix();
    MR = MI * (*(this));
    return MR;
}

Matrix_PL& Matrix_PL::operator *(double x){
    double cur;
    for(int i=1; i<=this->QLins; i++){
        for(int j=1; j<=this->QCols; j++){
           cur=this->y[i-1][j-1];
           cur*=x;
           this->y[i-1][j-1]=cur;
        }
    }
    return *this;
}


void Matrix_PL::Transpose(){
    //double**z;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    int QColsNew=this->QLins, QLinsNew=this->QCols;
    Array2DSize size(QLins, QCols);
    Array2DTranspose(this->y, size);
    this->QLins=QLinsNew;
    this->QCols=QColsNew;
    //this->y=z;
}
Matrix_PL Matrix_PL::TransposeTo(){
    Matrix_PL M=*this;
    M.Transpose();
    return M;
}

void Matrix_PL::SetX(double val){
    if(this->GetQLines()>=1){
        this->SetComponent(val, 1, 1);
    }
}

void Matrix_PL::SetY(double val){
    if(this->GetQLines()>=2){
        this->SetComponent(val, 2, 1);
    }
}
void Matrix_PL::SetZ(double val){
    if(this->GetQLines()>=3){
        this->SetComponent(val, 3, 1);
    }
}
double Matrix_PL::GetX(){
    return this->y[1-1][1-1];
}

double Matrix_PL::GetY(){
   double y;
   if(this->GetQLines()>=2){
       y=this->y[2-1][1-1];
   }
   return y;
}

double  Matrix_PL::GetZ(){
    double y;
    if(this->GetQLines()>=3){
        y=this->y[3-1][1-1];
    }
    return y;
 }


/*void Matrix_PL::AddLine(std::vector<double>x, int N1){
    int L, Lmin, whereN, whatN;
    this->SetSize(this->QLins+1, this->QCols);
    L=x.size();
    //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
    Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
    for(int i=1; i<=N1-1; i++){
        this->y[this->QLins-1][i-1]=0;
    }
    for(int i=1; i<=Lmin; i++){
        this->y[this->QLins-1][N1-1+i-1]=x[i-1];
    }
    for(int i=Lmin+1; i<=this->QCols; i++){
        this->y[this->QLins-1][i-1]=0;
    }
    //return *this;
}
void Matrix_PL::AddColumn(std::vector<double>x, int N1){
    int L, Lmin, whereN, whatN;
    this->SetSize(this->QLins, this->QCols+1);
    L=x.size();
    //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
    Lmin = L <= this->QLins-N1+1 ? L : this->QLins-N1+1;
    for(int i=1; i<=N1-1; i++){
        this->y[i-1][this->QCols-1]=0;
    }
    for(int i=1; i<=Lmin; i++){
        this->y[N1-1+i-1][this->QCols-1]=x[i-1];
    }
    for(int i=Lmin+1; i<=this->QLins; i++){
        this->y[i-1][this->QCols-1]=0;
    }
    //return *this;
}
void Matrix_PL::InsLine(int N, std::vector<double>x, int N1){
    int L, Lmin;//, whereN, whatN;
    if(N>=1 && N<=this->QLins){
        this->SetSize(this->QLins+1, this->QCols);
        for(int i=QLins-1; i>=N; i--){
            for(int j=1; j<=this->QCols; j++){
                y[i+1-1][j-1]= y[i-1][j-1];
            }
        }
        L=x.size();
        //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
        Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
        for(int i=1; i<=N1-1; i++){
            this->y[N-1][i-1]=0;
        }
        for(int i=1; i<=Lmin; i++){
            this->y[N-1][N1-1+i-1]=x[i-1];
        }
        for(int i=Lmin+1; i<=this->QCols; i++){
            this->y[N-1][i-1]=0;
        }
    }
    //return *this;
}
void Matrix_PL::InsColumn(int N, std::vector<double>x, int N1){
    int L, Lmin;//, whereN, whatN;
    if(N>=1 && N<=this->QCols){
        this->SetSize(this->QLins, this->QCols+1);
        for(int i=QCols-1; i>=N; i--){
            for(int j=1; j<=this->QLins; j++){
                y[j-1][i+1-1]= y[j-1][i-1];
            }
        }
        L=x.size();
        //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
        Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
        for(int i=1; i<=N1-1; i++){
            this->y[N-1][i-1]=0;
        }
        for(int i=1; i<=Lmin; i++){
            this->y[N-1][N1-1+i-1]=x[i-1];
        }
        for(int i=Lmin+1; i<=this->QCols; i++){
            this->y[N-1][i-1]=0;
        }
    }
    //return *this;
}*/
//
void Matrix_PL::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
    //std::vector<double>row;
    int QL=this->GetQLines(), QC=this->GetQColumns();
    Array2DSize size(QL, QC);
    //int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_;
    //int LreqCalcd;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
    //Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, QC, 0, whatFromN, QDefaultValuesBefore);
    double *dflt=new double;
    (*(dflt))=0;
    //template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
    Array2DSetExtRowN(                          this->y,             size,           N,               L,               x,           FromN,             QDefaultBefore,                false,                   dflt,       DefaultValsAreZerosNotOwn);
    delete dflt;
}
void  Matrix_PL::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
    //template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //Array2DSetExtRowN(T**&X,  const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    Array2DSetExtRowN(this->y,                    size,           N,                      x,             defaultVal,      FromN,           QDfltValsBefore, true);
    delete defaultVal;
}
void  Matrix_PL::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
    int QL=this->GetQLines(), QC=this->GetQColumns();
    Array2DSize size(QL,  QC);
    double*dflt=new double;
    (*(dflt))=0;
    //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(                    this->y,              size,           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
    delete dflt;
}
void  Matrix_PL::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
    //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
    //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, std::vector<T>rowParam, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
    //template<typename T> void Array2DSetIneRowN(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IneRowN, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(                    this->y,              size,           N,                      x, whatN1,                   QDfltValsBefore, defaultVal);
    delete defaultVal;
}
//
void Matrix_PL::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
    //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL)
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    Array2DSize size(QLines, QColumns);
    double*defaultVal=new double;
    *defaultVal=0;
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    Array2DAddExtRow(this->y, size, x, L, 1, whatN1, true, defaultVal);
    delete defaultVal;
}
void Matrix_PL::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
   int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    Array2DSize size(QLines, QColumns);
    //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){//44 //better but not checked
    double*defaultVal=new double;
    *defaultVal=0;
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    Array2DAddExtRow(this->y, size, x.data(), x.size(), 1, whatN1, true, defaultVal);
    delete defaultVal;
}
void Matrix_PL::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
    //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    Array2DSize size(QLines, QColumns);
    double*defaultVal=new double;
    *defaultVal=0;
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    Array2DAddExtRow(this->y, size, x, L, 1, whatN1, true, defaultVal);
    delete defaultVal;
}
void Matrix_PL::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
    //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    Array2DSize size(QLines, QColumns);
    double*defaultVal=new double;
    *defaultVal=0;
    if( (QLines==1 && QColumns==1 && L>1) || ((QLines==0||QColumns==0)&&L>0) ){
        this->SetNull();
    }
    //template<typename T>Array2DAddIneRow(T**&X, Array2DSize& size, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DAddIneRow(                    this->y,              size,                      x,                                  0,           FromN,                        0,  defaultVal);
    delete defaultVal;
}

void Matrix_PL::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
    Array2DInsExtRow(                          this->y,              size,           N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
    delete defaultVal;
}
void Matrix_PL::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
     Array2DSize size(this->GetQLines(), this->GetQColumns());
     double*defaultVal=new double;
     *defaultVal=0;
     //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
     Array2DInsExtRow(                          this->y,              size,           N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
     delete defaultVal;
}
void Matrix_PL::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DInsIneRow(                    this->y,              size,              N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
    delete defaultVal;
}
void Matrix_PL::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DInsIneRow(                     this->y,              size,              N,                      x,                                0,       whatFromN,       QDefaultValsBefore,             defaultVal);
}
void Matrix_PL::DelLine(int N){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    //Array1DDelElementFromN(this->y, QLines, N);
    Array2DDelExtRow(this->y, size, N);
}
void Matrix_PL::DelColumn(int N){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    //template<typename T>void Array2DDelIneRow(T**&X, Array2DSize&size, int N)
    Array2DDelIneRow(this->y, size, N);
}


Matrix_PL Matrix_PL::SubMatrix_PL(int Line1N, int Col1N, int Line2N, int Col2N){
    Matrix_PL M;
    int QLins=this->GetQLines(), QCols=this->GetQColumns(), QLinsNew=0, QColsNew=0, LineN, ColN;
    double val;
    if(Line1N>=1 && Line1N<=QLins && Line2N>=1 && Line2N<=QLins && Col1N>=1 && Col1N<=QCols && Col2N>=1 && Col2N<=QCols){
        if(Line1N<=Line2N  && Col1N<=Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            //for(int i=Line1N; i<=Line2N; i++){
            for(int i=1; i<=QLinsNew; i++){
                //LineN=i-Line1N+1;
                LineN=i+Line1N-1;
                for(int j=Col1N; j<=Col2N; j++){
                    ColN=Col1N+j-1;
                    //ColN=j-Col1N+1;
                    val=this->GetComponent(LineN, ColN);
                    //val=this->GetElement(i, j);
                    M.SetComponent(val, i, j);
                    //M.SetElement(val, LineN, ColN);
                }
            }
        }else if(Line1N<=Line2N  && Col1N>Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=i+Line1N-1;
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else if(Line1N>=Line2N  && Col1N<=Col2N){
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col1N+j-1;
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else{//both 1 > 2
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }
    }
    return M;
}



Matrix_PL Matrix_PL::MinorTo(int LineN, int ColN) const
       {
           Matrix_PL M;
           M=*this;
           // M = this.DelLineTo(LineN);
           // M = M.DelColTo(ColN);
           M.DelLine(LineN);
           M.DelColumn(ColN);
           return M;
       }

       void Matrix_PL::Minor(int LineN, int ColumnN)
       {
           this->DelColumn(ColumnN);
           this->DelLine(LineN);
       }
       double Matrix_PL::AlgSuppl(int LineN, int ColumnN) const
       {
           double d, r;
           int QLines=this->GetQLines(), QColumns=this->GetQColumns();
           Matrix_PL M;// in |C# wa M = new Matrix_PL();
           if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
           {
               r = 666;
           }
           else
           {
               M = *this;
               M = MinorTo(LineN, ColumnN);
               d = M.Determinant();
               r = d;
               if ((LineN + ColumnN)%2 != 0)
               {
                   r *= (-1);
               }
           }
           return r;
       }
        double Matrix_PL::Determinant() const
       {
           double r, d, AlgSpl;
           int RowN;
           int QColumns=this->GetQColumns(), QLines=this->GetQLines();
           if (QColumns != QLines) return 666;
           else
           {
               if (QLines == 1)
               {
                   r = this->y[1 - 1][1 - 1];
               }
               else if (QLines == 2)
               {
                   r = this->y[1 - 1][1 - 1] * this->y[2-1][2-1] - this->y[1 - 1][2 - 1] * this->y[2 - 1][1 - 1];
               }
               else if (QLines == 3)
               {
                   r = this->y[1-1][1-1] * this->y[2-1][2-1] * this->y[3-1][3-1] + this->y[1-1][3-1] * this->y[2-1][1-1] * this->y[3-1][2-1] + this->y[3-1][1-1] * this->y[1-1][2-1] * this->y[2-1][3-1] -
                       this->y[1-1][3-1] * this->y[2-1][2-1] * this->y[3-1][1-1] - this->y[1-1][1-1] * this->y[2-1][3-1] * this->y[3-1][2-1] - this->y[3-1][3-1] * this->y[1-1][2-1] * this->y[2-1][1-1];
               }
               else
               {
                   RowN = 1;
                   r = 0;
                   for (int j = 1; j <= QColumns; j++)
                   {
                       //r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                       r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                   }
               }
           }
           return r;
       }

       Matrix_PL Matrix_PL::UnionMatrix() const
       {
           int QLines = this->GetQLines(), QColumns = this->GetQColumns();
           int TQLines = QColumns, TQColumns = QLines;
           //Matrix_PL MT = new Matrix_PL();
           //MT = this.TransposeTo();
           Matrix_PL MUR;//in C# = new Matrix_PL();
           //double[][] c;
           double CurAlgSuppl;//, det = this.Determinant();
          // c = new double[TQLines][];
           //for (int i = 1; i <= TQLines; i++)
           //{
           //    c[i - 1] = new double[TQColumns];
           //}
           MUR.SetSize(TQLines, TQColumns);
           //
           for (int i = 1; i <= QLines; i++)
           {
               for (int j = 1; j <= QColumns; j++)
               {
                   CurAlgSuppl = this->AlgSuppl(i, j);
                   //c[j - 1][i - 1] = CurAlgSuppl;
                   MUR.SetComponent(CurAlgSuppl, j, i);
               }
           }
           //
           //MUR = new Matrix_PL(c, TQLines, TQColumns);
           return MUR;
       }
       Matrix_PL Matrix_PL::InverseMatrix() const
       {
           Matrix_PL MIR;
           double det = this->Determinant();
           MIR = this->UnionMatrix();
           if (det != 0) MIR = MIR * (1 / det);
           return MIR;
       }


/*QString Matrix_PL::ToString(){
    QString str="", cur;
    str="[[";
    for(int i=1; i<=this->QLins-1; i++){
        str+="[";
        for(int j=1; j<=this->QCols-1; j++){
            cur.setNum(this->y[i-1][j-1]);
            str+=cur;
            str+=", ";
            cur="";
        }
        cur.setNum(this->y[i-1][QCols-1]);
        str+=cur;
        str+="];";
    }
    str+="[";
    //LastLine
    for(int j=1; j<=this->QCols-1; j++){
        cur.setNum(this->y[this->QLins-1][j-1]);
        str+=cur;
        str+=", ";
        cur="";
    }
    //LastElt
    cur.setNum(this->y[this->QLins-1-1][QCols-1]);
    str+=cur;
    str+="]]";
    return str;
}
std::string Matrix_PL::ToStdString(){
    std::string ss;
    QString qs;
    qs=this->ToString();
    ss=qs.toStdString();
    return ss;
}*/

Matrix_PL Matrix_PL::GivensRotationTransformMatrix_PL(int N1, int N2, Matrix_PL*M, TValsShowHide*vsh){
    int QL;
    Matrix_PL T(QL,QL);
    if(M==NULL)M=this;
    QL=M->GetQLines();
    double a11=M->GetComponent(N1, N1), a21=M->GetComponent(N2, N1), c12, s12, denom;
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QL; j++){
            T.SetComponent(0, i, j);
        }
    }
    for(int i=1; i<=QL; i++){
        T.SetComponent(1, i, i);
    }
    if(a21==0){
        c12=1;
        s12=0;
    }else{
        denom=sqrt(a11*a11+a21*a21);
        c12=a11/denom;
        s12=a21/denom;
    }
    writeln(vsh, " T=" +M->ToString());
    writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" +FloatToStr(c12) + " s12=" + FloatToStr(s12));
    T.SetComponent(c12, N1, N1);
    T.SetComponent(c12, N2, N2);
    T.SetComponent(s12, N1, N2);
    T.SetComponent(-s12, N2, N1);
    return T;
}
void Matrix_PL::QRDecomposition(Matrix_PL&Q, Matrix_PL&R,  Matrix_PL*M, TValsShowHide* vsh)
{
    writeln(vsh, "QRDecomposition starts working");
    if (M == NULL) M = this;
    int QL = M->GetQLines();
    int*ns=new int[QL-1];
    //int countTsInLine;
    int jn, ii, jj;
    Q.SetSize(QL, QL);
    for (int i = 1; i <= QL; i++){
        Q.SetComponent(1, i, i);
    }
    Matrix_PL**Ts=new Matrix_PL*[QL-1];
    for (int i = 1; i <= QL - 1; i++)
    {
        ns[i-1] = QL - 1 - i + 1;
        Ts[i - 1] = new Matrix_PL[ns[i - 1]];
    }
    Matrix_PL*TL=NULL;
    Matrix_PL T;//, R=new Matrix_PL(QL, QL);
    R.Assign(*M);
    writeln(vsh, "M="+M->ToString());
    writeln(vsh, "ini Q=" + Q.ToString());
    writeln(vsh, "ini R=" + R.ToString());
    for (int i = 1; i <= QL - 1; i++)
    {
        //countTsInLine = 0;
        for (int j = i + 1; j <= QL; j++)
        {
            //countTsInLine++; //in AddToVector
            writeln(vsh, "i=" + IntToStr(i)+" j="+IntToStr(j));
            //Matrix_PL_VB GivensRotationTransformMatrix_PL(int N1, int N2, Matrix_PL_VB*M=NULL, TValsShowHide*vsh=NULL);
            T = R.GivensRotationTransformMatrix_PL(i, j, NULL, vsh);
            writeln(vsh, "T=" + T.ToString());
            R = T * R;
            writeln(vsh, "cur R=" + R.ToString());
            jn = j - i;
            Ts[i - 1][jn - 1] = T;
        }
    }
    //R is completed, beginning wit Q
    for(int i=1; i<=QL-1; i++){
        ii = QL - 1 - i + 1;
        for (int j = 1; j <= ns[ii - 1]; j++){
            jj = ns[ii - 1] - j + 1;
            T = Ts[ii - 1][jj - 1];
            Q = Q * T;
        }
    }
    Q.Transpose();
    //
    delete[]ns;
    if(TL!=NULL)delete[]TL;
    for(int i=1; i<=QL-1; i++){
        delete[]Ts[i-1];
    }
    delete[]Ts;
    //
    writeln(vsh, "Answer:");
    writeln(vsh,"Q="+Q.ToString()+" R="+R.ToString());
    writeln(vsh, "QRDecomposition finishes working");
    //
}//fn QR decomp


Matrix_PL Matrix_PL::CalcMatrixOfDirCossByEulersAngles (Matrix_PL MEulerAngles){
    Matrix_PL MR(3, 3);
    double gamma = MEulerAngles.GetX() * M_PI / 180,
                       psi = MEulerAngles.GetY() * M_PI / 180,
                       theta = MEulerAngles.GetZ() * M_PI / 180;
                MR.SetComponent(cos(psi) * cos(theta), 1, 1);
                MR.SetComponent(sin(psi) * sin(gamma) - cos(psi) * sin(theta) * cos(gamma), 1, 2);
                MR.SetComponent(sin(psi) * cos(gamma) + cos(psi) * sin(theta) * sin(gamma), 1, 3);
                MR.SetComponent(sin(theta), 2, 1);
                MR.SetComponent(cos(theta) * cos(gamma), 2, 2);
                MR.SetComponent(-cos(theta) * sin(gamma), 2, 3);
                MR.SetComponent(-sin(psi) * cos(theta), 3, 1);
                MR.SetComponent(cos(psi) * sin(gamma) + sin(psi) * sin(theta) * cos(gamma), 3, 2);
                MR.SetComponent(cos(psi) * cos(gamma) - sin(psi) * sin(theta) * sin(gamma), 3, 3);
                return MR;
}

Matrix_PL Matrix_PL::CalcCoordsTransformFromOldCSToNew(Matrix_PL*CoordsInOldCSParam, Matrix_PL*EulerAnglesParam, Matrix_PL*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_PL MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix_PL MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew starts working");
    if(CoordsInOldCSParam!=NULL){
        MCoordsInOldCS=(*(CoordsInOldCSParam));
    }
    writeln(vsh, "MCoordsInOldCS");
    MCoordsInOldCS.StdCOut2D();
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    writeln(vsh, "MEulerAngles");
    MCoordsInOldCS.StdCOut2D();
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    writeln(vsh, "MCSOriginOfNewCSInOld");
    MCSOriginOfNewCSInOld.StdCOut2D();
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.InverseMatrix();
    writeln(vsh, "MDirCoss Inverted");
    M1.StdCOut2D();
    M2=MCoordsInOldCS-MCSOriginOfNewCSInOld;
    writeln(vsh, "M2=MCoordsInOldCS-MCSOriginOfNewCSInOld");
    M2.StdCOut2D();
    writeln(vsh, "M3=M1*M2");
    M3=M1*M2;
    M3.StdCOut2D();
    MCoordsInNewCS=M3;
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew finishes working");
    return MCoordsInNewCS;
    /*
        Matrix M6, M7 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        //M7 = M2.TransposeTo();
        M7 = M2.InverseMatrix();
        M6 = M1 - M3;
        M4 = M7 * M6;
    */
}

Matrix_PL Matrix_PL::CalcCoordsTransformFromNewCSToOld(Matrix_PL*CoordsInNewCSParam, Matrix_PL*EulerAnglesParam, Matrix_PL*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_PL MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix_PL MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    if(CoordsInNewCSParam!=NULL){
        MCoordsInNewCS=(*(CoordsInNewCSParam));
    }
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    // Matrix      CalcMatrixOfDirCossByEulersAngles(Matrix MEulerAngles);
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    /*
        Matrix M6 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        M6 = M2 * M1;
        M4 = M6 + M3;
    */
}

QString Matrix_PL::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_PL::ColumnToString(int ColN, QString delim, bool useBrackets){
    int QL=this->GetQLines();
    QString s="", sn;
    if(ColN>=1 && ColN<=this->GetQColumns()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QL-1; i++){
            sn.setNum(this->GetComponent(i, ColN));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(QL, ColN));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_PL::ToString(QString delimElem, QString delimRow, bool useBrackets){
    QString line, s="";
    int QL=this->GetQLines();
    if(useBrackets){
        s=s+"[";
    }
    for(int i=1; i<=QL-1; i++){
        line=LineToString(i, delimElem, useBrackets);
        s=s+line;
        s=s+delimRow;
    }
    line=this->LineToString(QL, delimElem, useBrackets);
    s=s+line;
    if(useBrackets){
        s=s+"]";
    }
}
void Matrix_PL::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn
void Matrix_PL::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    QString QS=this->ToString( delimElem, delimRow, useBrackets);
    std::string ss=QS.toStdString();
    std::cout<<ss<<std::endl;
}

// }


//----------------------------------------------------------------------------
//class Matrix_V{
//    std::vector<std::vector<double>>y;
//    public:
Matrix_VS::Matrix_VS(int QLins, int QCols){
    //this-Construct();
    this->SetSize(QLins, QCols);
}
Matrix_VS::Matrix_VS(double**y, int QLins, int QCols){
    //this->Construct();
    this->Set(y, QLins, QCols);
}
Matrix_VS::Matrix_VS(std::vector<std::vector<double>>y){
    //this->Construct();
    this->Set(y);
}
Matrix_VS::Matrix_VS(double*y, int Q, bool ColOfVectorNotHorLine){
    //this->Construct();
    this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_VS::Matrix_VS(std::vector<double>y,  bool ColOfVectorNotHorLine){
    //this->Construct();
    int Q=y.size();
    this->Set(y,ColOfVectorNotHorLine);
}
Matrix_VS::Matrix_VS(double x, double y, double z){
    //this->Construct();
    this->Set(x, y, z);
}
Matrix_VS::Matrix_VS(const Matrix_VS&obj){
    //this->Construct();
    this->Assign(obj);
}
//void Matrix_VB::Construct(){ this->SetNullIni(); }
void Matrix_VS::SetNull(){
    int QLines=this->GetQLines();
    //for(int i=1; i<=QLines; i++){//possible but no need
    //    this->y[i-1].clear();
   // }
    this->y.clear();
}
//void Matrix_VB::SetNullIni(){ this->y=NULL; this->QLins=0; this->QCols=0; }
Matrix_VS::~Matrix_VS(){
    //this->SetNull();//possible but no need
}
void Matrix_VS::Assign(const Matrix_VS&obj){
    this->SetNull();
    std::vector<double>curRow;
    double val;
    int QLins=obj.GetQLines(), QCols=obj.GetQColumns();
    for(int i=1; i<=QLins; i++){
        curRow.clear();
        for(int j=1; j<=QCols; j++){
            val=obj.GetComponent(i, j);
            curRow.push_back(val);
        }
        this->y.push_back(curRow);
    }
}
Matrix_VS Matrix_VS::operator = (const Matrix_VS&obj){
    this->Assign(obj);
    return*this;
}
void Matrix_VS::SetSize(int QLins, int QCols){
    //Array2DSize oldSize, newSize;
    //newSize.Set(QLins, QCols);
    Array2DSetSize(this->y, QLins, QCols);
}
void Matrix_VS::Set(double**y, int QLins, int QCols){
    //this->SetNull();
    this->SetSize(QLins, QCols);
    if(y!=NULL){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->y[i-1][j-1]=y[i-1][j-1];
            }
        }
    }else{
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; i++){
                this->y[i-1][j-1]=0;
            }
        }
    }
}
void Matrix_VS::Set(std::vector<std::vector<double>>y){
    //this->SetNull();
    int QLins=y.size(), QCols=y[1-1].size();
    this->SetSize(QLins, QCols);
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            this->y[i-1][j-1]=y[i-1][j-1];
        }
    }
}

void Matrix_VS::Set(double*y, int Q, bool ColOfVectorNotHorLine){
    if(ColOfVectorNotHorLine){
        this->SetSize(Q, 1);
        for(int i=1; i<=Q; i++){
            for(int j=1; j<=1; j++){
                this->y[i-1][j-1]=y[i-1];
            }
        }
    }else{
        this->SetSize(1, Q);
        for(int i=1; i<=1; i++){
            for(int j=1; j<=Q; j++){
                this->y[i-1][j-1]=y[j-1];
            }
        }
    }
}
void  Matrix_VS::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->Set(y.data(), ColOfVectorNotHorLine);
}
void Matrix_VS::Set(double x, double y, double z){
     this->SetNull();
     int QLins=3;
     int QCols=1;
     this->SetSize(QLins, QCols);
     this->y[1-1][1-1]=x;
     this->y[2-1][1-1]=y;
     this->y[3-1][1-1]=z;
}
int Matrix_VS::GetQLines() const { return this->y.size(); }
int Matrix_VS::GetQColumns() const { return this->y[1-1].size(); }
double Matrix_VS::GetComponent(int LineN, int ColN) const{
    double y=0;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        y=this->y[LineN-1][ColN-1];
    }
    return y;
}
void Matrix_VS::SetComponent(double val, int LineN, int ColN){
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        this->y[LineN-1][ColN-1]=val;
    }
}
Matrix_VS Matrix_VS::VectorOfLineN(int LineN){
    Matrix_VS M;
    bool LineNotColumn=false;
    std::vector<double>row;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins){
        for(int i=1; i<=QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, LineNotColumn);
    return M;
}
Matrix_VS Matrix_VS::MatrixLineN(int LineN){
    Matrix_VS M;
    bool LineNotColumn=true;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    std::vector<double>row;
    if(LineN>=1 && LineN<=QLins){
        for(int i=1; i<=QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, LineNotColumn);
    return M;
}
Matrix_VS Matrix_VS::VectorOfColN(int ColN){
    Matrix_VS M;
    bool LineNotColumn=false;
    std::vector<double>row;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(ColN>=1 && ColN<=QCols){
        for(int i=1; i<=QLins; i++){
            row.push_back(this->y[i-1][ColN-1]);
        }
    }
    M.Set(row, LineNotColumn);
    return M;
}
std::vector<double> Matrix_VS::GetLineN(int LineN){
    std::vector<double>R;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins){
        for(int i=1; i<=QCols; i++){
            R.push_back(y[LineN-1][i-1]);
        }
    }
    return R;
}
std::vector<double>Matrix_VS::GetColN(int ColN){
    std::vector<double>R;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(ColN>=1 && ColN<=QCols){
        for(int i=1; i<=QLins; i++){
            R.push_back(y[i-1][ColN-1]);
        }
    }
    return R;
}
Matrix_VS Matrix_VS::operator +(const Matrix_VS&obj){
    double x;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(QLins==obj.GetQLines() && QCols==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->y[i-1][j-1]+obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_VS Matrix_VS::operator -(const Matrix_VS&obj){
    double x;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(QLins==obj.GetQLines() && QCols==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->y[i-1][j-1]-obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_VS Matrix_VS::operator *(const Matrix_VS&obj){
    /*double x;
    int QM;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(QCols==obj.GetQLines()){
        QM=QCols;
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                for(int k=1; k<=QM; k++){
                    x=this->y[i-1][k-1]-obj.y[k-1][j-1];
                    this->y[i-1][j-1]=x;
                }
            }
        }
    }
    return *this;*/
    double x;
    Matrix_VS MT=obj;
    Matrix_VS M1=(*(this));
    //Matrix *M2=&obj;//invalid conversion from const Matrix_PS* to Matrix_PS* [-fpermissive]
    //Matrix *M2=obj;//cannot convert const Matrix_PS to Matrix_PS* in initialization
    Matrix_VS *M2;
    //M2=&obj;
    //M2=obj;//cannot convert const Matrix to Matrix* in assignment
    //M2=MT;//cannot convert const Matrix to Matrix* in assignment
    M2=&MT;
    //Matrix M3;
    int QL1, QL2, QL3, QC1, QC2, QC3, QM;
    QL1=this->GetQLines(), QL2=obj.GetQLines(), QC1=this->GetQColumns(), QC2=obj.GetQColumns();
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        this->SetSize(QL3, QC3);
        //M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2->GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                //M3.SetComponent(x3, i, j);
                this->SetComponent(x3, i, j);
            }
        }
    }
    //(*(this))=M3;
    return *this;
}
Matrix_VS Matrix_VS::operator /(const Matrix_VS&obj){
    Matrix_VS MR, MI;
    MI = obj.InverseMatrix();
    MR = MI * (*(this));
    return MR;
}

Matrix_VS Matrix_VS::operator *(double x){
    double cur;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
           cur=this->y[i-1][j-1]*x;
           this->y[i-1][j-1]=cur;
        }
    }
    return *this;
}


void  Matrix_VS::SetLine(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    double*defaultVal=NULL;  //defaultVal=new double; (*(defaultVal))=0; // no need let em be random, af D wi be 0
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();//, Ladded;
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, QDefaultValuesBefore=0;
    std::vector<double> row1;
    Array1DAssign(row1, x, Q);
    //std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
    std::vector<double> row2;
    std::vector<double>* VP=NULL;
    if(N>=1 && N<=QLines){
        if(DefaulsAreZerosNotOwnVals){
            row2= GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, QColumns);
        }else{
            row2 = GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, QColumns);
        }
        Array2DSetExtRowN(this->y, N, row2);
    }
}
void  Matrix_VS::SetLine(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    this->SetLine(N, x.data(), x.size(), whatN1, QDfltValsBefore, DefaulsAreZerosNotOwnVals);
}
void  Matrix_VS::SetColumn(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
    std::vector<double> row1;
    Array1DAssign(row1, x, Q);
    std::vector<double> row2;// = DefaulsAreZerosNotOwnVals==true? GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, this->GetQLines()); : GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, this->GetQLines());
    std::vector<double> ColumnN=this->GetColN(N);
    int QColumns=this->GetQColumns();
    if(N>=1 && N<=QColumns){
        if(DefaulsAreOwnValsNotZeros){
            row2 = GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, this->GetQLines());
        }else{
            row2 = GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, this->GetQLines());
        }
        //template<typename T>Array2DSetIneRow(std::vector<std::vector<T>>&X, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
        Array2DSetIneRow(this->y, N, row2);
    }
}
void  Matrix_VS::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
    this->SetColumn(N, x.data(), x.size(),  whatN1, QDfltValsBefore, DefaulsAreOwnValsNotZeros);
}
//
void Matrix_VS::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double>row0, row;
    Array1DAssign(row0, x, L);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DAddExtRow(this->y, row);
}
void Matrix_VS::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double> row;
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DAddExtRow(this->y, row);
}
void Matrix_VS::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double>row0, row;
    Array1DAssign(row0, x, L);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DAddIneRow(this->y, row);
}
void Matrix_VS::AddColumn(std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double>row;
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DAddIneRow(this->y, row);
}

void Matrix_VS::InsLine(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    std::vector<double> row, row0;
    Array1DAssign(row0, x, Q);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DInsExtRow(this->y, N, row);
}
void Matrix_VS::InsLine(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    std::vector<double> row;//, row0;
    //Array1DAssign(row0, x, Q);
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DInsExtRow(this->y, N, row);
}
void Matrix_VS::InsColumn(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    std::vector<double> row, row0;
    Array1DAssign(row0, x, Q);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DInsIneRow(this->y, N, row);
}
void Matrix_VS::InsColumn(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    std::vector<double> row;
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DInsIneRow(this->y, N, row);
}
void Matrix_VS::DelLine(int N){
   Array2DDelExtRow(this->y, N);
}
void Matrix_VS::DelColumn(int N){
    Array2DDelIneRow(this->y, N);
}





//
//
void Matrix_VS::Transpose(){
   Array2DTranspose(this->y);
}
Matrix_VS Matrix_VS::TransposeTo(){
    Matrix_VS M=*this;
    M.Transpose();
    return M;
}
//
void Matrix_VS::SetX(double val){
    if(this->GetQLines()>=1){
        this->SetComponent(val, 1, 1);
    }
}

void Matrix_VS::SetY(double val){
    if(this->GetQLines()>=2){
        this->SetComponent(val, 2, 1);
    }
}
void Matrix_VS::SetZ(double val){
    if(this->GetQLines()>=3){
        this->SetComponent(val, 3, 1);
    }
}
double Matrix_VS::GetX(){
    return this->y[1-1][1-1];
}

double Matrix_VS::GetY(){
   double y;
   if(this->GetQLines()>=2){
       y=this->y[2-1][1-1];
   }
   return y;
}

double Matrix_VS::GetZ(){
    double y;
    if(this->GetQLines()>=3){
        y=this->y[3-1][1-1];
    }
    return y;
}


Matrix_VS Matrix_VS::SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N){
    Matrix_VS M;
    int QLins=this->GetQLines(), QCols=this->GetQColumns(), QLinsNew=0, QColsNew=0, LineN, ColN;
    double val;
    if(Line1N>=1 && Line1N<=QLins && Line2N>=1 && Line2N<=QLins && Col1N>=1 && Col1N<=QCols && Col2N>=1 && Col2N<=QCols){
        if(Line1N<=Line2N  && Col1N<=Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            //for(int i=Line1N; i<=Line2N; i++){
            for(int i=1; i<=QLinsNew; i++){
                //LineN=i-Line1N+1;
                LineN=i+Line1N-1;
                for(int j=Col1N; j<=Col2N; j++){
                    ColN=Col1N+j-1;
                    //ColN=j-Col1N+1;
                    val=this->GetComponent(LineN, ColN);
                    //val=this->GetElement(i, j);
                    M.SetComponent(val, i, j);
                    //M.SetElement(val, LineN, ColN);
                }
            }
        }else if(Line1N<=Line2N  && Col1N>Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=i+Line1N-1;
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else if(Line1N>=Line2N  && Col1N<=Col2N){
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col1N+j-1;
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else{//both 1 > 2
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }
    }
    return M;
}


Matrix_VS Matrix_VS::MinorTo(int LineN, int ColN) const
       {
           Matrix_VS M;
           M=*this;
           // M = this.DelLineTo(LineN);
           // M = M.DelColTo(ColN);
           M.DelLine(LineN);
           M.DelColumn(ColN);
           return M;
       }

       void Matrix_VS::Minor(int LineN, int ColumnN)
       {
           this->DelColumn(ColumnN);
           this->DelLine(LineN);
       }
       double Matrix_VS::AlgSuppl(int LineN, int ColumnN) const
       {
           double d, r;
           int QLines=this->GetQLines(), QColumns=this->GetQColumns();
           Matrix_VS M;// in |C# wa M = new Matrix_VB();
           if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
           {
               r = 666;
           }
           else
           {
               M = *this;
               M = MinorTo(LineN, ColumnN);
               d = M.Determinant();
               r = d;
               if ((LineN + ColumnN)%2 != 0)
               {
                   r *= (-1);
               }
           }
           return r;
       }
        double Matrix_VS::Determinant() const
       {
           double r, d, AlgSpl;
           int RowN;
           int QColumns=this->GetQColumns(), QLines=this->GetQLines();
           if (QColumns != QLines) return 666;
           else
           {
               if (QLines == 1)
               {
                   r = this->y[1 - 1][1 - 1];
               }
               else if (QLines == 2)
               {
                   r = this->y[1 - 1][1 - 1] * this->y[2-1][2-1] - this->y[1 - 1][2 - 1] * this->y[2 - 1][1 - 1];
               }
               else if (QLines == 3)
               {
                   r = this->y[1-1][1-1] * this->y[2-1][2-1] * this->y[3-1][3-1] + this->y[1-1][3-1] * this->y[2-1][1-1] * this->y[3-1][2-1] + this->y[3-1][1-1] * this->y[1-1][2-1] * this->y[2-1][3-1] -
                       this->y[1-1][3-1] * this->y[2-1][2-1] * this->y[3-1][1-1] - this->y[1-1][1-1] * this->y[2-1][3-1] * this->y[3-1][2-1] - this->y[3-1][3-1] * this->y[1-1][2-1] * this->y[2-1][1-1];
               }
               else
               {
                   RowN = 1;
                   r = 0;
                   for (int j = 1; j <= QColumns; j++)
                   {
                       //r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                       r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                   }
               }
           }
           return r;
       }

       Matrix_VS Matrix_VS::UnionMatrix() const
       {
           int QLines = this->GetQLines(), QColumns = this->GetQColumns();
           int TQLines = QColumns, TQColumns = QLines;
           //Matrix_VB MT = new Matrix_VB();
           //MT = this.TransposeTo();
           Matrix_VS MUR;//in C# = new Matrix_VB();
           //double[][] c;
           double CurAlgSuppl;//, det = this.Determinant();
          // c = new double[TQLines][];
           //for (int i = 1; i <= TQLines; i++)
           //{
           //    c[i - 1] = new double[TQColumns];
           //}
           MUR.SetSize(TQLines, TQColumns);
           //
           for (int i = 1; i <= QLines; i++)
           {
               for (int j = 1; j <= QColumns; j++)
               {
                   CurAlgSuppl = this->AlgSuppl(i, j);
                   //c[j - 1][i - 1] = CurAlgSuppl;
                   MUR.SetComponent(CurAlgSuppl, j, i);
               }
           }
           //
           //MUR = new Matrix_VB(c, TQLines, TQColumns);
           return MUR;
       }
       Matrix_VS Matrix_VS::InverseMatrix() const
       {
           Matrix_VS MIR;
           double det = this->Determinant();
           MIR = this->UnionMatrix();
           if (det != 0) MIR = MIR * (1 / det);
           return MIR;
       }



/*QString Matrix_V::ToString(){
    QString str="", cur;
    str="[[";
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    for(int i=1; i<=QLins-1; i++){
        str+="[";
        for(int j=1; j<=QCols-1; j++){
            cur.setNum(this->y[i-1][j-1]);
            str+=cur;
            str+=", ";
            cur="";
        }
        cur.setNum(this->y[i-1][QCols-1]);
        str+=cur;
        str+="];";
    }
    str+="[";
    //LastLine
    for(int j=1; j<=QCols-1; j++){
        cur.setNum(this->y[QLins-1][j-1]);
        str+=cur;
        str+=", ";
        cur="";
    }
    //LastElt
    cur.setNum(this->y[QLins-1-1][QCols-1]);
    str+=cur;
    str+="]]";
    return str;
}
std::string Matrix_V::ToStdString(){
    std::string ss;
    QString qs;
    qs=this->ToString();
    ss=qs.toStdString();
    return ss;
}*/
//Matrix_VB GivensRotationTransformMatrix(int N1, int N2, Matrix_VB*M=NULL, TValsShowHide*vsh=NULL);
Matrix_VS Matrix_VS::GivensRotationTransformMatrix(int N1, int N2, Matrix_VS*M, TValsShowHide*vsh){
    int QL;
    Matrix_VS T(QL,QL);
    if(M==NULL)M=this;
    QL=M->GetQLines();
    double a11=M->GetComponent(N1, N1), a21=M->GetComponent(N2, N1), c12, s12, denom;
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QL; j++){
            T.SetComponent(0, i, j);
        }
    }
    for(int i=1; i<=QL; i++){
        T.SetComponent(1, i, i);
    }
    if(a21==0){
        c12=1;
        s12=0;
    }else{
        denom=sqrt(a11*a11+a21*a21);
        c12=a11/denom;
        s12=a21/denom;
    }
    writeln(vsh, " T=" +M->ToString());
    writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" + FloatToStr(c12) + " s12=" + FloatToStr(s12));
    T.SetComponent(c12, N1, N1);
    T.SetComponent(c12, N2, N2);
    T.SetComponent(s12, N1, N2);
    T.SetComponent(-s12, N2, N1);
    return T;
}
//void QRDecomposition(Matrix_VB&Q, Matrix_VB&R,  Matrix_VB*M=NULL, TValsShowHide* vsh = NULL);
void Matrix_VS::QRDecomposition(Matrix_VS&Q, Matrix_VS&R,  Matrix_VS*M, TValsShowHide* vsh)
{
    writeln(vsh, "QRDecomposition starts working");
    if (M == NULL) M = this;
    int QL = M->GetQLines();
    std::vector<int>ns;// = new int[QL-1];
    //int countTsInLine;
    int jn, ii, jj;
    Q.SetSize(QL, QL);
    for (int i = 1; i <= QL; i++)
    {
        Q.SetComponent(1, i, i);
    }
    std::vector<std::vector<Matrix_VS>>Ts;
    std::vector<Matrix_VS>T1;
    Matrix_VS M1;
    for (int i = 1; i <= QL - 1; i++)
    {
        ns.push_back(QL - 1 - i + 1);
        T1.clear();
        for(int j=1; j<=ns[i - 1]; j++){
            T1.push_back(M1);
        }
        Ts.push_back(T1);
    }
    std::vector<Matrix_VS>TL;
    Matrix_VS T;//, R=new Matrix(QL, QL);
    R.Assign(*M);
    writeln(vsh, "M="+M->ToString());
    writeln(vsh, "ini Q=" + Q.ToString());
    writeln(vsh, "ini R=" + R.ToString());
    for (int i = 1; i <= QL - 1; i++)
    {
        //countTsInLine = 0;
        for (int j = i + 1; j <= QL; j++)
        {
            //countTsInLine++; //in AddToVector
            writeln(vsh, "i=" + IntToStr(i)+" j="+IntToStr(j));
            T = R.GivensRotationTransformMatrix(i, j, NULL, vsh);
            writeln(vsh, "T=" + T.ToString());
            R = T * R;
            writeln(vsh, "cur R=" + R.ToString());
            jn = j - i;
            Ts[i - 1][jn - 1] = T;
        }
    }
    //R is completed, beginning wit Q
    for(int i=1; i<=QL-1; i++){
        ii = QL - 1 - i + 1;
        for (int j = 1; j <= ns[ii - 1]; j++)
        {
            jj = ns[ii - 1] - j + 1;
            T = Ts[ii - 1][jj - 1];
            Q = Q * T;
        }
    }
    Q.Transpose();
    //
    writeln(vsh, "Answer:");
    writeln(vsh,"Q="+Q.ToString()+" R="+R.ToString());
    writeln(vsh, "QRDecomposition finishes working");

}//fn QR decomp


Matrix_VS Matrix_VS::CalcMatrixOfDirCossByEulersAngles (Matrix_VS MEulerAngles){
    Matrix_VS MR(3, 3);
    double gamma = MEulerAngles.GetX() * M_PI / 180,
                       psi = MEulerAngles.GetY() * M_PI / 180,
                       theta = MEulerAngles.GetZ() * M_PI / 180;
                MR.SetComponent(cos(psi) * cos(theta), 1, 1);
                MR.SetComponent(sin(psi) * sin(gamma) - cos(psi) * sin(theta) * cos(gamma), 1, 2);
                MR.SetComponent(sin(psi) * cos(gamma) + cos(psi) * sin(theta) * sin(gamma), 1, 3);
                MR.SetComponent(sin(theta), 2, 1);
                MR.SetComponent(cos(theta) * cos(gamma), 2, 2);
                MR.SetComponent(-cos(theta) * sin(gamma), 2, 3);
                MR.SetComponent(-sin(psi) * cos(theta), 3, 1);
                MR.SetComponent(cos(psi) * sin(gamma) + sin(psi) * sin(theta) * cos(gamma), 3, 2);
                MR.SetComponent(cos(psi) * cos(gamma) - sin(psi) * sin(theta) * sin(gamma), 3, 3);
                return MR;
}

Matrix_VS Matrix_VS::CalcCoordsTransformFromOldCSToNew(Matrix_VS*CoordsInOldCSParam, Matrix_VS*EulerAnglesParam, Matrix_VS*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_VS MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix_VS MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew starts working");
    if(CoordsInOldCSParam!=NULL){
        MCoordsInOldCS=(*(CoordsInOldCSParam));
    }
    writeln(vsh, "MCoordsInOldCS");
    MCoordsInOldCS.StdCOut2D();
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    writeln(vsh, "MEulerAngles");
    MCoordsInOldCS.StdCOut2D();
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    writeln(vsh, "MCSOriginOfNewCSInOld");
    MCSOriginOfNewCSInOld.StdCOut2D();
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.InverseMatrix();
    writeln(vsh, "MDirCoss Inverted");
    M1.StdCOut2D();
    M2=MCoordsInOldCS-MCSOriginOfNewCSInOld;
    writeln(vsh, "M2=MCoordsInOldCS-MCSOriginOfNewCSInOld");
    M2.StdCOut2D();
    writeln(vsh, "M3=M1*M2");
    M3=M1*M2;
    M3.StdCOut2D();
    MCoordsInNewCS=M3;
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew finishes working");
    return MCoordsInNewCS;
    /*
        Matrix M6, M7 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        //M7 = M2.TransposeTo();
        M7 = M2.InverseMatrix();
        M6 = M1 - M3;
        M4 = M7 * M6;
    */
}

Matrix_VS Matrix_VS::CalcCoordsTransformFromNewCSToOld(Matrix_VS*CoordsInNewCSParam, Matrix_VS*EulerAnglesParam, Matrix_VS*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_VS MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix_VS MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    if(CoordsInNewCSParam!=NULL){
        MCoordsInNewCS=(*(CoordsInNewCSParam));
    }
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    // Matrix      CalcMatrixOfDirCossByEulersAngles(Matrix MEulerAngles);
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    /*
        Matrix M6 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        M6 = M2 * M1;
        M4 = M6 + M3;
    */
}


QString Matrix_VS::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_VS::ColumnToString(int ColN, QString delim, bool useBrackets){
    int QL=this->GetQLines();
    QString s="", sn;
    if(ColN>=1 && ColN<=this->GetQColumns()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QL-1; i++){
            sn.setNum(this->GetComponent(i, ColN));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(QL, ColN));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_VS::ToString(QString delimElem, QString delimRow, bool useBrackets){
    QString line, s="";
    int QL=this->GetQLines();
    if(useBrackets){
        s=s+"[";
    }
    for(int i=1; i<=QL-1; i++){
        line=LineToString(i, delimElem, useBrackets);
        s=s+line;
        s=s+delimRow;
    }
    line=this->LineToString(QL, delimElem, useBrackets);
    s=s+line;
    if(useBrackets){
        s=s+"]";
    }
}
void Matrix_VS::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s+="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn
void Matrix_VS::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    QString QS=this->ToString( delimElem, delimRow, useBrackets);
    std::string ss=QS.toStdString();
    std::cout<<ss<<std::endl;
}

   // };
    //};
//};




//----------------------------------------------------------------------------
//class Matrix_VL{
//    std::vector<std::vector<double>>y;
//    public:
Matrix_VL::Matrix_VL(int QLins, int QCols){
    //this-Construct();
    this->SetSize(QLins, QCols);
}
Matrix_VL::Matrix_VL(double**y, int QLins, int QCols){
    //this->Construct();
    this->Set(y, QLins, QCols);
}
Matrix_VL::Matrix_VL(std::vector<std::vector<double>>y){
    //this->Construct();
    this->Set(y);
}
Matrix_VL::Matrix_VL(double*y, int Q, bool ColOfVectorNotHorLine){
    //this->Construct();
    this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_VL::Matrix_VL(std::vector<double>y,  bool ColOfVectorNotHorLine){
    //this->Construct();
    int Q=y.size();
    this->Set(y,ColOfVectorNotHorLine);
}
Matrix_VL::Matrix_VL(double x, double y, double z){
    //this->Construct();
    this->Set(x, y, z);
}
Matrix_VL::Matrix_VL(const Matrix_VL&obj){
    //this->Construct();
    this->Assign(obj);
}
//void Matrix_VB::Construct(){ this->SetNullIni(); }
void Matrix_VL::SetNull(){
    int QLines=this->GetQLines();
    //for(int i=1; i<=QLines; i++){//possible but no need
    //    this->y[i-1].clear();
   // }
    this->y.clear();
}
//void Matrix_VB::SetNullIni(){ this->y=NULL; this->QLins=0; this->QCols=0; }
Matrix_VL::~Matrix_VL(){
    //this->SetNull();//possible but no need
}
void Matrix_VL::Assign(const Matrix_VL&obj){
    this->SetNull();
    std::vector<double>curRow;
    double val;
    int QLins=obj.GetQLines(), QCols=obj.GetQColumns();
    for(int i=1; i<=QLins; i++){
        curRow.clear();
        for(int j=1; j<=QCols; j++){
            val=obj.GetComponent(i, j);
            curRow.push_back(val);
        }
        this->y.push_back(curRow);
    }
}
Matrix_VL Matrix_VL::operator = (const Matrix_VL&obj){
    this->Assign(obj);
    return*this;
}
void Matrix_VL::SetSize(int QLins, int QCols){
    //Array2DSize oldSize, newSize;
    //newSize.Set(QLins, QCols);
    Array2DSetSize(this->y, QLins, QCols);
}
void Matrix_VL::Set(double**y, int QLins, int QCols){
    //this->SetNull();
    this->SetSize(QLins, QCols);
    if(y!=NULL){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->y[i-1][j-1]=y[i-1][j-1];
            }
        }
    }else{
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; i++){
                this->y[i-1][j-1]=0;
            }
        }
    }
}
void Matrix_VL::Set(std::vector<std::vector<double>>y){
    //this->SetNull();
    int QLins=y.size(), QCols=y[1-1].size();
    this->SetSize(QLins, QCols);
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            this->y[i-1][j-1]=y[i-1][j-1];
        }
    }
}

void Matrix_VL::Set(double*y, int Q, bool ColOfVectorNotHorLine){
    if(ColOfVectorNotHorLine){
        this->SetSize(Q, 1);
        for(int i=1; i<=Q; i++){
            for(int j=1; j<=1; j++){
                this->y[i-1][j-1]=y[i-1];
            }
        }
    }else{
        this->SetSize(1, Q);
        for(int i=1; i<=1; i++){
            for(int j=1; j<=Q; j++){
                this->y[i-1][j-1]=y[j-1];
            }
        }
    }
}
void  Matrix_VL::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->Set(y.data(), ColOfVectorNotHorLine);
}
void Matrix_VL::Set(double x, double y, double z){
     this->SetNull();
     int QLins=3;
     int QCols=1;
     this->SetSize(QLins, QCols);
     this->y[1-1][1-1]=x;
     this->y[2-1][1-1]=y;
     this->y[3-1][1-1]=z;
}
int Matrix_VL::GetQLines() const { return this->y.size(); }
int Matrix_VL::GetQColumns() const { return this->y[1-1].size(); }
double Matrix_VL::GetComponent(int LineN, int ColN) const{
    double y=0;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        y=this->y[LineN-1][ColN-1];
    }
    return y;
}
void Matrix_VL::SetComponent(double val, int LineN, int ColN){
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        this->y[LineN-1][ColN-1]=val;
    }
}
Matrix_VL Matrix_VL::VectorOfLineN(int LineN){
    Matrix_VL M;
    bool LineNotColumn=false;
    std::vector<double>row;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins){
        for(int i=1; i<=QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, LineNotColumn);
    return M;
}
Matrix_VL Matrix_VL::MatrixLineN(int LineN){
    Matrix_VL M;
    bool LineNotColumn=true;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    std::vector<double>row;
    if(LineN>=1 && LineN<=QLins){
        for(int i=1; i<=QCols; i++){
            row.push_back(this->y[LineN-1][i-1]);
        }
    }
    M.Set(row, LineNotColumn);
    return M;
}
Matrix_VL Matrix_VL::VectorOfColN(int ColN){
    Matrix_VL M;
    bool LineNotColumn=false;
    std::vector<double>row;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(ColN>=1 && ColN<=QCols){
        for(int i=1; i<=QLins; i++){
            row.push_back(this->y[i-1][ColN-1]);
        }
    }
    M.Set(row, LineNotColumn);
    return M;
}
std::vector<double> Matrix_VL::GetLineN(int LineN){
    std::vector<double>R;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins){
        for(int i=1; i<=QCols; i++){
            R.push_back(y[LineN-1][i-1]);
        }
    }
    return R;
}
std::vector<double>Matrix_VL::GetColN(int ColN){
    std::vector<double>R;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(ColN>=1 && ColN<=QCols){
        for(int i=1; i<=QLins; i++){
            R.push_back(y[i-1][ColN-1]);
        }
    }
    return R;
}
Matrix_VL Matrix_VL::operator +(const Matrix_VL&obj){
    double x;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(QLins==obj.GetQLines() && QCols==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->y[i-1][j-1]+obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_VL Matrix_VL::operator -(const Matrix_VL&obj){
    double x;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(QLins==obj.GetQLines() && QCols==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->y[i-1][j-1]-obj.y[i-1][j-1];
                this->y[i-1][j-1]=x;
            }
        }
    }
    return *this;
}
Matrix_VL Matrix_VL::operator *(const Matrix_VL&obj){
    /*double x;
    int QM;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(QCols==obj.GetQLines()){
        QM=QCols;
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                for(int k=1; k<=QM; k++){
                    x=this->y[i-1][k-1]-obj.y[k-1][j-1];
                    this->y[i-1][j-1]=x;
                }
            }
        }
    }
    return *this;*/
    double x;
    Matrix_VL MT=obj;
    Matrix_VL M1=(*(this));
    //Matrix *M2=&obj;//invalid conversion from const Matrix_PS* to Matrix_PS* [-fpermissive]
    //Matrix *M2=obj;//cannot convert const Matrix_PS to Matrix_PS* in initialization
    Matrix_VL *M2;
    //M2=&obj;
    //M2=obj;//cannot convert const Matrix to Matrix* in assignment
    //M2=MT;//cannot convert const Matrix to Matrix* in assignment
    M2=&MT;
    //Matrix M3;
    int QL1, QL2, QL3, QC1, QC2, QC3, QM;
    QL1=this->GetQLines(), QL2=obj.GetQLines(), QC1=this->GetQColumns(), QC2=obj.GetQColumns();
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        this->SetSize(QL3, QC3);
        //M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2->GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                //M3.SetComponent(x3, i, j);
                this->SetComponent(x3, i, j);
            }
        }
    }
    //(*(this))=M3;
    return *this;
}
Matrix_VL Matrix_VL::operator /(const Matrix_VL&obj){
    Matrix_VL MR, MI;
    MI = obj.InverseMatrix();
    MR = MI * (*(this));
    return MR;
}

Matrix_VL Matrix_VL::operator *(double x){
    double cur;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
           cur=this->y[i-1][j-1]*x;
           this->y[i-1][j-1]=cur;
        }
    }
    return *this;
}

void  Matrix_VL::SetLine(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    double*defaultVal=NULL;  //defaultVal=new double; (*(defaultVal))=0; // no need let em be random, af D wi be 0
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();//, Ladded;
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, QDefaultValuesBefore=0;
    std::vector<double> row1;
    Array1DAssign(row1, x, Q);
    //std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
    std::vector<double> row2;
    std::vector<double>* VP=NULL;
    if(N>=1 && N<=QLines){
        if(DefaulsAreZerosNotOwnVals){
            row2= GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, QColumns);
        }else{
            row2 = GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, QColumns);
        }
        Array2DSetExtRowN(this->y, N, row2);
    }
}
void  Matrix_VL::SetLine(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    this->SetLine(N, x.data(), x.size(), whatN1, QDfltValsBefore, DefaulsAreZerosNotOwnVals);
}
void  Matrix_VL::SetColumn(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
    std::vector<double> row1;
    Array1DAssign(row1, x, Q);
    std::vector<double> row2;// = DefaulsAreZerosNotOwnVals==true? GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, this->GetQLines()); : GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, this->GetQLines());
    std::vector<double> ColumnN=this->GetColN(N);
    int QColumns=this->GetQColumns();
    if(N>=1 && N<=QColumns){
        if(DefaulsAreOwnValsNotZeros){
            row2 = GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, this->GetQLines());
        }else{
            row2 = GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, this->GetQLines());
        }
        //template<typename T>Array2DSetIneRow(std::vector<std::vector<T>>&X, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
        Array2DSetIneRow(this->y, N, row2);
    }
}
void  Matrix_VL::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
    this->SetColumn(N, x.data(), x.size(),  whatN1, QDfltValsBefore, DefaulsAreOwnValsNotZeros);
}
//
void Matrix_VL::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double>row0, row;
    Array1DAssign(row0, x, L);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DAddExtRow(this->y, row);
}
void Matrix_VL::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double> row;
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DAddExtRow(this->y, row);
}
void Matrix_VL::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double>row0, row;
    Array1DAssign(row0, x, L);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DAddIneRow(this->y, row);
}
void Matrix_VL::AddColumn(std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
        this->SetNull();
    }
    std::vector<double>row;
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DAddIneRow(this->y, row);
}

void Matrix_VL::InsLine(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    std::vector<double> row, row0;
    Array1DAssign(row0, x, Q);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DInsExtRow(this->y, N, row);
}
void Matrix_VL::InsLine(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    std::vector<double> row;//, row0;
    //Array1DAssign(row0, x, Q);
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQColumns());
    Array2DInsExtRow(this->y, N, row);
}
void Matrix_VL::InsColumn(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    std::vector<double> row, row0;
    Array1DAssign(row0, x, Q);
    row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DInsIneRow(this->y, N, row);
}
void Matrix_VL::InsColumn(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
    std::vector<double> row;
    row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQLines());
    Array2DInsIneRow(this->y, N, row);
}
void Matrix_VL::DelLine(int N){
   Array2DDelExtRow(this->y, N);
}
void Matrix_VL::DelColumn(int N){
    Array2DDelIneRow(this->y, N);
}





//
//
void Matrix_VL::Transpose(){
   Array2DTranspose(this->y);
}
Matrix_VL Matrix_VL::TransposeTo(){
    Matrix_VL M=*this;
    M.Transpose();
    return M;
}
//
void Matrix_VL::SetX(double val){
    if(this->GetQLines()>=1){
        this->SetComponent(val, 1, 1);
    }
}

void Matrix_VL::SetY(double val){
    if(this->GetQLines()>=2){
        this->SetComponent(val, 2, 1);
    }
}
void Matrix_VL::SetZ(double val){
    if(this->GetQLines()>=3){
        this->SetComponent(val, 3, 1);
    }
}
double Matrix_VL::GetX(){
    return this->y[1-1][1-1];
}

double Matrix_VL::GetY(){
   double y;
   if(this->GetQLines()>=2){
       y=this->y[2-1][1-1];
   }
   return y;
}

double Matrix_VL::GetZ(){
    double y;
    if(this->GetQLines()>=3){
        y=this->y[3-1][1-1];
    }
    return y;
 }
//


Matrix_VL Matrix_VL::SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N){
    Matrix_VL M;
    int QLins=this->GetQLines(), QCols=this->GetQColumns(), QLinsNew=0, QColsNew=0, LineN, ColN;
    double val;
    if(Line1N>=1 && Line1N<=QLins && Line2N>=1 && Line2N<=QLins && Col1N>=1 && Col1N<=QCols && Col2N>=1 && Col2N<=QCols){
        if(Line1N<=Line2N  && Col1N<=Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            //for(int i=Line1N; i<=Line2N; i++){
            for(int i=1; i<=QLinsNew; i++){
                //LineN=i-Line1N+1;
                LineN=i+Line1N-1;
                for(int j=Col1N; j<=Col2N; j++){
                    ColN=Col1N+j-1;
                    //ColN=j-Col1N+1;
                    val=this->GetComponent(LineN, ColN);
                    //val=this->GetElement(i, j);
                    M.SetComponent(val, i, j);
                    //M.SetElement(val, LineN, ColN);
                }
            }
        }else if(Line1N<=Line2N  && Col1N>Col2N){
            QLinsNew=Line2N-Line1N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=i+Line1N-1;
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else if(Line1N>=Line2N  && Col1N<=Col2N){
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col2N-Col1N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col1N+j-1;
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }else{//both 1 > 2
            QLinsNew=Line1N-Line2N+1;
            QColsNew=Col1N-Col2N+1;
            M.SetSize(QLinsNew, QColsNew);
            for(int i=1; i<=QLinsNew; i++){
                LineN=Line2N+i-1;//(changes to Line1N)
                for(int j=1; j>=QColsNew; j++){
                    ColN=Col2N+j-1;//(changes to Col1N)
                    val=this->GetComponent(LineN, ColN);
                    M.SetComponent(val, i, j);
                }
            }
        }
    }
    return M;
}


Matrix_VL Matrix_VL::MinorTo(int LineN, int ColN) const
       {
           Matrix_VL M;
           M=*this;
           // M = this.DelLineTo(LineN);
           // M = M.DelColTo(ColN);
           M.DelLine(LineN);
           M.DelColumn(ColN);
           return M;
       }

       void Matrix_VL::Minor(int LineN, int ColumnN)
       {
           this->DelColumn(ColumnN);
           this->DelLine(LineN);
       }
       double Matrix_VL::AlgSuppl(int LineN, int ColumnN) const
       {
           double d, r;
           int QLines=this->GetQLines(), QColumns=this->GetQColumns();
           Matrix_VL M;// in |C# wa M = new Matrix_VB();
           if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
           {
               r = 666;
           }
           else
           {
               M = *this;
               M = MinorTo(LineN, ColumnN);
               d = M.Determinant();
               r = d;
               if ((LineN + ColumnN)%2 != 0)
               {
                   r *= (-1);
               }
           }
           return r;
       }
        double Matrix_VL::Determinant() const
       {
           double r, d, AlgSpl;
           int RowN;
           int QColumns=this->GetQColumns(), QLines=this->GetQLines();
           if (QColumns != QLines) return 666;
           else
           {
               if (QLines == 1)
               {
                   r = this->y[1 - 1][1 - 1];
               }
               else if (QLines == 2)
               {
                   r = this->y[1 - 1][1 - 1] * this->y[2-1][2-1] - this->y[1 - 1][2 - 1] * this->y[2 - 1][1 - 1];
               }
               else if (QLines == 3)
               {
                   r = this->y[1-1][1-1] * this->y[2-1][2-1] * this->y[3-1][3-1] + this->y[1-1][3-1] * this->y[2-1][1-1] * this->y[3-1][2-1] + this->y[3-1][1-1] * this->y[1-1][2-1] * this->y[2-1][3-1] -
                       this->y[1-1][3-1] * this->y[2-1][2-1] * this->y[3-1][1-1] - this->y[1-1][1-1] * this->y[2-1][3-1] * this->y[3-1][2-1] - this->y[3-1][3-1] * this->y[1-1][2-1] * this->y[2-1][1-1];
               }
               else
               {
                   RowN = 1;
                   r = 0;
                   for (int j = 1; j <= QColumns; j++)
                   {
                       //r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                       r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                   }
               }
           }
           return r;
       }

       Matrix_VL Matrix_VL::UnionMatrix() const
       {
           int QLines = this->GetQLines(), QColumns = this->GetQColumns();
           int TQLines = QColumns, TQColumns = QLines;
           //Matrix_VB MT = new Matrix_VB();
           //MT = this.TransposeTo();
           Matrix_VL MUR;//in C# = new Matrix_VB();
           //double[][] c;
           double CurAlgSuppl;//, det = this.Determinant();
          // c = new double[TQLines][];
           //for (int i = 1; i <= TQLines; i++)
           //{
           //    c[i - 1] = new double[TQColumns];
           //}
           MUR.SetSize(TQLines, TQColumns);
           //
           for (int i = 1; i <= QLines; i++)
           {
               for (int j = 1; j <= QColumns; j++)
               {
                   CurAlgSuppl = this->AlgSuppl(i, j);
                   //c[j - 1][i - 1] = CurAlgSuppl;
                   MUR.SetComponent(CurAlgSuppl, j, i);
               }
           }
           //
           //MUR = new Matrix_VB(c, TQLines, TQColumns);
           return MUR;
       }
       Matrix_VL Matrix_VL::InverseMatrix() const
       {
           Matrix_VL MIR;
           double det = this->Determinant();
           MIR = this->UnionMatrix();
           if (det != 0) MIR = MIR * (1 / det);
           return MIR;
       }



/*QString Matrix_VL::ToString(){
    QString str="", cur;
    str="[[";
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    for(int i=1; i<=QLins-1; i++){
        str+="[";
        for(int j=1; j<=QCols-1; j++){
            cur.setNum(this->y[i-1][j-1]);
            str+=cur;
            str+=", ";
            cur="";
        }
        cur.setNum(this->y[i-1][QCols-1]);
        str+=cur;
        str+="];";
    }
    str+="[";
    //LastLine
    for(int j=1; j<=QCols-1; j++){
        cur.setNum(this->y[QLins-1][j-1]);
        str+=cur;
        str+=", ";
        cur="";
    }
    //LastElt
    cur.setNum(this->y[QLins-1-1][QCols-1]);
    str+=cur;
    str+="]]";
    return str;
}
std::string Matrix_VL::ToStdString(){
    std::string ss;
    QString qs;
    qs=this->ToString();
    ss=qs.toStdString();
    return ss;
}
*/
//Matrix_VB GivensRotationTransformMatrix(int N1, int N2, Matrix_VB*M=NULL, TValsShowHide*vsh=NULL);
Matrix_VL Matrix_VL::GivensRotationTransformMatrix(int N1, int N2, Matrix_VL*M, TValsShowHide*vsh){
    int QL;
    Matrix_VL T(QL,QL);
    if(M==NULL)M=this;
    QL=M->GetQLines();
    double a11=M->GetComponent(N1, N1), a21=M->GetComponent(N2, N1), c12, s12, denom;
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QL; j++){
            T.SetComponent(0, i, j);
        }
    }
    for(int i=1; i<=QL; i++){
        T.SetComponent(1, i, i);
    }
    if(a21==0){
        c12=1;
        s12=0;
    }else{
        denom=sqrt(a11*a11+a21*a21);
        c12=a11/denom;
        s12=a21/denom;
    }
    writeln(vsh, " T=" +M->ToString());
    writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" + FloatToStr(c12) + " s12=" + FloatToStr(s12));
    T.SetComponent(c12, N1, N1);
    T.SetComponent(c12, N2, N2);
    T.SetComponent(s12, N1, N2);
    T.SetComponent(-s12, N2, N1);
    return T;
}
//void QRDecomposition(Matrix_VB&Q, Matrix_VB&R,  Matrix_VB*M=NULL, TValsShowHide* vsh = NULL);
void Matrix_VL::QRDecomposition(Matrix_VL&Q, Matrix_VL&R,  Matrix_VL*M, TValsShowHide* vsh)
{
    writeln(vsh, "QRDecomposition starts working");
    if (M == NULL) M = this;
    int QL = M->GetQLines();
    std::vector<int>ns;// = new int[QL-1];
    //int countTsInLine;
    int jn, ii, jj;
    Q.SetSize(QL, QL);
    for (int i = 1; i <= QL; i++)
    {
        Q.SetComponent(1, i, i);
    }
    std::vector<std::vector<Matrix_VL>>Ts;
    std::vector<Matrix_VL>T1;
    Matrix_VL M1;
    for (int i = 1; i <= QL - 1; i++)
    {
        ns.push_back(QL - 1 - i + 1);
        T1.clear();
        for(int j=1; j<=ns[i - 1]; j++){
            T1.push_back(M1);
        }
        Ts.push_back(T1);
    }
    std::vector<Matrix_VL>TL;
    Matrix_VL T;//, R=new Matrix(QL, QL);
    R.Assign(*M);
    writeln(vsh, "M="+M->ToString());
    writeln(vsh, "ini Q=" + Q.ToString());
    writeln(vsh, "ini R=" + R.ToString());
    for (int i = 1; i <= QL - 1; i++)
    {
        //countTsInLine = 0;
        for (int j = i + 1; j <= QL; j++)
        {
            //countTsInLine++; //in AddToVector
            writeln(vsh, "i=" + IntToStr(i)+" j="+IntToStr(j));
            T = R.GivensRotationTransformMatrix(i, j, NULL, vsh);
            writeln(vsh, "T=" + T.ToString());
            R = T * R;
            writeln(vsh, "cur R=" + R.ToString());
            jn = j - i;
            Ts[i - 1][jn - 1] = T;
        }
    }
    //R is completed, beginning wit Q
    for(int i=1; i<=QL-1; i++){
        ii = QL - 1 - i + 1;
        for (int j = 1; j <= ns[ii - 1]; j++)
        {
            jj = ns[ii - 1] - j + 1;
            T = Ts[ii - 1][jj - 1];
            Q = Q * T;
        }
    }
    Q.Transpose();
    //
    writeln(vsh, "Answer:");
    writeln(vsh,"Q="+Q.ToString()+" R="+R.ToString());
    writeln(vsh, "QRDecomposition finishes working");

}//fn QR decomp

Matrix_VL Matrix_VL::CalcMatrixOfDirCossByEulersAngles (Matrix_VL MEulerAngles){
    Matrix_VL MR(3, 3);
    double gamma = MEulerAngles.GetX() * M_PI / 180,
                       psi = MEulerAngles.GetY() * M_PI / 180,
                       theta = MEulerAngles.GetZ() * M_PI / 180;
                MR.SetComponent(cos(psi) * cos(theta), 1, 1);
                MR.SetComponent(sin(psi) * sin(gamma) - cos(psi) * sin(theta) * cos(gamma), 1, 2);
                MR.SetComponent(sin(psi) * cos(gamma) + cos(psi) * sin(theta) * sin(gamma), 1, 3);
                MR.SetComponent(sin(theta), 2, 1);
                MR.SetComponent(cos(theta) * cos(gamma), 2, 2);
                MR.SetComponent(-cos(theta) * sin(gamma), 2, 3);
                MR.SetComponent(-sin(psi) * cos(theta), 3, 1);
                MR.SetComponent(cos(psi) * sin(gamma) + sin(psi) * sin(theta) * cos(gamma), 3, 2);
                MR.SetComponent(cos(psi) * cos(gamma) - sin(psi) * sin(theta) * sin(gamma), 3, 3);
                return MR;
}

Matrix_VL Matrix_VL::CalcCoordsTransformFromOldCSToNew(Matrix_VL*CoordsInOldCSParam, Matrix_VL*EulerAnglesParam, Matrix_VL*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_VL MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix_VL MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew starts working");
    if(CoordsInOldCSParam!=NULL){
        MCoordsInOldCS=(*(CoordsInOldCSParam));
    }
    writeln(vsh, "MCoordsInOldCS");
    MCoordsInOldCS.StdCOut2D();
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    writeln(vsh, "MEulerAngles");
    MCoordsInOldCS.StdCOut2D();
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    writeln(vsh, "MCSOriginOfNewCSInOld");
    MCSOriginOfNewCSInOld.StdCOut2D();
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.InverseMatrix();
    writeln(vsh, "MDirCoss Inverted");
    M1.StdCOut2D();
    M2=MCoordsInOldCS-MCSOriginOfNewCSInOld;
    writeln(vsh, "M2=MCoordsInOldCS-MCSOriginOfNewCSInOld");
    M2.StdCOut2D();
    writeln(vsh, "M3=M1*M2");
    M3=M1*M2;
    M3.StdCOut2D();
    MCoordsInNewCS=M3;
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew finishes working");
    return MCoordsInNewCS;
    /*
        Matrix M6, M7 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        //M7 = M2.TransposeTo();
        M7 = M2.InverseMatrix();
        M6 = M1 - M3;
        M4 = M7 * M6;
    */
}

Matrix_VL Matrix_VL::CalcCoordsTransformFromNewCSToOld(Matrix_VL*CoordsInNewCSParam, Matrix_VL*EulerAnglesParam, Matrix_VL*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_VL MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix_VL MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    if(CoordsInNewCSParam!=NULL){
        MCoordsInNewCS=(*(CoordsInNewCSParam));
    }
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    // Matrix      CalcMatrixOfDirCossByEulersAngles(Matrix MEulerAngles);
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    /*
        Matrix M6 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        M6 = M2 * M1;
        M4 = M6 + M3;
    */
}

QString Matrix_VL::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_VL::ColumnToString(int ColN, QString delim, bool useBrackets){
    int QL=this->GetQLines();
    QString s="", sn;
    if(ColN>=1 && ColN<=this->GetQColumns()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QL-1; i++){
            sn.setNum(this->GetComponent(i, ColN));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(QL, ColN));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_VL::ToString(QString delimElem, QString delimRow, bool useBrackets){
    QString line, s="";
    int QL=this->GetQLines();
    if(useBrackets){
        s=s+"[";
    }
    for(int i=1; i<=QL-1; i++){
        line=LineToString(i, delimElem, useBrackets);
        s=s+line;
        s=s+delimRow;
    }
    line=this->LineToString(QL, delimElem, useBrackets);
    s=s+line;
    if(useBrackets){
        s=s+"]";
    }
}
void Matrix_VL::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn
void Matrix_VL::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    QString QS=this->ToString( delimElem, delimRow, useBrackets);
    std::string ss=QS.toStdString();
    std::cout<<ss<<std::endl;
}

   // };
    //};
//};

// class Matrix_A2P{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_A2P::Matrix_A2P(int QLins, int QCols){
 this->Construct();
 this->SetSize(QLins, QCols);
}
Matrix_A2P::Matrix_A2P(double**y, int QLins, int QCols){
 this->Construct();
 this->Set(y, QLins, QCols);
}
Matrix_A2P::Matrix_A2P(std::vector<std::vector<double>>y){
 this->Construct();
 this->Set(y);
}

Matrix_A2P::Matrix_A2P(double*y, int Q, bool ColOfVectorNotHorLine){
 this->Construct();
 this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_A2P::Matrix_A2P(std::vector<double>y, bool ColOfVectorNotHorLine){
 this->Construct();
 this->Set(y, ColOfVectorNotHorLine);
}
Matrix_A2P::Matrix_A2P(double x, double y, double z){
 this->Construct();
 this->Set(x, y, z);
}
Matrix_A2P::Matrix_A2P(const Matrix_A2P&obj){
 this->Construct();
 this->Assign(obj);
}
void Matrix_A2P::Construct(){ this->SetNullIni(); }
void Matrix_A2P::SetNull(){
    this->data.SetNull();
}
void Matrix_A2P::SetNullIni(){
    this->data.SetNull();
}
Matrix_A2P::~Matrix_A2P(){
    this->SetNull();
}
void Matrix_A2P::Assign(const Matrix_A2P&obj){
    this->data=obj.data;
}
Matrix_A2P& Matrix_A2P::operator = (const Matrix_A2P&obj){
    this->Assign(obj);
    return*this;
}
void Matrix_A2P::SetSize(int QLins, int QCols){
    double*dflt=new double;
    (*(dflt))=0;
    this->data.SetSize(QLins, QCols, true, dflt);
    delete dflt;
}
void Matrix_A2P::Set(double**y, int QLins, int QCols){
    this->SetSize(QLins, QCols);
    this->data.Set(QLins, QCols, true, y);
}
void Matrix_A2P::Set(std::vector<std::vector<double>>y){
    Array2DSize size=GetSizeOf2DVector(y);
    int minL=size.GetMinLength(), maxL=size.GetMaxLength(), Q=size.GetQExtRows(), L;
    std::vector<double>row;
    this->data.Set(y, true);
    double*dflt=NULL;
    if(minL!=maxL){
       for(int i=1; i<=Q; i++){
           L=size.GetLength(i);
           if(L<=maxL){
               for(int i=L+1; i<=maxL; i++){
                   this->data.AddToExtRow(0, i);
               }
           }
       }
   }else{
       dflt =new double;

       delete dflt;
    }

    (*(dflt))=0;
    this->data.Set(y, true);

}
void Matrix_A2P::Set(double*y, int Q, bool ColOfVectorNotHorLine){
   std::vector<double>row;
   Array1DAssign(row, y, Q);
   this->data.Set(row, ColOfVectorNotHorLine, true);
}
void  Matrix_A2P::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->data.Set(y, ColOfVectorNotHorLine, true);
}
void Matrix_A2P::Set(double x, double y, double z){
  this->SetNull();
  this->SetSize(3, 1);
   this->data.SetElement(x, 1, 1);
   this->data.SetElement(y, 2, 1);
   this->data.SetElement(z, 3, 1);
}
int Matrix_A2P::GetQLines() const { return this->data.GetQExtRows(); }
int Matrix_A2P::GetQColumns() const { return this->data.GetMaxLength(); }
double Matrix_A2P::GetComponent(int LineN, int ColN) const{
    double y=0;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        y=this->data.GetElement_AsVal(LineN, ColN);
    }
    return y;
}
void Matrix_A2P::SetComponent(double val, int LineN, int ColN){
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        this->data.SetElement(val, LineN, ColN);
    }
}
Matrix_A2P Matrix_A2P::VectorOfLineN(int LineN){
 Matrix_A2P M;
 bool ColOfVectorNotHorLine=true;
 std::vector<double>row;
 int QLins=this->GetQLines(), QCols=this->GetQColumns();
 if(LineN>=1 && LineN<=QLins){
     for(int i=1; i<=QCols; i++){
         row.push_back(this->GetComponent(LineN, i));
     }
 }
 M.Set(row, ColOfVectorNotHorLine);
 return M;
}
Matrix_A2P Matrix_A2P::MatrixLineN(int LineN){
 Matrix_A2P M;
 bool ColOfVectorNotHorLine=false;
 std::vector<double>row;
 int QLins=GetQLines(), QCols=GetQColumns();
 if(LineN>=1 && LineN<=QLins){
     for(int i=1; i<=QCols; i++){
         row.push_back(this->GetComponent(LineN, i));
     }
 }
 M.Set(row, ColOfVectorNotHorLine);
 return M;
}
Matrix_A2P Matrix_A2P::VectorOfColN(int ColN){
 Matrix_A2P M;
 bool ColOfVectorNotHorLine=true;
 std::vector<double>row;
 int QLins=GetQLines(), QCols=GetQColumns();
 if(ColN>=1 && ColN<=QCols){
     for(int i=1; i<=QLins; i++){
         row.push_back(this->GetComponent(i, ColN));
     }
 }
 M.Set(row, ColOfVectorNotHorLine);
 return M;
}
std::vector<double> Matrix_A2P::GetLineN(int LineN){
 std::vector<double>R;
 int QLins=GetQLines(), QCols=GetQColumns();
 if(LineN>=1 && LineN<=QLins){
     for(int i=1; i<=QCols; i++){
         R.push_back(this->GetComponent(LineN, i));
     }
 }
 return R;
}
std::vector<double>Matrix_A2P::GetColN(int ColN){
    std::vector<double>R;
    int QLins=GetQLines(), QCols=GetQColumns();
    if(ColN>=1 && ColN<=QCols){
    for(int i=1; i<=QLins; i++){
        R.push_back(this->GetComponent(i, ColN));
    }
 }
 return R;
}
Matrix_A2P Matrix_A2P::operator +(const Matrix_A2P&obj){
    double x;
    int QLins=GetQLines(), QCols=GetQColumns();
    if(this->GetQLines()==obj.GetQLines() && this->GetQColumns()==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->GetComponent(i, j)+obj.GetComponent(i, j);
                 this->SetComponent(x, i, j);
            }
        }
    }
    return *this;
}
Matrix_A2P Matrix_A2P::operator -(const Matrix_A2P&obj){
    double x;
    int QLins=GetQLines(), QCols=GetQColumns();
    if(this->GetQLines()==obj.GetQLines() && this->GetQColumns()==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->GetComponent(i, j)-obj.GetComponent(i, j);
                this->SetComponent(x, i, j);
            }
        }
    }
    return *this;
}
Matrix_A2P Matrix_A2P::operator *(const Matrix_A2P&obj){
    /*double x;
    int QM, QLins=GetQLines(), QCols=GetQColumns();
    if(this->GetQColumns()==obj.GetQLines()){
        QM=this->GetQColumns();
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                for(int k=1; k<=QM; k++){
                    x=this->GetComponent(i, k)-obj.GetComponent(k, j);
                    this->SetComponent(x, i, j);
                }
            }
        }
    }
    return *this;*/
    double x;
    Matrix_A2P MT=obj;
    Matrix_A2P M1=(*(this));
    //Matrix *M2=&obj;//invalid conversion from const Matrix_PS* to Matrix_PS* [-fpermissive]
    //Matrix *M2=obj;//cannot convert const Matrix_PS to Matrix_PS* in initialization
    Matrix_A2P *M2;
    //M2=&obj;
    //M2=obj;//cannot convert const Matrix to Matrix* in assignment
    //M2=MT;//cannot convert const Matrix to Matrix* in assignment
    M2=&MT;
    //Matrix M3;
    int QL1, QL2, QL3, QC1, QC2, QC3, QM;
    QL1=this->GetQLines(), QL2=obj.GetQLines(), QC1=this->GetQColumns(), QC2=obj.GetQColumns();
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        this->SetSize(QL3, QC3);
        //M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2->GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                //M3.SetComponent(x3, i, j);
                this->SetComponent(x3, i, j);
            }
        }
    }
    //(*(this))=M3;
    return *this;
}
Matrix_A2P Matrix_A2P::operator /(const Matrix_A2P&obj){
    Matrix_A2P MR, MI;
    MI = obj.InverseMatrix();
    MR = MI * (*(this));
    return MR;
}

Matrix_A2P Matrix_A2P::operator *(double x){
    double cur;
    int QLins=GetQLines(), QCols=GetQColumns();
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            cur=this->GetComponent(i, j)*x;
            this->SetComponent(cur, i, j);
        }
    }
    return *this;
}


void Matrix_A2P::Transpose(){
    this->data.Transpose();
}
Matrix_A2P Matrix_A2P::TransposeTo(){
    Matrix_A2P M=*this;
    M.Transpose();
    return M;
}

void Matrix_A2P::SetX(double val){
    if(this->GetQLines()>=1){
        this->SetComponent(val, 1, 1);
    }
}

void Matrix_A2P::SetY(double val){
    if(this->GetQLines()>=2){
        this->SetComponent(val, 2, 1);
    }
}
void Matrix_A2P::SetZ(double val){
    if(this->GetQLines()>=3){
        this->SetComponent(val, 3, 1);
    }
}
double Matrix_A2P::GetX(){
    return this->GetComponent(1, 1);
}

double Matrix_A2P::GetY(){
   double y;
   if(this->GetQLines()>=2){
       y=this->GetComponent(2, 1);
   }
   return y;
}

double Matrix_A2P::GetZ(){
    double y;
    if(this->GetQLines()>=3){
        y=this->GetComponent(3, 1);
    }
    return y;
}


/*void Matrix::AddLine(std::vector<double>x, int N1){
 int L, Lmin, whereN, whatN;
 this->SetSize(this->QLins+1, this->QCols);
 L=x.size();
 //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
 Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
 for(int i=1; i<=N1-1; i++){
     this->y[this->QLins-1][i-1]=0;
 }
 for(int i=1; i<=Lmin; i++){
     this->y[this->QLins-1][N1-1+i-1]=x[i-1];
 }
 for(int i=Lmin+1; i<=this->QCols; i++){
     this->y[this->QLins-1][i-1]=0;
 }
 //return *this;
}
void Matrix::AddColumn(std::vector<double>x, int N1){
 int L, Lmin, whereN, whatN;
 this->SetSize(this->QLins, this->QCols+1);
 L=x.size();
 //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
 Lmin = L <= this->QLins-N1+1 ? L : this->QLins-N1+1;
 for(int i=1; i<=N1-1; i++){
     this->y[i-1][this->QCols-1]=0;
 }
 for(int i=1; i<=Lmin; i++){
     this->y[N1-1+i-1][this->QCols-1]=x[i-1];
 }
 for(int i=Lmin+1; i<=this->QLins; i++){
     this->y[i-1][this->QCols-1]=0;
 }
 //return *this;
}
void Matrix::InsLine(int N, std::vector<double>x, int N1){
 int L, Lmin;//, whereN, whatN;
 if(N>=1 && N<=this->QLins){
     this->SetSize(this->QLins+1, this->QCols);
     for(int i=QLins-1; i>=N; i--){
         for(int j=1; j<=this->QCols; j++){
             y[i+1-1][j-1]= y[i-1][j-1];
         }
     }
     L=x.size();
     //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
     Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
     for(int i=1; i<=N1-1; i++){
         this->y[N-1][i-1]=0;
     }
     for(int i=1; i<=Lmin; i++){
         this->y[N-1][N1-1+i-1]=x[i-1];
     }
     for(int i=Lmin+1; i<=this->QCols; i++){
         this->y[N-1][i-1]=0;
     }
 }
 //return *this;
}
void Matrix::InsColumn(int N, std::vector<double>x, int N1){
 int L, Lmin;//, whereN, whatN;
 if(N>=1 && N<=this->QCols){
     this->SetSize(this->QLins, this->QCols+1);
     for(int i=QCols-1; i>=N; i--){
         for(int j=1; j<=this->QLins; j++){
             y[j-1][i+1-1]= y[j-1][i-1];
         }
     }
     L=x.size();
     //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
     Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
     for(int i=1; i<=N1-1; i++){
         this->y[N-1][i-1]=0;
     }
     for(int i=1; i<=Lmin; i++){
         this->y[N-1][N1-1+i-1]=x[i-1];
     }
     for(int i=Lmin+1; i<=this->QCols; i++){
         this->y[N-1][i-1]=0;
     }
 }
 //return *this;
}*/
//
void Matrix_A2P::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
 //std::vector<double>row;
 int QL=this->GetQLines(), QC=this->GetQColumns();
 Array2DSize size(QL, QC);
 //int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_;
 //int LreqCalcd;
 //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
 //Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, QC, 0, whatFromN, QDefaultValuesBefore);
 double *dflt=new double;
 (*(dflt))=0;
 //template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
 this->data.SetExtRow(                          N,               L,               x,           FromN,             QDefaultBefore,                false,                   dflt,       DefaultValsAreZerosNotOwn);
 delete dflt;
}
void  Matrix_A2P::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
 //template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //Array2DSetExtRowN(T**&X,  const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 this->data.SetExtRow(N,                      x,             defaultVal,      FromN,           QDfltValsBefore, true);
 delete defaultVal;
}
void  Matrix_A2P::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
 int QL=this->GetQLines(), QC=this->GetQColumns();
 Array2DSize size(QL,  QC);
 double*dflt=new double;
 (*(dflt))=0;
 //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
 this->data.SetIneRow(           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
 delete dflt;
}
void  Matrix_A2P::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
 //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
 //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, std::vector<T>rowParam, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
 //template<typename T> void Array2DSetIneRowN(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IneRowN, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
 this->data.SetIneRow(           N,                      x, whatN1,                   QDfltValsBefore, defaultVal);
 delete defaultVal;
}
//
void Matrix_A2P::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
 //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL)
 int QLines=this->GetQLines(), QColumns=this->GetQColumns();
 Array2DSize size(QLines, QColumns);
 double*defaultVal=new double;
 *defaultVal=0;
 if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
     this->SetNull();
 }
 this->data.AddExtRow(x, L, 1, whatN1, true, defaultVal);
 delete defaultVal;
}
void Matrix_A2P::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
 Array2DSize size(QLines, QColumns);
 //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){//44 //better but not checked
 double*defaultVal=new double;
 *defaultVal=0;
 if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
     this->SetNull();
 }
 this->data.AddExtRow(x.data(), x.size(), 1, whatN1, true, defaultVal);
 delete defaultVal;
}
void Matrix_A2P::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
 //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1
 int QLines=this->GetQLines(), QColumns=this->GetQColumns();
 Array2DSize size(QLines, QColumns);
 double*defaultVal=new double;
 *defaultVal=0;
 if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
     this->SetNull();
 }
 this->data.AddIneRow(x, L, 1, whatN1, true, defaultVal);
 delete defaultVal;
}
void Matrix_A2P::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
 //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1){
 int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
 Array2DSize size(QLines, QColumns);
 double*defaultVal=new double;
 *defaultVal=0;
 if( (QLines==1 && QColumns==1 && L>1) || ((QLines==0||QColumns==0)&&L>0) ){
     this->SetNull();
 }
 //template<typename T>Array2DAddIneRow(T**&X, Array2DSize& size, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
 this->data.AddIneRow(      x,                                  0,           FromN,                        0,  defaultVal);
 delete defaultVal;
}

void Matrix_A2P::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
 this->data.InsExtRow(         N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
 delete defaultVal;
}
void Matrix_A2P::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
  Array2DSize size(this->GetQLines(), this->GetQColumns());
  double*defaultVal=new double;
  *defaultVal=0;
  //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
  this->data.InsExtRow(      N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
  delete defaultVal;
}
void Matrix_A2P::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
 this->data.InsIneRow(       N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
 delete defaultVal;
}
void Matrix_A2P::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
    Array2DSize size(this->GetQLines(), this->GetQColumns());
    double*defaultVal=new double;
    *defaultVal=0;
    //void InsIneRow(int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL);
    this->data.InsIneRow(         N,                       x,                                0,      whatFromN,        QDefaultValsBefore,   defaultVal);
    delete defaultVal;

}

void  Matrix_A2P::DelLine(int N){
    this->data.DelExtRowN(N);
}
void Matrix_A2P::DelColumn(int N){
    this->data.DelIneRowN(N);
}

//
Matrix_A2P Matrix_A2P::SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N){
    Matrix_A2P M;*this;
    return M;
}


Matrix_A2P Matrix_A2P::MinorTo(int LineN, int ColN) const
    {
        Matrix_A2P M;
        M=*this;
        // M = this.DelLineTo(LineN);
        // M = M.DelColTo(ColN);
        M.DelLine(LineN);
        M.DelColumn(ColN);
        return M;
    }

    void Matrix_A2P::Minor(int LineN, int ColumnN)
    {
        this->DelColumn(ColumnN);
        this->DelLine(LineN);
    }
    double Matrix_A2P::AlgSuppl(int LineN, int ColumnN)  const
    {
        double d, r;
        int QLines=this->GetQLines(), QColumns=this->GetQColumns();
        Matrix_A2P M;// in |C# wa M = new Matrix();
        if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
        {
            r = 666;
        }
        else
        {
            M = *this;
            M = MinorTo(LineN, ColumnN);
            d = M.Determinant();
            r = d;
            if ((LineN + ColumnN)%2 != 0)
            {
                r *= (-1);
            }
        }
        return r;
    }
     double Matrix_A2P::Determinant() const
    {
        double r, d, AlgSpl;
        int RowN;
        int QColumns=this->GetQColumns(), QLines=this->GetQLines();
        if (QColumns != QLines) return 666;
        else
        {
            if (QLines == 1)
            {
                r = this->GetComponent(1, 1);
            }
            else if (QLines == 2)
            {
                r = this->GetComponent(1, 1) * this->GetComponent(2, 2) - this->GetComponent(1, 2) * this->GetComponent(2, 1);
            }
            else if (QLines == 3)
            {
                //r = this->y[1-1][1-1]       *      this->y[2-1][2-1]  *       this->y[3-1][3-1]   +   this->y[1-1][3-1]     *      this->y[2-1][1-1]   *        this->y[3-1][2-1] +  this->y[3-1][1-1]       *  this->y[1-1][2-1]       *  this->y[2-1][3-1] -
                //    this->y[1-1][3-1]       *      this->y[2-1][2-1]  *       this->y[3-1][1-1]   -   this->y[1-1][1-1]     *        this->y[2-1][3-1] *        this->y[3-1][2-1] - this->y[3-1][3-1]        * this->y[1-1][2-1]        * this->y[2-1][1-1];
                r = this->GetComponent(1, 1) * this->GetComponent(2, 2) * this->GetComponent(3, 3) + this->GetComponent(1, 3) * this->GetComponent(2, 1) * this->GetComponent(3, 2) + this->GetComponent(3, 1) * this->GetComponent(1, 2) * this->GetComponent(2, 3) -
                    this->GetComponent(1, 3) * this->GetComponent(2, 2) * this->GetComponent(3, 1) - this->GetComponent(1, 1) * this->GetComponent(2, 3) * this->GetComponent(3, 2) - this->GetComponent(3, 3) * this->GetComponent(1, 2) * this->GetComponent(2, 1);
            }
            else
            {
                RowN = 1;
                r = 0;
                for (int j = 1; j <= QColumns; j++)
                {
                    //r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                    r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                }
            }
        }
        return r;
    }

    Matrix_A2P Matrix_A2P::UnionMatrix() const
    {
        int QLines = this->GetQLines(), QColumns = this->GetQColumns();
        int TQLines = QColumns, TQColumns = QLines;
        //Matrix MT = new Matrix();
        //MT = this.TransposeTo();
        Matrix_A2P MUR;//in C# = new Matrix();
        //double[][] c;
        double CurAlgSuppl;//, det = this.Determinant();
       // c = new double[TQLines][];
        //for (int i = 1; i <= TQLines; i++)
        //{
        //    c[i - 1] = new double[TQColumns];
        //}
        MUR.SetSize(TQLines, TQColumns);
        //
        for (int i = 1; i <= QLines; i++)
        {
            for (int j = 1; j <= QColumns; j++)
            {
                CurAlgSuppl = this->AlgSuppl(i, j);
                //c[j - 1][i - 1] = CurAlgSuppl;
                MUR.SetComponent(CurAlgSuppl, j, i);
            }
        }
        //
        //MUR = new Matrix(c, TQLines, TQColumns);
        return MUR;
    }
    Matrix_A2P Matrix_A2P::InverseMatrix() const
    {
        Matrix_A2P MIR;
        double det = this->Determinant();
        MIR = this->UnionMatrix();
        if (det != 0) MIR = MIR * (1 / det);
        return MIR;
    }


/*QString Matrix_A2P::ToString(){
 QString str="", cur;
 str="[[";
 int QLins=this->GetQLines(), QCols=this->GetQColumns();
 for(int i=1; i<=QLins-1; i++){
     str+="[";
     for(int j=1; j<=QCols-1; j++){
         cur.setNum(this->GetComponent(i, j));
         str+=cur;
         str+=", ";
         cur="";
     }
     cur.setNum(this->GetComponent(i, QCols));
     str+=cur;
     str+="];";
 }
 str+="[";
 //LastLine
 for(int j=1; j<=QCols-1; j++){
     cur.setNum(this->GetComponent(QLins, j));
     str+=cur;
     str+=", ";
     cur="";
 }
 //LastElt
 cur.setNum(this->GetComponent(QLins-1, QCols));
 str+=cur;
 str+="]]";
 return str;
}
std::string Matrix_A2P::ToStdString(){
 std::string ss;
 QString qs;
 qs=this->ToString();
 ss=qs.toStdString();
 return ss;
}*/

Matrix_A2P Matrix_A2P::GivensRotationTransformMatrix(int N1, int N2, Matrix_A2P*M, TValsShowHide*vsh){
 int QL;
 Matrix_A2P T(QL,QL);
 if(M==NULL)M=this;
 QL=M->GetQLines();
 double a11=M->GetComponent(N1, N1), a21=M->GetComponent(N2, N1), c12, s12, denom;
 for(int i=1; i<=QL; i++){
     for(int j=1; j<=QL; j++){
         T.SetComponent(0, i, j);
     }
 }
 for(int i=1; i<=QL; i++){
     T.SetComponent(1, i, i);
 }
 if(a21==0){
     c12=1;
     s12=0;
 }else{
     denom=sqrt(a11*a11+a21*a21);
     c12=a11/denom;
     s12=a21/denom;
 }
 writeln(vsh, " T=" +M->ToString());
 writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" +FloatToStr(c12) + " s12=" + FloatToStr(s12));
 T.SetComponent(c12, N1, N1);
 T.SetComponent(c12, N2, N2);
 T.SetComponent(s12, N1, N2);
 T.SetComponent(-s12, N2, N1);
 return T;
}
void Matrix_A2P::QRDecomposition(Matrix_A2P&Q, Matrix_A2P&R,  Matrix_A2P*M, TValsShowHide* vsh)
{
 writeln(vsh, "QRDecomposition starts working");
 if (M == NULL) M = this;
 int QL = M->GetQLines();
 int*ns=new int[QL-1];
 //int countTsInLine;
 int jn, ii, jj;
 Q.SetSize(QL, QL);
 for (int i = 1; i <= QL; i++){
     Q.SetComponent(1, i, i);
 }
 Matrix_A2P**Ts=new Matrix_A2P*[QL-1];
 for (int i = 1; i <= QL - 1; i++)
 {
     ns[i-1] = QL - 1 - i + 1;
     Ts[i - 1] = new Matrix_A2P[ns[i - 1]];
 }
 Matrix_A2P*TL=NULL;
 Matrix_A2P T;//, R=new Matrix(QL, QL);
 R.Assign(*M);
 writeln(vsh, "M="+M->ToString());
 writeln(vsh, "ini Q=" + Q.ToString());
 writeln(vsh, "ini R=" + R.ToString());
 for (int i = 1; i <= QL - 1; i++)
 {
     //countTsInLine = 0;
     for (int j = i + 1; j <= QL; j++)
     {
         //countTsInLine++; //in AddToVector
         writeln(vsh, "i=" + IntToStr(i)+" j="+IntToStr(j));
         //Matrix_VB GivensRotationTransformMatrix(int N1, int N2, Matrix_VB*M=NULL, TValsShowHide*vsh=NULL);
         T = R.GivensRotationTransformMatrix(i, j, NULL, vsh);
         writeln(vsh, "T=" + T.ToString());
         R = T * R;
         writeln(vsh, "cur R=" + R.ToString());
         jn = j - i;
         Ts[i - 1][jn - 1] = T;
     }
 }
 //R is completed, beginning wit Q
 for(int i=1; i<=QL-1; i++){
     ii = QL - 1 - i + 1;
     for (int j = 1; j <= ns[ii - 1]; j++){
         jj = ns[ii - 1] - j + 1;
         T = Ts[ii - 1][jj - 1];
         Q = Q * T;
     }
 }
 Q.Transpose();
 //
 delete[]ns;
 if(TL!=NULL)delete[]TL;
 for(int i=1; i<=QL-1; i++){
     delete[]Ts[i-1];
 }
 delete[]Ts;
 //
 writeln(vsh, "Answer:");
 writeln(vsh,"Q="+Q.ToString()+" R="+R.ToString());
 writeln(vsh, "QRDecomposition finishes working");
 //
}//fn QR decomp

Matrix_A2P Matrix_A2P::CalcMatrixOfDirCossByEulersAngles (Matrix_A2P MEulerAngles){
    Matrix_A2P MR(3, 3);
    double gamma = MEulerAngles.GetX(), //* _PI / 180,
                       psi = MEulerAngles.GetY(),// * _PI / 180,
                       theta = MEulerAngles.GetZ();// * _PI / 180;
                MR.SetComponent(cos(psi) * cos(theta), 1, 1);
                MR.SetComponent(sin(psi) * sin(gamma) - cos(psi) * sin(theta) * cos(gamma), 1, 2);
                MR.SetComponent(sin(psi) * cos(gamma) + cos(psi) * sin(theta) * sin(gamma), 1, 3);
                MR.SetComponent(sin(theta), 2, 1);
                MR.SetComponent(cos(theta) * cos(gamma), 2, 2);
                MR.SetComponent(-cos(theta) * sin(gamma), 2, 3);
                MR.SetComponent(-sin(psi) * cos(theta), 3, 1);
                MR.SetComponent(cos(psi) * sin(gamma) + sin(psi) * sin(theta) * cos(gamma), 3, 2);
                MR.SetComponent(cos(psi) * cos(gamma) - sin(psi) * sin(theta) * sin(gamma), 3, 3);
                return MR;
}

Matrix_A2P Matrix_A2P::CalcCoordsTransformFromOldCSToNew(Matrix_A2P*CoordsInOldCSParam, Matrix_A2P*EulerAnglesParam, Matrix_A2P*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_A2P MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix_A2P MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew starts working");
    if(CoordsInOldCSParam!=NULL){
        MCoordsInOldCS=(*(CoordsInOldCSParam));
    }
    writeln(vsh, "MCoordsInOldCS");
    MCoordsInOldCS.StdCOut2D();
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    writeln(vsh, "MEulerAngles");
    MCoordsInOldCS.StdCOut2D();
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    writeln(vsh, "MCSOriginOfNewCSInOld");
    MCSOriginOfNewCSInOld.StdCOut2D();
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.InverseMatrix();
    writeln(vsh, "MDirCoss Inverted");
    M1.StdCOut2D();
    M2=MCoordsInOldCS-MCSOriginOfNewCSInOld;
    writeln(vsh, "M2=MCoordsInOldCS-MCSOriginOfNewCSInOld");
    M2.StdCOut2D();
    writeln(vsh, "M3=M1*M2");
    M3=M1*M2;
    M3.StdCOut2D();
    MCoordsInNewCS=M3;
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew finishes working");
    return MCoordsInNewCS;
    /*
        Matrix M6, M7 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        //M7 = M2.TransposeTo();
        M7 = M2.InverseMatrix();
        M6 = M1 - M3;
        M4 = M7 * M6;
    */
}

Matrix_A2P Matrix_A2P::CalcCoordsTransformFromNewCSToOld(Matrix_A2P*CoordsInNewCSParam, Matrix_A2P*EulerAnglesParam, Matrix_A2P*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_A2P MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix_A2P MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    if(CoordsInNewCSParam!=NULL){
        MCoordsInNewCS=(*(CoordsInNewCSParam));
    }
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    // Matrix      CalcMatrixOfDirCossByEulersAngles(Matrix MEulerAngles);
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    /*
        Matrix M6 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        M6 = M2 * M1;
        M4 = M6 + M3;
    */
}


QString Matrix_A2P::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_A2P::ColumnToString(int ColN, QString delim, bool useBrackets){
    int QL=this->GetQLines();
    QString s="", sn;
    if(ColN>=1 && ColN<=this->GetQColumns()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QL-1; i++){
            sn.setNum(this->GetComponent(i, ColN));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(QL, ColN));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_A2P::ToString(QString delimElem, QString delimRow, bool useBrackets){
    QString line, s="";
    int QL=this->GetQLines();
    if(useBrackets){
        s=s+"[";
    }
    for(int i=1; i<=QL-1; i++){
        line=LineToString(i, delimElem, useBrackets);
        s=s+line;
        s=s+delimRow;
    }
    line=this->LineToString(QL, delimElem, useBrackets);
    s=s+line;
    if(useBrackets){
        s=s+"]";
    }
}
void Matrix_A2P::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn
void Matrix_A2P::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    QString QS=this->ToString( delimElem, delimRow, useBrackets);
    std::string ss=QS.toStdString();
    std::cout<<ss<<std::endl;
}


// }




// class Matrix_A2V{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_A2V::Matrix_A2V(int QLins, int QCols){
 //this->Construct();
 this->SetSize(QLins, QCols);
}
Matrix_A2V::Matrix_A2V(double**y, int QLins, int QCols){
 //this->Construct();
 this->Set(y, QLins, QCols);
}
Matrix_A2V::Matrix_A2V(std::vector<std::vector<double>>y){
 //this->Construct();
 this->Set(y);
}

Matrix_A2V::Matrix_A2V(double*y, int Q, bool ColOfVectorNotHorLine){
 //this->Construct();
 this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_A2V::Matrix_A2V(std::vector<double>y, bool ColOfVectorNotHorLine){
 //this->Construct();
 this->Set(y, ColOfVectorNotHorLine);
}
Matrix_A2V::Matrix_A2V(double x, double y, double z){
 //this->Construct();
 this->Set(x, y, z);
}
Matrix_A2V::Matrix_A2V(const Matrix_A2V&obj){
 //this->Construct();
 this->Assign(obj);
}
//void Matrix_A2V::Construct(){ this->SetNullIni(); }
void Matrix_A2V::SetNull(){
    this->data.SetNull();
}
//void Matrix_A2V::SetNullIni(){ this->data.SetNull(); }
Matrix_A2V::~Matrix_A2V(){
    this->SetNull();
}
void Matrix_A2V::Assign(const Matrix_A2V&obj){
    this->data=obj.data;
}
Matrix_A2V& Matrix_A2V::operator = (const Matrix_A2V&obj){
    this->Assign(obj);
    return*this;
}
void Matrix_A2V::SetSize(int QLins, int QCols){
    int QLinsOld=this->GetQLines(), QColsOld=this->GetQColumns();
    //void SetSize(const Array2DSize&newSize, T*DefaultValParam=NULL);
    //void SetSize(int QExtRows=1, int IneRowsLength=1, T*DefaultValParam=NULL, bool RectNotVar=true);
    this->data.SetSize(QLins, QCols, NULL, true);
    //
    if(QLins>QLinsOld || QCols>QColsOld){
        for(int i=1; i<=QLins; i++){
            for(int j=QColsOld+1; j<=QCols; j++){
                this->SetComponent(0, i, j);
            }
        }
        for(int i=QLinsOld+1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->SetComponent(0, i, j);
            }
        }
    }
}
void Matrix_A2V::Set(double**y, int QLins, int QCols){
    this->SetSize(QLins, QCols);
    //int QLinsOld=this->GetQLines(), QColsOld=this->GetQColumns();
    //void Set(int QExtRows=1, int IneRowsLength=1, T**X=NULL, T*DefaultValParam=NULL);
    this->data.Set(QLins, QCols, y);
}
void Matrix_A2V::Set(std::vector<std::vector<double>>y){
    Array2DSize size =GetSizeOf2DVector(y);
    int minL=size.GetMinLength(), maxL=size.GetMaxLength(), Q=size.GetQExtRows(), L;
    this->data.Set(y);
    //
    if(minL!=maxL){
       for(int i=1; i<=Q; i++){
           L=size.GetLength(i);
           if(L<=maxL){
               for(int i=L+1; i<=maxL; i++){
                   this->data.AddToExtRow(0, i);
               }
           }
       }
   }
}
void Matrix_A2V::Set(double*y, int Q, bool ColOfVectorNotHorLine){
   this->data.Set(Q, ColOfVectorNotHorLine, y);
}
void  Matrix_A2V::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
    this->data.Set(y, ColOfVectorNotHorLine);
}
void Matrix_A2V::Set(double x, double y, double z){
  this->SetNull();
  this->SetSize(3, 1);
   this->data.SetElement(x, 1, 1);
   this->data.SetElement(y, 2, 1);
   this->data.SetElement(z, 3, 1);
}
//int GetQExtRows() const;
//template<typename T>int  Array2D_PS<T>::GetQExtRows() const
//int GetQLines() const;
int Matrix_A2V::GetQLines() const { return this->data.GetQExtRows(); }
int Matrix_A2V::GetQColumns() const { return this->data.GetMaxLength(); }
double Matrix_A2V::GetComponent(int LineN, int ColN) const{
    double y=0;
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        y=this->data.GetElement_AsVal(LineN, ColN);
    }
    return y;
}
void Matrix_A2V::SetComponent(double val, int LineN, int ColN){
    int QLins=this->GetQLines(), QCols=this->GetQColumns();
    if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
        this->data.SetElement(val, LineN, ColN);
    }
}
Matrix_A2V Matrix_A2V::VectorOfLineN(int LineN){
 Matrix_A2V M;
 bool ColOfVectorNotHorLine=true;
 std::vector<double>row;
 int QLins=this->GetQLines(), QCols=this->GetQColumns();
 if(LineN>=1 && LineN<=QLins){
     for(int i=1; i<=QCols; i++){
         row.push_back(this->GetComponent(LineN, i));
     }
 }
 M.Set(row, ColOfVectorNotHorLine);
 return M;
}
Matrix_A2V Matrix_A2V::MatrixLineN(int LineN){
 Matrix_A2V M;
 bool ColOfVectorNotHorLine=false;
 std::vector<double>row;
 int QLins=GetQLines(), QCols=GetQColumns();
 if(LineN>=1 && LineN<=QLins){
     for(int i=1; i<=QCols; i++){
         row.push_back(this->GetComponent(LineN, i));
     }
 }
 M.Set(row, ColOfVectorNotHorLine);
 return M;
}
Matrix_A2V Matrix_A2V::VectorOfColN(int ColN){
 Matrix_A2V M;
 bool ColOfVectorNotHorLine=true;
 std::vector<double>row;
 int QLins=GetQLines(), QCols=GetQColumns();
 if(ColN>=1 && ColN<=QCols){
     for(int i=1; i<=QLins; i++){
         row.push_back(this->GetComponent(i, ColN));
     }
 }
 M.Set(row, ColOfVectorNotHorLine);
 return M;
}
std::vector<double> Matrix_A2V::GetLineN(int LineN){
 std::vector<double>R;
 int QLins=GetQLines(), QCols=GetQColumns();
 if(LineN>=1 && LineN<=QLins){
     for(int i=1; i<=QCols; i++){
         R.push_back(this->GetComponent(LineN, i));
     }
 }
 return R;
}
std::vector<double>Matrix_A2V::GetColN(int ColN){
    std::vector<double>R;
    int QLins=GetQLines(), QCols=GetQColumns();
    if(ColN>=1 && ColN<=QCols){
    for(int i=1; i<=QLins; i++){
        R.push_back(this->GetComponent(i, ColN));
    }
 }
 return R;
}
Matrix_A2V Matrix_A2V::operator +(const Matrix_A2V&obj){
    double x;
    int QLins=GetQLines(), QCols=GetQColumns();
    if(this->GetQLines()==obj.GetQLines() && this->GetQColumns()==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->GetComponent(i, j)+obj.GetComponent(i, j);
                 this->SetComponent(x, i, j);
            }
        }
    }
    return *this;
}
Matrix_A2V Matrix_A2V::operator -(const Matrix_A2V&obj){
    double x;
    int QLins=GetQLines(), QCols=GetQColumns();
    if(this->GetQLines()==obj.GetQLines() && this->GetQColumns()==obj.GetQColumns()){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                x=this->GetComponent(i, j)-obj.GetComponent(i, j);
                this->SetComponent(x, i, j);
            }
        }
    }
    return *this;
}
Matrix_A2V Matrix_A2V::operator *(const Matrix_A2V&obj){
    /*double x;
    int QM, QLins=GetQLines(), QCols=GetQColumns();
    if(this->GetQColumns()==obj.GetQLines()){
        QM=this->GetQColumns();
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                for(int k=1; k<=QM; k++){
                    x=this->GetComponent(i, k)-obj.GetComponent(k, j);
                    this->SetComponent(x, i, j);
                }
            }
        }
    }
    return *this;*/
    double x;
    Matrix_A2V MT=obj;
    Matrix_A2V M1=(*(this));
    //Matrix *M2=&obj;//invalid conversion from const Matrix_PS* to Matrix_PS* [-fpermissive]
    //Matrix *M2=obj;//cannot convert const Matrix_PS to Matrix_PS* in initialization
    Matrix_A2V *M2;
    //M2=&obj;
    //M2=obj;//cannot convert const Matrix to Matrix* in assignment
    //M2=MT;//cannot convert const Matrix to Matrix* in assignment
    M2=&MT;
    //Matrix M3;
    int QL1, QL2, QL3, QC1, QC2, QC3, QM;
    QL1=this->GetQLines(), QL2=obj.GetQLines(), QC1=this->GetQColumns(), QC2=obj.GetQColumns();
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        this->SetSize(QL3, QC3);
        //M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2->GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                //M3.SetComponent(x3, i, j);
                this->SetComponent(x3, i, j);
            }
        }
    }
    //(*(this))=M3;
    return *this;

}
Matrix_A2V Matrix_A2V::operator /(const Matrix_A2V&obj){
    Matrix_A2V MR, MI;
    MI = obj.InverseMatrix();
    MR = MI * (*(this));
    return MR;
}

Matrix_A2V Matrix_A2V::operator *(double x){
    double cur;
    int QLins=GetQLines(), QCols=GetQColumns();
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            cur=this->GetComponent(i, j)*x;
            this->SetComponent(cur, i, j);
        }
    }
    return *this;
}

void Matrix_A2V::Transpose(){
    this->data.Transpose();
}
Matrix_A2V Matrix_A2V::TransposeTo(){
    Matrix_A2V M=*this;
    M.Transpose();
    return M;
}

void Matrix_A2V::SetX(double val){
    if(this->GetQLines()>=1){
        this->SetComponent(val, 1, 1);
    }
}

void Matrix_A2V::SetY(double val){
    if(this->GetQLines()>=2){
        this->SetComponent(val, 2, 1);
    }
}
void Matrix_A2V::SetZ(double val){
    if(this->GetQLines()>=3){
        this->SetComponent(val, 3, 1);
    }
}
double Matrix_A2V::GetX(){
    return this->GetComponent(1, 1);
}

double Matrix_A2V::GetY(){
   double y;
   if(this->GetQLines()>=2){
       y=this->GetComponent(2, 1);
   }
   return y;
}

double Matrix_A2V::GetZ(){
    double y;
    if(this->GetQLines()>=3){
        y=this->GetComponent(3, 1);
    }
    return y;
}


/*void Matrix::AddLine(std::vector<double>x, int N1){
 int L, Lmin, whereN, whatN;
 this->SetSize(this->QLins+1, this->QCols);
 L=x.size();
 //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
 Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
 for(int i=1; i<=N1-1; i++){
     this->y[this->QLins-1][i-1]=0;
 }
 for(int i=1; i<=Lmin; i++){
     this->y[this->QLins-1][N1-1+i-1]=x[i-1];
 }
 for(int i=Lmin+1; i<=this->QCols; i++){
     this->y[this->QLins-1][i-1]=0;
 }
 //return *this;
}
void Matrix::AddColumn(std::vector<double>x, int N1){
 int L, Lmin, whereN, whatN;
 this->SetSize(this->QLins, this->QCols+1);
 L=x.size();
 //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
 Lmin = L <= this->QLins-N1+1 ? L : this->QLins-N1+1;
 for(int i=1; i<=N1-1; i++){
     this->y[i-1][this->QCols-1]=0;
 }
 for(int i=1; i<=Lmin; i++){
     this->y[N1-1+i-1][this->QCols-1]=x[i-1];
 }
 for(int i=Lmin+1; i<=this->QLins; i++){
     this->y[i-1][this->QCols-1]=0;
 }
 //return *this;
}
void Matrix::InsLine(int N, std::vector<double>x, int N1){
 int L, Lmin;//, whereN, whatN;
 if(N>=1 && N<=this->QLins){
     this->SetSize(this->QLins+1, this->QCols);
     for(int i=QLins-1; i>=N; i--){
         for(int j=1; j<=this->QCols; j++){
             y[i+1-1][j-1]= y[i-1][j-1];
         }
     }
     L=x.size();
     //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
     Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
     for(int i=1; i<=N1-1; i++){
         this->y[N-1][i-1]=0;
     }
     for(int i=1; i<=Lmin; i++){
         this->y[N-1][N1-1+i-1]=x[i-1];
     }
     for(int i=Lmin+1; i<=this->QCols; i++){
         this->y[N-1][i-1]=0;
     }
 }
 //return *this;
}
void Matrix::InsColumn(int N, std::vector<double>x, int N1){
 int L, Lmin;//, whereN, whatN;
 if(N>=1 && N<=this->QCols){
     this->SetSize(this->QLins, this->QCols+1);
     for(int i=QCols-1; i>=N; i--){
         for(int j=1; j<=this->QLins; j++){
             y[j-1][i+1-1]= y[j-1][i-1];
         }
     }
     L=x.size();
     //Lmin = L <= this->QCols ? L : this->QCols;//uz N1=1
     Lmin = L <= this->QCols-N1+1 ? L : this->QCols-N1+1;
     for(int i=1; i<=N1-1; i++){
         this->y[N-1][i-1]=0;
     }
     for(int i=1; i<=Lmin; i++){
         this->y[N-1][N1-1+i-1]=x[i-1];
     }
     for(int i=Lmin+1; i<=this->QCols; i++){
         this->y[N-1][i-1]=0;
     }
 }
 //return *this;
}*/
//
void Matrix_A2V::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
 //std::vector<double>row;
 int QL=this->GetQLines(), QC=this->GetQColumns();
 Array2DSize size(QL, QC);
 //int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_;
 //int LreqCalcd;
 //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
 //Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, QC, 0, whatFromN, QDefaultValuesBefore);
 double *dflt=new double;
 (*(dflt))=0;
 //template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
 this->data.SetExtRow(                          N,               L,               x,           FromN,             QDefaultBefore,                false,                   dflt,       DefaultValsAreZerosNotOwn);
 delete dflt;
}
void  Matrix_A2V::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
 //template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 //template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 //std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
 //std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, std::vector<double> ArrOfDfltVals, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
 std::vector<double>row=GetNumericSubarray_byLs(x, FromN, QDfltValsBefore, this->GetQColumns());
 //double*defaultVal=new double;
 //*defaultVal=0;
 //Array2DSetExtRowN(T**&X,  const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
 //void SetExtRow(int ExtRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false);
 this->data.SetExtRow(      N,                    row,         FromN,       QDfltValsBefore,                        true);
 //if(x.siz)
 //delete defaultVal;
}
void  Matrix_A2V::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
 int QL=this->GetQLines(), QC=this->GetQColumns();
 Array2DSize size(QL,  QC);
 double*dflt=new double;
 (*(dflt))=0;
 //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
 this->data.SetIneRow(           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
 delete dflt;
}
void  Matrix_A2V::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
 //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
 //template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, std::vector<T>rowParam, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
 //template<typename T> void Array2DSetIneRowN(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IneRowN, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
 this->data.SetIneRow(           N,                      x, whatN1,                   QDfltValsBefore, defaultVal);
 delete defaultVal;
}
//
void Matrix_A2V::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
 int QLines=this->GetQLines(), QColumns=this->GetQColumns();
 //std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
 //std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, std::vector<double> ArrOfDfltVals, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
 std::vector<double>row0, row;
 Array1DAssign(row0, x, L);
 row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, QColumns);
 if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
     this->SetNull();
 }
 this->data.AddExtRow(row);
}
void Matrix_A2V::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
 Array2DSize size(QLines, QColumns);
 //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whereFromN=1, int whatFromN=1, bool RectNotVar=false, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){//44 //better but not checked
 double*defaultVal=new double;
 *defaultVal=0;
 if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
     this->SetNull();
 }
 //template<typename T> void Array2D_PS<T>::AddExtRow(std::vector<T>rowParam, int whatFromN, int QDefaultValsBefore, bool RectNotVar, T*DfltValParam, TValsShowHide*vsh)
 this->data.AddExtRow(x, 1, whatN1, true, defaultVal);
 delete defaultVal;
}
void Matrix_A2V::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
 //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1
 int QLines=this->GetQLines(), QColumns=this->GetQColumns();
 Array2DSize size(QLines, QColumns);
 double*defaultVal=new double;
 *defaultVal=0;
 if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
     this->SetNull();
 }
 this->data.AddIneRow(x, L, 1, whatN1, true, defaultVal);
 delete defaultVal;
}
void Matrix_A2V::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
 //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1){
 int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
 Array2DSize size(QLines, QColumns);
 double*defaultVal=new double;
 *defaultVal=0;
 if( (QLines==1 && QColumns==1 && L>1) || ((QLines==0||QColumns==0)&&L>0) ){
     this->SetNull();
 }
 //template<typename T>Array2DAddIneRow(T**&X, Array2DSize& size, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
 this->data.AddIneRow(      x,                                  0,           FromN,                        0,  defaultVal);
 delete defaultVal;
}

void Matrix_A2V::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
 this->data.InsExtRow(         N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
 delete defaultVal;
}
void Matrix_A2V::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
  Array2DSize size(this->GetQLines(), this->GetQColumns());
  double*defaultVal=new double;
  *defaultVal=0;
  //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
  this->data.InsExtRow(      N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
  delete defaultVal;
}
void Matrix_A2V::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
 this->data.InsIneRow(       N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
 delete defaultVal;
}
void Matrix_A2V::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
 //void InsIneRow(int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL);
 //void InsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL);
 this->data.InsIneRow(      N,                      x,                                0,       whatFromN,       QDefaultValsBefore,             defaultVal);
}
void Matrix_A2V::DelLine(int N){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 //Array1DDelElementFromN(this->y, QLines, N);
 //
 this->data.DelExtRowN(N);
}
void Matrix_A2V::DelColumn(int N){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 //template<typename T>void Array2DDelIneRow(T**&X, Array2DSize&size, int N)
 //
 this->data.DelIneRowN(N);
}


Matrix_A2V Matrix_A2V::SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N){
 Matrix_A2V M;
 int QLins=this->GetQLines(), QCols=this->GetQColumns(), QLinsNew=0, QColsNew=0, LineN, ColN;
 double val;
 if(Line1N>=1 && Line1N<=QLins && Line2N>=1 && Line2N<=QLins && Col1N>=1 && Col1N<=QCols && Col2N>=1 && Col2N<=QCols){
     if(Line1N<=Line2N  && Col1N<=Col2N){
         QLinsNew=Line2N-Line1N+1;
         QColsNew=Col2N-Col1N+1;
         M.SetSize(QLinsNew, QColsNew);
         //for(int i=Line1N; i<=Line2N; i++){
         for(int i=1; i<=QLinsNew; i++){
             //LineN=i-Line1N+1;
             LineN=i+Line1N-1;
             for(int j=Col1N; j<=Col2N; j++){
                 ColN=Col1N+j-1;
                 //ColN=j-Col1N+1;
                 val=this->GetComponent(LineN, ColN);
                 //val=this->GetElement(i, j);
                 M.SetComponent(val, i, j);
                 //M.SetElement(val, LineN, ColN);
             }
         }
     }else if(Line1N<=Line2N  && Col1N>Col2N){
         QLinsNew=Line2N-Line1N+1;
         QColsNew=Col1N-Col2N+1;
         M.SetSize(QLinsNew, QColsNew);
         for(int i=1; i<=QLinsNew; i++){
             LineN=i+Line1N-1;
             for(int j=1; j>=QColsNew; j++){
                 ColN=Col2N+j-1;//(changes to Col1N)
                 val=this->GetComponent(LineN, ColN);
                 M.SetComponent(val, i, j);
             }
         }
     }else if(Line1N>=Line2N  && Col1N<=Col2N){
         QLinsNew=Line1N-Line2N+1;
         QColsNew=Col2N-Col1N+1;
         M.SetSize(QLinsNew, QColsNew);
         for(int i=1; i<=QLinsNew; i++){
             LineN=Line2N+i-1;//(changes to Line1N)
             for(int j=1; j>=QColsNew; j++){
                 ColN=Col1N+j-1;
                 val=this->GetComponent(LineN, ColN);
                 M.SetComponent(val, i, j);
             }
         }
     }else{//both 1 > 2
         QLinsNew=Line1N-Line2N+1;
         QColsNew=Col1N-Col2N+1;
         M.SetSize(QLinsNew, QColsNew);
         for(int i=1; i<=QLinsNew; i++){
             LineN=Line2N+i-1;//(changes to Line1N)
             for(int j=1; j>=QColsNew; j++){
                 ColN=Col2N+j-1;//(changes to Col1N)
                 val=this->GetComponent(LineN, ColN);
                 M.SetComponent(val, i, j);
             }
         }
     }
 }
 return M;
}



Matrix_A2V Matrix_A2V::MinorTo(int LineN, int ColN) const
    {
        Matrix_A2V M;
        M=*this;
        // M = this.DelLineTo(LineN);
        // M = M.DelColTo(ColN);
        M.DelLine(LineN);
        M.DelColumn(ColN);
        return M;
    }

    void Matrix_A2V::Minor(int LineN, int ColumnN)
    {
        this->DelColumn(ColumnN);
        this->DelLine(LineN);
    }
    double Matrix_A2V::AlgSuppl(int LineN, int ColumnN)  const
    {
        double d, r;
        int QLines=this->GetQLines(), QColumns=this->GetQColumns();
        Matrix_A2V M;// in |C# wa M = new Matrix();
        if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
        {
            r = 666;
        }
        else
        {
            M = *this;
            M = MinorTo(LineN, ColumnN);
            d = M.Determinant();
            r = d;
            if ((LineN + ColumnN)%2 != 0)
            {
                r *= (-1);
            }
        }
        return r;
    }
     double Matrix_A2V::Determinant() const
    {
        double r, d, AlgSpl;
        int RowN;
        int QColumns=this->GetQColumns(), QLines=this->GetQLines();
        if (QColumns != QLines) return 666;
        else
        {
            if (QLines == 1)
            {
                r = this->GetComponent(1, 1);
            }
            else if (QLines == 2)
            {
                r = this->GetComponent(1, 1) * this->GetComponent(2, 2) - this->GetComponent(1, 2) * this->GetComponent(2, 1);
            }
            else if (QLines == 3)
            {
                //r = this->y[1-1][1-1]       *      this->y[2-1][2-1]  *       this->y[3-1][3-1]   +   this->y[1-1][3-1]     *      this->y[2-1][1-1]   *        this->y[3-1][2-1] +  this->y[3-1][1-1]       *  this->y[1-1][2-1]       *  this->y[2-1][3-1] -
                //    this->y[1-1][3-1]       *      this->y[2-1][2-1]  *       this->y[3-1][1-1]   -   this->y[1-1][1-1]     *        this->y[2-1][3-1] *        this->y[3-1][2-1] - this->y[3-1][3-1]        * this->y[1-1][2-1]        * this->y[2-1][1-1];
                r = this->GetComponent(1, 1) * this->GetComponent(2, 2) * this->GetComponent(3, 3) + this->GetComponent(1, 3) * this->GetComponent(2, 1) * this->GetComponent(3, 2) + this->GetComponent(3, 1) * this->GetComponent(1, 2) * this->GetComponent(2, 3) -
                    this->GetComponent(1, 3) * this->GetComponent(2, 2) * this->GetComponent(3, 1) - this->GetComponent(1, 1) * this->GetComponent(2, 3) * this->GetComponent(3, 2) - this->GetComponent(3, 3) * this->GetComponent(1, 2) * this->GetComponent(2, 1);
            }
            else
            {
                RowN = 1;
                r = 0;
                for (int j = 1; j <= QColumns; j++)
                {
                    //r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                    r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                }
            }
        }
        return r;
    }

    Matrix_A2V Matrix_A2V::UnionMatrix() const
    {
        int QLines = this->GetQLines(), QColumns = this->GetQColumns();
        int TQLines = QColumns, TQColumns = QLines;
        //Matrix MT = new Matrix();
        //MT = this.TransposeTo();
        Matrix_A2V MUR;//in C# = new Matrix();
        //double[][] c;
        double CurAlgSuppl;//, det = this.Determinant();
       // c = new double[TQLines][];
        //for (int i = 1; i <= TQLines; i++)
        //{
        //    c[i - 1] = new double[TQColumns];
        //}
        MUR.SetSize(TQLines, TQColumns);
        //
        for (int i = 1; i <= QLines; i++)
        {
            for (int j = 1; j <= QColumns; j++)
            {
                CurAlgSuppl = this->AlgSuppl(i, j);
                //c[j - 1][i - 1] = CurAlgSuppl;
                MUR.SetComponent(CurAlgSuppl, j, i);
            }
        }
        //
        //MUR = new Matrix(c, TQLines, TQColumns);
        return MUR;
    }
    Matrix_A2V Matrix_A2V::InverseMatrix() const
    {
        Matrix_A2V MIR;
        double det = this->Determinant();
        MIR = this->UnionMatrix();
        if (det != 0) MIR = MIR * (1 / det);
        return MIR;
    }


/*QString Matrix_A2V::ToString(){
 QString str="", cur;
 str="[[";
 int QLins=this->GetQLines(), QCols=this->GetQColumns();
 for(int i=1; i<=QLins-1; i++){
     str+="[";
     for(int j=1; j<=QCols-1; j++){
         cur.setNum(this->GetComponent(i, j));
         str+=cur;
         str+=", ";
         cur="";
     }
     cur.setNum(this->GetComponent(i, QCols));
     str+=cur;
     str+="];";
 }
 str+="[";
 //LastLine
 for(int j=1; j<=QCols-1; j++){
     cur.setNum(this->GetComponent(QLins, j));
     str+=cur;
     str+=", ";
     cur="";
 }
 //LastElt
 cur.setNum(this->GetComponent(QLins-1, QCols));
 str+=cur;
 str+="]]";
 return str;
}
std::string Matrix_A2V::ToStdString(){
 std::string ss;
 QString qs;
 qs=this->ToString();
 ss=qs.toStdString();
 return ss;
}*/

Matrix_A2V Matrix_A2V::GivensRotationTransformMatrix(int N1, int N2, Matrix_A2V*M, TValsShowHide*vsh){
 int QL;
 Matrix_A2V T(QL,QL);
 if(M==NULL)M=this;
 QL=M->GetQLines();
 double a11=M->GetComponent(N1, N1), a21=M->GetComponent(N2, N1), c12, s12, denom;
 for(int i=1; i<=QL; i++){
     for(int j=1; j<=QL; j++){
         T.SetComponent(0, i, j);
     }
 }
 for(int i=1; i<=QL; i++){
     T.SetComponent(1, i, i);
 }
 if(a21==0){
     c12=1;
     s12=0;
 }else{
     denom=sqrt(a11*a11+a21*a21);
     c12=a11/denom;
     s12=a21/denom;
 }
 writeln(vsh, " T=" +M->ToString());
 writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" +FloatToStr(c12) + " s12=" + FloatToStr(s12));
 T.SetComponent(c12, N1, N1);
 T.SetComponent(c12, N2, N2);
 T.SetComponent(s12, N1, N2);
 T.SetComponent(-s12, N2, N1);
 return T;
}
void Matrix_A2V::QRDecomposition(Matrix_A2V&Q, Matrix_A2V&R,  Matrix_A2V*M, TValsShowHide* vsh)
{
 writeln(vsh, "QRDecomposition starts working");
 if (M == NULL) M = this;
 int QL = M->GetQLines();
 int*ns=new int[QL-1];
 //int countTsInLine;
 int jn, ii, jj;
 Q.SetSize(QL, QL);
 for (int i = 1; i <= QL; i++){
     Q.SetComponent(1, i, i);
 }
 Matrix_A2V**Ts=new Matrix_A2V*[QL-1];
 for (int i = 1; i <= QL - 1; i++)
 {
     ns[i-1] = QL - 1 - i + 1;
     Ts[i - 1] = new Matrix_A2V[ns[i - 1]];
 }
 Matrix_A2V*TL=NULL;
 Matrix_A2V T;//, R=new Matrix(QL, QL);
 R.Assign(*M);
 writeln(vsh, "M="+M->ToString());
 writeln(vsh, "ini Q=" + Q.ToString());
 writeln(vsh, "ini R=" + R.ToString());
 for (int i = 1; i <= QL - 1; i++)
 {
     //countTsInLine = 0;
     for (int j = i + 1; j <= QL; j++)
     {
         //countTsInLine++; //in AddToVector
         writeln(vsh, "i=" + IntToStr(i)+" j="+IntToStr(j));
         //Matrix_VB GivensRotationTransformMatrix(int N1, int N2, Matrix_VB*M=NULL, TValsShowHide*vsh=NULL);
         T = R.GivensRotationTransformMatrix(i, j, NULL, vsh);
         writeln(vsh, "T=" + T.ToString());
         R = T * R;
         writeln(vsh, "cur R=" + R.ToString());
         jn = j - i;
         Ts[i - 1][jn - 1] = T;
     }
 }
 //R is completed, beginning wit Q
 for(int i=1; i<=QL-1; i++){
     ii = QL - 1 - i + 1;
     for (int j = 1; j <= ns[ii - 1]; j++){
         jj = ns[ii - 1] - j + 1;
         T = Ts[ii - 1][jj - 1];
         Q = Q * T;
     }
 }
 Q.Transpose();
 //
 delete[]ns;
 if(TL!=NULL)delete[]TL;
 for(int i=1; i<=QL-1; i++){
     delete[]Ts[i-1];
 }
 delete[]Ts;
 //
 writeln(vsh, "Answer:");
 writeln(vsh,"Q="+Q.ToString()+" R="+R.ToString());
 writeln(vsh, "QRDecomposition finishes working");
 //
}//fn QR decomp


Matrix_A2V Matrix_A2V::CalcMatrixOfDirCossByEulersAngles (Matrix_A2V MEulerAngles){
    Matrix_A2V MR(3, 3);
    double gamma = MEulerAngles.GetX() ,//* _PI / 180,
                       psi = MEulerAngles.GetY(),// * _PI / 180,
                       theta = MEulerAngles.GetZ();// * _PI / 180;
                MR.SetComponent(cos(psi) * cos(theta), 1, 1);
                MR.SetComponent(sin(psi) * sin(gamma) - cos(psi) * sin(theta) * cos(gamma), 1, 2);
                MR.SetComponent(sin(psi) * cos(gamma) + cos(psi) * sin(theta) * sin(gamma), 1, 3);
                MR.SetComponent(sin(theta), 2, 1);
                MR.SetComponent(cos(theta) * cos(gamma), 2, 2);
                MR.SetComponent(-cos(theta) * sin(gamma), 2, 3);
                MR.SetComponent(-sin(psi) * cos(theta), 3, 1);
                MR.SetComponent(cos(psi) * sin(gamma) + sin(psi) * sin(theta) * cos(gamma), 3, 2);
                MR.SetComponent(cos(psi) * cos(gamma) - sin(psi) * sin(theta) * sin(gamma), 3, 3);
                return MR;
}

Matrix_A2V Matrix_A2V::CalcCoordsTransformFromOldCSToNew(Matrix_A2V*CoordsInOldCSParam, Matrix_A2V*EulerAnglesParam, Matrix_A2V*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_A2V MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix_A2V MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew starts working");
    if(CoordsInOldCSParam!=NULL){
        MCoordsInOldCS=(*(CoordsInOldCSParam));
    }
    writeln(vsh, "MCoordsInOldCS");
    MCoordsInOldCS.StdCOut2D();
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    writeln(vsh, "MEulerAngles");
    MCoordsInOldCS.StdCOut2D();
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    writeln(vsh, "MCSOriginOfNewCSInOld");
    MCSOriginOfNewCSInOld.StdCOut2D();
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.InverseMatrix();
    writeln(vsh, "MDirCoss Inverted");
    M1.StdCOut2D();
    M2=MCoordsInOldCS-MCSOriginOfNewCSInOld;
    writeln(vsh, "M2=MCoordsInOldCS-MCSOriginOfNewCSInOld");
    M2.StdCOut2D();
    writeln(vsh, "M3=M1*M2");
    M3=M1*M2;
    M3.StdCOut2D();
    MCoordsInNewCS=M3;
    writeln(vsh, "CalcCoordsTransformFromOldCSToNew finishes working");
    return MCoordsInNewCS;
    /*
        Matrix M6, M7 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        //M7 = M2.TransposeTo();
        M7 = M2.InverseMatrix();
        M6 = M1 - M3;
        M4 = M7 * M6;
    */
}

Matrix_A2V Matrix_A2V::CalcCoordsTransformFromNewCSToOld(Matrix_A2V*CoordsInNewCSParam, Matrix_A2V*EulerAnglesParam, Matrix_A2V*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix_A2V MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix_A2V MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
    if(CoordsInNewCSParam!=NULL){
        MCoordsInNewCS=(*(CoordsInNewCSParam));
    }
    if(EulerAnglesParam!=NULL){
        MEulerAngles=(*(EulerAnglesParam));
    }
    if(CSOriginOfNewCSInOldParam!=NULL){
        MCSOriginOfNewCSInOld=(*(CSOriginOfNewCSInOldParam));
    }
    // Matrix      CalcMatrixOfDirCossByEulersAngles(Matrix MEulerAngles);
    MDirCoss=this->CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    /*
        Matrix M6 = null;
        M1.SetSize(3, 1, 1);
        M3.SetSize(3, 1, 1);
        M2.SetSize(3, 3, 1);
        M6 = M2 * M1;
        M4 = M6 + M3;
    */
}


QString Matrix_A2V::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_A2V::ColumnToString(int ColN, QString delim, bool useBrackets){
    int QL=this->GetQLines();
    QString s="", sn;
    if(ColN>=1 && ColN<=this->GetQColumns()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QL-1; i++){
            sn.setNum(this->GetComponent(i, ColN));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(QL, ColN));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}
QString Matrix_A2V::ToString(QString delimElem, QString delimRow, bool useBrackets){
    QString line, s="";
    int QL=this->GetQLines();
    if(useBrackets){
        s=s+"[";
    }
    for(int i=1; i<=QL-1; i++){
        line=LineToString(i, delimElem, useBrackets);
        s=s+line;
        s=s+delimRow;
    }
    line=this->LineToString(QL, delimElem, useBrackets);
    s=s+line;
    if(useBrackets){
        s=s+"]";
    }
}
void Matrix_A2V::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn
void Matrix_A2V::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    QString QS=this->ToString( delimElem, delimRow, useBrackets);
    std::string ss=QS.toStdString();
    std::cout<<ss<<std::endl;
}


// }



// class Matrix_PS1{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_PS1::Matrix_PS1(int QLins, int QCols){
 std::cout<<"Matrix_PS1 constr (QL, QC) works"<<std::endl;
 this->Construct();
 this->SetSize(QLins, QCols);
}
Matrix_PS1::Matrix_PS1(double**y, int QLins, int QCols){
 std::cout<<"Matrix_PS1 constr (**dbl, QL, QC) works"<<std::endl;
 this->Construct();
 this->Set(y, QLins, QCols);
}
Matrix_PS1::Matrix_PS1(std::vector<std::vector<double>>y){
 std::cout<<"Matrix_PS1 constr (vector<<dbl>>, QL, QC) works"<<std::endl;
 this->Construct();
 this->Set(y);
}

Matrix_PS1::Matrix_PS1(double*y, int Q, bool ColOfVectorNotHorLine){
 std::cout<<"Matrix_PS1 constr (*dbl, Q, bool) works"<<std::endl;
 this->Construct();
 this->Set(y, Q, ColOfVectorNotHorLine);
}
Matrix_PS1::Matrix_PS1(std::vector<double>y, bool ColOfVectorNotHorLine){
 std::cout<<"Matrix_PS1 constr (vector<dbl>,  bool) works"<<std::endl;
 this->Construct();
 this->Set(y, ColOfVectorNotHorLine);
}
Matrix_PS1::Matrix_PS1(double x, double y, double z){
 std::cout<<"Matrix_PS1 constr (x, y, z) works"<<std::endl;
 this->Construct();
 this->Set(x, y, z);
}
Matrix_PS1::Matrix_PS1(const Matrix_PS1&obj){
 std::cout<<"Matrix_PS1 COPY constr works"<<std::endl;
 this->Construct();
 this->Assign(obj);
}
void Matrix_PS1::Construct(){ this->SetNullIni(); }
void Matrix_PS1::SetNull(){
 if(this->y!=NULL){
     for(int i=1; i<=this->QLins; i++){
         delete[] this->y[i-1];
     }
     delete[] this->y;
 }
 this->QLins=0;
 this->QCols=0;
}
void Matrix_PS1::SetNullIni(){ this->y=NULL; this->QLins=0; this->QCols=0; }
Matrix_PS1::~Matrix_PS1(){
 std::cout<<"Matrix_PS1 Destructor works"<<std::endl;
 this->SetNull();
}
void Matrix_PS1::Assign(const Matrix_PS1&obj){
 this->SetNull();
 this->Set(obj.y, obj.QLins, obj.QCols);
}
Matrix_PS1& Matrix_PS1::operator = (const Matrix_PS1&obj){
 this->Assign(obj);
 return*this;
}
void Matrix_PS1::SetSize(int QLins, int QCols){
 double**z=NULL;
 int QLinsMin, QColsMin;
 if(this->QLins!=QLins || this->QCols!=QCols){
     z=new double*[QLins];
     for(int i=1; i<=QLins; i++){
         z[i-1]=new double[QCols];
     }
     //
     if(this->y!=NULL){
         QLinsMin=QLins<=this->QLins ? QLins : this->QLins;
         QColsMin=QLins<=this->QCols ? QCols : this->QCols;
         for(int i=1; i<=QLinsMin; i++){
             for(int j=1; j<=QColsMin; j++){
                 z[i-1][j-1]=y[i-1][j-1];
             }
             for(int j=QColsMin+1; j<=QCols; j++){
                 z[i-1][j-1]=0;
             }
         }
         for(int i=QLinsMin+1; i<=QLins; i++){
             for(int j=1; j<=QCols; j++){
                 z[i-1][j-1]=0;
             }
         }
     }
     //
     //if(this->y!=NULL){
     //    for(int i=1; i<=this->QLins; i++){
     //        delete[] this->y[i-1];
     //    }
     //    delete[] this->y;
     //}
     this->SetNull();
     //
     this->y=z;
     //
     this->QLins=QLins;
     this->QCols=QCols;
 }
}
void Matrix_PS1::Set(double**y, int QLins, int QCols){
 //this->SetNull();
 this->SetSize(QLins, QCols);
 if(y!=NULL){
     for(int i=1; i<=QLins; i++){
         for(int j=1; j<=QCols; j++){
             this->y[i-1][j-1]=y[i-1][j-1];
         }
     }
 }else{
     for(int i=1; i<=QLins; i++){
         for(int j=1; j<=QCols; j++){
             this->y[i-1][j-1]=0;
         }
     }
 }
}
void Matrix_PS1::Set(std::vector<std::vector<double>>y){
 //this->SetNull();
 int QLins=y.size(), QCols=y[1-1].size();
 this->SetSize(QLins, QCols);
 for(int i=1; i<=QLins; i++){
     for(int j=1; j<=QCols; j++){
         this->y[i-1][j-1]=y[i-1][j-1];
     }
 }
}
void Matrix_PS1::Set(double*y, int Q, bool ColOfVectorNotHorLine){
 if(ColOfVectorNotHorLine){
     this->SetSize(Q, 1);
     for(int i=1; i<=Q; i++){
         for(int j=1; j<=1; j++){
             this->y[i-1][j-1]=y[i-1];
         }
     }
     this->QLins=Q;
     this->QCols=1;
 }else{
     this->SetSize(1, Q);
     for(int i=1; i<=1; i++){
         for(int j=1; j<=Q; j++){
             this->y[i-1][j-1]=y[j-1];
         }
     }
     this->QLins=Q;
     this->QCols=1;
 }
}
void  Matrix_PS1::Set(std::vector<double>y, bool ColOfVectorNotHorLine){
 this->Set(y.data(), y.size(), ColOfVectorNotHorLine);
}
void Matrix_PS1::Set(double x, double y, double z){
  this->SetNull();
  this->SetSize(3, 1);
   this->y[1-1][1-1]=x;
   this->y[2-1][1-1]=y;
   this->y[3-1][1-1]=z;
}
int Matrix_PS1::GetQLines() const { return this->QLins; }
int Matrix_PS1::GetQColumns() const { return this->QCols; }
double Matrix_PS1::GetComponent(int LineN, int ColN) const{
 double y=0;
 if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
     y=this->y[LineN-1][ColN-1];
 }
 return y;
}
void Matrix_PS1::SetComponent(double val, int LineN, int ColN){
 if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
     this->y[LineN-1][ColN-1]=val;
 }
}

Matrix_PS1 Matrix_PS1::operator *(double x){
    double cur;
    for(int i=1; i<=this->QLins; i++){
        for(int j=1; j<=this->QCols; j++){
           cur=this->y[i-1][j-1]*x;
           this->y[i-1][j-1]=cur;
        }
    }
    return *this;
}


QString Matrix_PS1::LineToString(int LineN, QString delim, bool useBrackets){
    int QC=this->GetQColumns();
    QString s="", sn;
    if(LineN>=1 && LineN<=this->GetQLines()){
        if(useBrackets){
            s=s+"[";
        }
        for(int i=1; i<=QC-1; i++){
            sn.setNum(this->GetComponent(LineN, i));
            s=s+sn;
            s=s+delim;
        }
        sn.setNum(this->GetComponent(LineN, QC));
        s=s+sn;
        if(useBrackets){
            s=s+"]";
        }
    }
    return s;
}





void Matrix_PS1::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QL=this->GetQLines();
    std::string s, c;
    QString qs;
    s="";
    if(useBrackets){
        s="[";
    }
    qs=this->LineToString(1, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(QL>1){
        s=s+delimRow.toStdString();
    }
    std::cout<<s<<std::endl;
    for(int i=2; i<=QL-1; i++){
        if(useBrackets){
            s=" ";
        }
        qs=this->LineToString(i, delimElem, useBrackets);
        c=qs.toStdString();
        s=s+c;
        s=s+delimRow.toStdString();
        std::cout<<s<<std::endl;
    }
    if(useBrackets){
        s=" ";
    }
    qs=LineToString(QL, delimElem, useBrackets);
    c=qs.toStdString();
    s=s+c;
    if(useBrackets){
        s+="]";
    }
    std::cout<<s<<std::endl;
}//fn















Matrix_PS operator *(const Matrix_PS& M1, const Matrix_PS& M2){
    double x;
    Matrix_PS M3;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2.GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                M3.SetComponent(x3, i, j);
            }
        }
    }
    return M3;
}

Matrix_PL operator *(const Matrix_PL& M1, const Matrix_PL& M2){
    double x;
    Matrix_PL M3;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2.GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                M3.SetComponent(x3, i, j);
            }
        }
    }
    return M3;
}




Matrix_VS operator *(const Matrix_VS& M1, const Matrix_VS& M2){
    double x;
    Matrix_VS M3;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2.GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                M3.SetComponent(x3, i, j);
            }
        }
    }
    return M3;
}

Matrix_VL operator *(const Matrix_VL& M1, const Matrix_VL& M2){
    double x;
    Matrix_VL M3;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2.GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                M3.SetComponent(x3, i, j);
            }
        }
    }
    return M3;
}
Matrix_A2P operator *(const Matrix_A2P& M1, const Matrix_A2P& M2){
    double x;
    Matrix_A2P M3;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2.GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                M3.SetComponent(x3, i, j);
            }
        }
    }
    return M3;
}
Matrix_A2V operator *(const Matrix_A2V& M1, const Matrix_A2V& M2){
    double x;
    Matrix_A2V M3;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    double x1, x2, x3, mp;
    if(QC1==QL2){
        QM=QC1;
        QM=QL2;
        QL3=QL1;
        QC3=QC2;
        M3.SetSize(QL3, QC3);
        for(int i=1; i<=QL3; i++){
            for(int j=1; j<=QC3; j++){
                x3=0;
                for(int k=1; k<=QM; k++){
                    x1=M1.GetComponent(i, k);
                    x2=M2.GetComponent(k, j);
                    mp=x1*x2;
                    x3+=mp;
                }
                M3.SetComponent(x3, i, j);
            }
        }
    }
    return M3;
}


Matrix_A2P operator *(const Matrix_A2P& M, double k){
    Matrix_A2P R;
    double x;
    int QL=M.GetQLines(), QC=M.GetQColumns();
    R.SetSize(QL, QC);
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QC; j++){
            x=M.GetComponent(i, j);
            x*=k;
            R.SetComponent(x, i, j);
        }
    }
    return R;
}
Matrix_A2P operator *(double k, const Matrix_A2P& M){
    Matrix_A2P R;
    double x;
    int QL=M.GetQLines(), QC=M.GetQColumns();
    R.SetSize(QL, QC);
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QC; j++){
            x=M.GetComponent(i, j);
            x*=k;
            R.SetComponent(x, i, j);
        }
    }
    return R;
}
Matrix_A2V operator *(const Matrix_A2V& M, double k){
    Matrix_A2V R;
    double x;
    int QL=M.GetQLines(), QC=M.GetQColumns();
    R.SetSize(QL, QC);
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QC; j++){
            x=M.GetComponent(i, j);
            x*=k;
            R.SetComponent(x, i, j);
        }
    }
    return R;
}
Matrix_A2V operator *(double k, const Matrix_A2V& M){
    Matrix_A2V R;
    double x;
    int QL=M.GetQLines(), QC=M.GetQColumns();
    R.SetSize(QL, QC);
    for(int i=1; i<=QL; i++){
        for(int j=1; j<=QC; j++){
            x=M.GetComponent(i, j);
            x*=k;
            R.SetComponent(x, i, j);
        }
    }
    return R;
}




Matrix_VL fApproxSolveLinAlgEqsSysSeidel(const Matrix_VL&M, const Matrix_VL&V, Matrix_VL X0, TItersPrecision Precision){
    int QLines=M.GetQLines(), QColumns=M.GetQColumns(), countIters=0;
    double delta, det=M.Determinant(), val, valBef, valAft, val1, CoefErst, sum_bef_N, sum_aft_N, deltaSumQuadr;
    bool contin=true, cond_QIters, cond_delta;
    Matrix_VL X(QLines, 1);
    if(X0.GetQColumns()!=1 || X0.GetQLines()!=M.GetQLines()){
        X0.SetSize(M.GetQLines(), 1);
    }
    //if(fApprNonZero(det, Precision.precision)){

    //}else{
        while(contin){
            countIters++;
            for(int i=1; i<=QLines; i++){
                CoefErst=1/M.GetComponent(i, i);
                sum_bef_N=0;
                sum_aft_N=0;
                if(i==1){
                    for(int j=i+1; j<=i-1; j++){
                        valAft=M.GetComponent(i, j)*X0.GetComponent(i, 1);
                        sum_aft_N+=valAft;
                    }
                }else if(i==QLines){
                    for(int j=1; j<=i-1; j++){
                        valBef=M.GetComponent(i, j)*X0.GetComponent(i, 1);
                        sum_bef_N+=valBef;
                    }
                }else{
                    for(int j=i+1; j<=i-1; j++){
                        valAft=M.GetComponent(i, j)*X0.GetComponent(i, 1);
                        sum_aft_N+=valAft;
                    }
                    for(int j=1; j<=i-1; j++){
                        valBef=M.GetComponent(i, j)*X0.GetComponent(i, 1);
                        sum_bef_N+=valBef;
                    }
                }
                val1=V.GetComponent(i, 1);
                val=CoefErst*(val1-(sum_bef_N+sum_aft_N));
                X.SetComponent(val, i, 1);
                deltaSumQuadr=sqrt(val*val-val1*val1);
                X0.SetComponent(val, i, 1);//ors X0[i]=X[i]
            }//for
            //
            delta=sqrt(val*val-val1*val1);
            //cond_QIters=(countIters<Precision.MaxQIters);
            //cond_delta=(delta<=Precision.precision);
            contin=Precision.ContinieIterations(delta, countIters);
        }//while
    //}

    return X;
}

std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_PS& M){
    std::vector<double> C;
    int QRows=M.GetQLines(), QColumns=M.GetQColumns();
    Matrix_PS vect(QRows, 1);
    vect.SetX(1);//rest wizeros by default
    for(int i=1; i<=QRows-1; i++){
        vect=M*vect;
    }
    return C;
}

std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_PL& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_VS& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_VL& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_A2P& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_A2V& M);
