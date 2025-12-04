#include <QCoreApplication>
#include<iostream>
#include"stdio.h"
//#include"conio.h"
#include"math.h"



bool ComparX1BeforeX2IfSortAscending(double x1, double x2, int vsh=0){
    //if(vsh==1) printf("ComparX1BeforeX2IfSoreAscending starts working, conmparing %Lf and %Lf\n", x1, x2);
    return (x1<=x2);
}

bool ComparX1BeforeX2IfSortDescending(double x1, double x2, int vsh=0){
    // if(vsh==1) printf("ComparX1BeforeX2IfSoreDescending starts working, conmparing Lf and %f\n", x1, x2);
    return (x1>=x2);
}

void Sort(double*X, int L, int vsh, bool (*ComparMethodX1BeforeX2)(double, double, int), int z=0){
    double buf;
    if(vsh==1) printf("Sort finishes working\n");
    if(vsh==1) printf("Arr before sort(L=%d)\n", L);
    for(int i=1; i<=9; i++){
        if(vsh==1) printf("%f;",X[i-1]);
    }
    printf("\n");
    for(int i=1; i<=L-1; i++){
        for(int j=i+1; j<=L; j++){
            if(vsh==1) printf("i=%d j=%d)\n", i, j);
            if(ComparMethodX1BeforeX2(X[j-1], X[i-1], vsh)){
                if(vsh==1) printf("Bef: X[%d]=%f, X[%d]=%f\n", i, X[i-1], j, X[j-1]);
                buf=X[i-1];
                X[i-1]=X[j-1];
                X[j-1]=buf;
                if(vsh==1) printf("Aft: X[%d]=%Lf, X[%d]=%f\n", i, X[i-1], j, X[j-1]);
            }else{
                if(vsh==1) printf("false, X[j] not before X[i] \n");
            }
        }
    }
    if(vsh==1) printf("Arr after sort\n");
    for(int i=1; i<=9; i++){
        if(vsh==1) printf("%f;",X[i-1]);
    }
    if(vsh==1) printf("Sort finishes working\n");
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    double arr[9]={2, 5, 3, 8, 4, 7, 6, 1, 9};
    int L=9, vsh=0;
    bool (*ComparX1BeforeX2IfSort)(double, double, int);
    ComparX1BeforeX2IfSort=ComparX1BeforeX2IfSortAscending;
    printf("Arr before Sort:\n");
    for(int i=1; i<=9; i++){
        printf("%f;",arr[i-1]);
    }
    printf("\n");
    Sort(arr, L, vsh, ComparX1BeforeX2IfSortAscending);
     Sort(arr, L, vsh, ComparX1BeforeX2IfSortDescending);
    //Sort(arr, L, vsh, ComparX1BeforeX2IfSort);
    printf("Arr after Sort:\n");
    for(int i=1; i<=9; i++){
        printf("%f;",arr[i-1]);
    }
    printf("\n");
    return a.exec();
}
