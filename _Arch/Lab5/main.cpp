#include <QCoreApplication>
#include<iostream>
#include<math.h>

void swap(int&a, int &b){
    int buf=a;
    a=b;
    b=buf;
}

double intPow(double x, int y){
    double f=1;
    if(y==1){
        f=y;
    }else if(y>0){
        for(int i=1; i<=y; i++){
            f*=x;
        }
    }else if(y<0){
        for(int i=1; i<=-y; i++){
            f/=x;
        }
    }//else remains 1
    return f;
}

int gcd(int a, int b, int vsh=0){
    if(vsh==1)std::cout<<"gcd starts. a="<<a<<" b="<<b<<std::endl;
    if(a<b){
        if(vsh==1)std::cout<<a<<"<"<<b<<" => ";
        swap(a, b);
        if(vsh==1)std::cout<<"a="<<a<<" b="<<b<<std::endl;
    }
    if(vsh==1)std::cout<<" b="<<b<<std::endl;
    while(b){//b!=0 or what?
        if(vsh==1)std::cout<<"... a="<<a<<" b="<<b<<" a %=b :"<<std::endl;
        a %= b;
        if(vsh==1)std::cout<<"a="<<a<<" b="<<b<<" Swapping "<<std::endl;
        swap(a, b);
        if(vsh==1)std::cout<<"a="<<a<<" b="<<b<<std::endl;
    }
    if(vsh==1)std::cout<<"gcd finishes. Answer: a="<<a<<std::endl;
    return a;
}

double f_L5V1T1(double x, double*a, int n){
    double f=0;
    //for(int i=1; i<=n; i++){
    //    f+=intPow(-1, n)*a[i-1]*intPow(x, i);
    //}
    if(n%2==0){
        for(int i=1; i<=n; i++){
            f+=intPow(-1, n)*a[i-1]*intPow(x, i);
        }
    }else{
        for(int i=1; i<=n; i++){
            f-=intPow(-1, n)*a[i-1]*intPow(x, i);
        }
    }
    f+=a[n];
    return f;
}

void Lab5Vrn1Task1(){
    int n=4;
    double*a=new double[n+1];
    double x=4, y=5, z;
    a[0]=3;
    a[1]=5;
    a[2]=4;
    a[3]=8;
    a[4]=6;
    z=f_L5V1T1(x, a, n)-f_L5V1T1(y, a, n)+f(x-y, a, n)*f(x-y, a, n);
    std::cout<<"answer="<<z<<std::endl;
    delete[]a;
}

void Lab5Vrn1Task2(){

}




int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    int xa=60, xb=14;
    int vsh=1;
    int nod=gcd(xa, xb, vsh);
    std::cout<<"max common divisor for "<<xa<<" and "<<xb<<" is "<<nod<<std::endl;

    return a.exec();
}


