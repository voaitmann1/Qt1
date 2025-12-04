#ifndef MYMATHLIB_H
#define MYMATHLIB_H

#include<iostream>//for NULL, so!
#include<math.h>

//class MyMathLib
//{
//public:
//    MyMathLib();
//};

struct TPosInSucc{
    bool isGreater, isLess, isWithin;
    int equalN, lessN;
};

void Distrib(double LB, double HB, double dXGiven, int QGiven, int ByDX1Q2Or3And4, bool QIsQValsNotSects, double Y[]){
    int QSectsGiven= QIsQValsNotSects ? QGiven : QGiven-1, QSects=QSectsGiven;
    double dx=(HB-LB)/QSects;
    switch(ByDX1Q2Or3And4){
        case 1:
            while(dx>dXGiven){
               QSects++;
               dx=(HB-LB)/QSects;
            }
        break;
        case 2:
            //NOp;//Q is given, nothing to change
        break;
        case 3:
            while(dx>dXGiven){
                QSects++;
                dx=(HB-LB)/QSects;
            }
        break;
        case 4:

        break;
    }
    Y[0]=LB;
    Y[QSects]=HB;
    for(int i=1; i<=QSects-1; i++){
        Y[i-1]=LB+(i-1)*dx;
    }
}

bool IsEqualApprox(double x1, double x2, double eps=1E-7){
    bool verdict;
    verdict=(abs(x1-x2)<=eps);
    return verdict;
}
bool IsGreaterSignificantly(double x1, double x2, double eps=1E-7){
    bool verdict;
    verdict=(abs(x1)-abs(x2)>=eps);
    return verdict;
}
bool IsLessSignificantly(double x1, double x2, double eps=1E-7){
    bool verdict;
    verdict=(abs(x2)-abs(x1)>=eps);
    return verdict;
}
bool IsNotEqualSignificantly(double x1, double x2, double eps=1E-7){
    bool verdict;
    verdict=!IsEqualApprox(x1, x2, eps);
    return verdict;
}
bool IsGreaterOrEqualApprox(double x1, double x2, double eps=1E-7){
    bool verdict;
    verdict=!IsLessSignificantly(x1, x2, eps);
    return verdict;
}
bool IsLessOrEqualApprox(double x1, double x2, double eps=1E-7){
    bool verdict;
    verdict=!IsGreaterSignificantly(x1, x2, eps);
    return verdict;
}

TPosInSucc FindPosInSucc(double x, double X[], int Q, double eps=1E-7){
    TPosInSucc pos;
    pos.equalN=0;
    pos.lessN=0;
    pos.isWithin=false;
    pos.isGreater=false;
    pos.isLess=false;
    if(x<X[0]){
        pos.isLess=true;
    }else if(x>X[Q-1]){
        pos.isGreater=true;
    }else{
        pos.isWithin=true;
        //
        for(int i=1; i<=Q; i++){
            if(IsEqualApprox(x, X[i-1], eps)){
                pos.equalN=i;
            }
        }
        //
        if(pos.equalN==0){
            for(int i=1; i<=Q-1; i++){
                if(x>X[i-1] && x<X[i+1-1]){
                    pos.lessN=i;
                }
            }
        }
    }
    return pos;
}
double LinInterp(double x, double X[], double Y[], int Q, double eps=1E-7){
    TPosInSucc pos=FindPosInSucc(x, X, Q, eps);
    double y=0, k, x1, x2, y1, y2;
    if(pos.equalN>0){
        y=Y[pos.equalN-1];
    }else{
        if(pos.isLess){
            x1=X[0];
            x2=X[1];
            y1=Y[0];
            y2=Y[1];
        }else if(pos.isGreater){
            x1=X[Q-1-1];
            y1=Y[Q-1-1];
            x2=X[Q-1];
            y2=Y[Q-1];
        }else{
            x1=X[pos.lessN-1];
            y1=Y[pos.lessN-1];
            x2=X[pos.lessN+1-1];
            y2=Y[pos.lessN+1-1];
        }
        k=(y2-y1)/(x2-x1);
        y=k*(x-x1)+y1;
    }
    return y;
}

double IntegrTrap(double X[], double Y[], int Q){
    double S=0, cur, h;
    for(int i=1; i<=Q-1; i++){
        h=X[i+1-1]-X[i-1];
        cur=(Y[i+1-1] + Y[i-1])/2 * h;
        S+=cur;
    }
    return S;
}

void QuadraticEquation(double a, double b, double c, double&d, double&ReX1, double&ImX1, double&ReX2, double&ImX2){
    d=b*b-4*a*c;
    if(d>=0){
        ReX1=(-b+sqrt(d))/2/a;
        ReX2=(-b-sqrt(d))/2/a;
        ImX1=0;
        ImX2=0;
    }else{
         ReX1=-b/2/a;
         ReX2=ReX1;
         ImX1=sqrt(-d)/2/a;
         ImX2=-sqrt(-d)/2/a;
    }
}
void CubicEquation(double c3, double c2, double c1, double c0, double&Re1, double&Re2, double&Im2, double&Re3, double&Im3/*, ref string[]s*/){
            //s=new string[6];
            //s[1-1]="c3="+c3.ToString()+" c2="+c2.ToString()+" c1="+c1.ToString()+" c0="+c0.ToString();
            double a, b, c, A, B, p, q, Q, alfa, CosAlfa, ReY1, ReY2, ReY3;
            a=c2/c3; b=c1/c3; c=c0/c3;
            p=-a*a/3+b;
            q=2*a*a*a/27-a*b/3+c;
            Q=p*p*p/27+q*q/4;
            B = 0; CosAlfa = 0; alfa = 0; A = 0;
            //s[2-1]="p="+p.ToString()+" q="+q.ToString()+" Q="+Q.ToString();
            if(Q<0){
                //s[3-1]="Equation has 3 real not equal roots";
                CosAlfa=-q/(2*sqrt(-(p/3)*(p/3)*(p/3)));
                alfa=acos(CosAlfa);
                ReY1 = 2.0 * sqrt(-(p / 3.0)) * cos(alfa / 3.0);
                ReY2 = 2 * sqrt(-(p / 3)) * cos(alfa / 3 + 2 * 3.1415927 / 3);
                ReY3 = 2 * sqrt(-(p / 3)) * cos(alfa / 3 - 2 * 3.1415927 / 3);
                Im2=0; Im3=0;
            }else{
               // if(Q>0)s[3-1]="Equation has 1 real and 2 complex roots";
               //else  s[3-1]="Equation has 3 real roots, min 2 of them are equal";
                if ((-q / 2 + sqrt(Q)) >= 0)
                {
                    A =pow((-q / 2 + sqrt(Q)), 1 / 3.0);
                }else{
                    A = -pow(-(-q / 2 +sqrt(Q)), 1 / 3.0);
                }
                if ((-q / 2 -sqrt(Q)) >= 0)
                {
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
        }

bool EquationOf4thPower(double c4, double c3, double c2, double c1, double c0, double&Re1, double&Im1, double&Re2, double&Im2, double&Re3, double&Im3, double&Re4, double&Im4/*,ref string[]s*/){
            double e2pD;
            bool AllRight=true;
            //QString[] si=new string[27];
            //string []ResolveStr=null;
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
            //si[2-1]="Cubic resolvent: "+ResolvC3.ToString()+"*y^3+"+ResolvC2.ToString()+"*y^2+"+ResolvC1.ToString()+"*y+"+ResolvC0.ToString()+"=0";
            CubicEquation(ResolvC3, ResolvC2, ResolvC1, ResolvC0, ResolvRe1, ResolvRe2, ResolvIm2, ResolvRe3, ResolvIm3);//, ref ResolveStr);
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
                QuadraticEquation(Eq1C2, Eq1C1, Eq1C0, e2pD, Root1Eq1Re1, Root1Eq1Im1, Root2Eq1Re2, Root2Eq1Im2);
                QuadraticEquation(Eq2C2, Eq2C1, Eq2C0, e2pD, Root3Eq2Re1, Root3Eq2Im1, Root4Eq2Re2, Root4Eq2Im2);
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
               //     si[18 - 1] += Root3Eq2Re1.ToString();
               // }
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
            return AllRight;
        }//fn



#endif // MYMATHLIB_H
