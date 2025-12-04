#ifndef MYARRAYLIB1_H
#define MYARRAYLIB1_H

#include"mylib.h"

//class MyArrayLib1
//{
//public:
//    MyArrayLib1();
//};

//=== wi 1D arrays ======================================================================================================================================

template <typename T> void Array1DShowConsole(T*x, int Q, std::string delim="; ", bool LineNotCol=true){
    if(x!=NULL){
        for(int i=1; i<=Q-1; i++){
            std::cout<<x[i-1];
            if(LineNotCol){
                std::cout<<delim;
            }else{
                std::cout<<std::endl;
            }
        }
        std::cout<<x[Q-1];
        std::cout<<std::endl;
    }
}
template <typename T> void Array1DShowConsole(std::vector<T>x, std::string delim="; ", bool LineNotCol=true){
    int Q=x.size();
    if(x.size()!=0){
       for(int i=1; i<=Q-1; i++){
           std::cout<<x[i-1];
           if(LineNotCol){
               std::cout<<delim;
           }else{
               std::cout<<std::endl;
           }
       }
       std::cout<<x[Q-1];
       std::cout<<std::endl;
   }
}

template <typename T> std::vector<T> Array1DAssign_VbyP(int Qy, T*y=NULL,  T*DfltValParam=NULL){
    std::vector<T>vec;
    T DfltVal;
    if(DfltValParam!=NULL) DfltVal=(*(DfltValParam));
    if(Qy==0){
        if(y==NULL){
            vec.clear();
        }
    }else{
        if(y==NULL){
            for(int i=1; i<=Qy; i++){
                vec.push_back(DfltVal);
            }
        }else{
            for(int i=1; i<=Qy; i++){
                vec.push_back(y[i-1]);
            }
        }
    }
    return vec;
}
template <typename T> void Array1DAssign(std::vector<T>&vec, T y[], int L=0){
    vec.clear();
    int Q=vec.size();
    if(L==0){
        vec.assign(y, y+sizeof(y)/sizeof(y[0]));
    }else{
        for(int i=1; i<=L; i++){
            vec.push_back(y[i-1]);
        }
    }
}

template <typename T> void  Array1DAssign_PbyP(T*&x, int Qx=0, T*y=NULL, int Qy=0,  T*DfltValParam=NULL){
    T DfltVal;
    if(Qy==0){
        if(y!=NULL){
            Qy=Qx;
        }
    }
    if(Qx!=Qy && Qx>0){
        if(x!=NULL){
            delete[]x;
            x=NULL;
        }
    }
    if(x==NULL && Qy>0){
        x=new T[Qy];
    }
    if(Qy>0){
        if(y!=NULL){
            for(int i=1; i<=Qy; i++){
                x[i-1]=y[i-1];
            }
        }else{
            if(DfltValParam!=NULL){
                DfltVal=(*(DfltValParam));
            }
            for(int i=1; i<=Qy; i++){
                x[i-1]=DfltVal;
            }
        }
    }
}
template <typename T> void  Array1DAssign(T*&x, int Qx, std::vector<T>y, T*DfltValParam=NULL){
    Array1DAssign(x, Qx, y.data(), y.size(), DfltValParam);
}
template <typename T> void  Array1DAssign(std::vector<T>&x, std::vector<T>y){
    x=y;
}

template <typename T> void  Array1DAssign(T*&x, T*y=NULL, int Q=0, T*DfltValParam=NULL){
    T DetfaulVal;
    if(DfltValParam!=NULL){
        DetfaulVal=(*(DfltValParam));
    }
    if(x!=NULL){
        delete[]x;
        x=NULL;
    }
    if(y!=NULL && Q>0){
        x=new T[Q];
        for(int i=1; i<=Q; i++){
            x[i-1]=y[i-1];
        }
    }else if(y==NULL && Q>0){
        for(int i=1; i<=Q; i++){
            x[i-1]=DetfaulVal;
        }
    }
}
template <typename T> void  Array1DAssign(T*&x, T DfltValParam, int Q=0, T*y=NULL){
    if(x!=NULL){
        delete[]x;
        x=NULL;
    }
    if(y!=NULL && Q>0){
        x=new T[Q];
        for(int i=1; i<=Q; i++){
            x[i-1]=y[i-1];
        }
    }else if(y==NULL && Q>0){
        for(int i=1; i<=Q; i++){
            x[i-1]=DfltValParam;
        }
    }
}
template <typename T> void  Array1DAssign(T*&x, std::vector<T>y){
    T DfltRndmVal;
    Array1DAssign(x, DfltRndmVal, y.size(), y.data());
}

template <typename T> void Array1DAssignRepeatingSingleVal(T val, T*&X, int Q=1){
    if(X!=NULL){
        delete[]X;
    }
    X=new T[Q];
    for(int i=1; i<=Q; i++){
        X[i-1]=val;
    }
}
template <typename T> void Array1DAssignRepeatingSingleVal(T val, std::vector<T>&X, int Q=1){
    X.clear();
    for(int i=1; i<=Q; i++){
        X.push_back(val);
    }
}
template <typename T> std::vector<T> Array1DAssignRepeatingSingleVal(T val, int Q=1){
    std::vector<T>X;
    for(int i=1; i<=Q; i++){
        X.push_back(val);
    }
    return X;
}

template <typename T>std::vector<T> Array1DGetSubArray(T*x, int wholeRowL, int FromN=1, int ToN=0, T*DfltValParam=NULL){
    std::vector<T>y;
    int LastN;
    T DfltVal;
    if(DfltValParam!=NULL){
        DfltVal=(*(DfltValParam));
    }
    if(ToN==0){
        ToN=wholeRowL;
    }
    if(FromN<1){
        FromN+=wholeRowL;
    }
    if(ToN<1){
        ToN+=wholeRowL;
    }
    if(FromN>0 || ToN>0){
        if(FromN<0){
            for(int i=FromN; i<1; i++){
                y.push_back(DfltVal);
            }
            if(ToN<=wholeRowL){
                for(int i=1; i<=ToN; i++){
                    y.push_back(x[i-1]);
                }
            }else{
                for(int i=1; i<=wholeRowL; i++){
                    y.push_back(x[i-1]);
                }
                for(int i=wholeRowL+1; i<=ToN; i++){
                    y.push_back(DfltVal);
                }
            }
        }else if(FromN<ToN && FromN<=wholeRowL){
            if(ToN<=wholeRowL){
                for(int i=FromN; i<=ToN; i++){
                    y.push_back(x[i-1]);
                }
            }else{
                for(int i=FromN; i<=wholeRowL; i++){
                    y.push_back(x[i-1]);
                }
                for(int i=wholeRowL+1; i<=ToN; i++){
                    y.push_back(DfltVal);
                }
            }
        }else if(ToN<FromN && ToN<=wholeRowL && FromN>=1){
            for(int i=FromN; i>=wholeRowL+1; i--){
                y.push_back(DfltVal);
            }
            if(ToN>=1){
                for(int i=wholeRowL; i>=ToN; i--){
                     y.push_back(x[i-1]);
                }
            }else{
                for(int i=wholeRowL; i>=1; i--){
                     y.push_back(x[i-1]);
                }
                for(int i=0; i>=ToN; i--){
                   y.push_back(DfltVal);
                }
            }
        }
    }
    return y;
}
template <typename T>std::vector<T> Array1DGetSubArray(std::vector<T>x,  int FromN=1, int ToN=0, T*DfltValParam=NULL){
   return  Array1DGetSubArray(x.data(), x.size(), FromN, ToN, DfltValParam);

}

template <typename T>std::vector<T> Array1DGetSubArray_byNs(T*x, int LOld, int N1=1, int N2=-1, T*DfltValParam=NULL){
    std::vector<T>y;
    T DfltVal;
    int Nmin, Nmax;
    if(DfltValParam!=NULL){
        DfltVal=(*(DfltValParam));
    }
    if(N1<0){
        N1+=(LOld+1);
    }
    if(N2<0){
        N2+=(LOld+1);
    }
    if(N1<=N2){
        if(N1<0){
            for(int i=1; i<=(-N1-1); i++){
                y.push_back(DfltVal);
            }
            N1=1;
        }
        Nmin= N2<=LOld ? N2: LOld;
        for(int i=1; i<=Nmin; i++){
            y.push_back(x[i-1]);
        }
        for(int i=LOld+1; i<=N2; i++){
            y.push_back(DfltVal);
        }
    }else{
        if(N1>LOld){
           for(int i=N1; i>=LOld+1; i--){
               y.push_back(DfltVal);
           }
           N1=LOld;
        }
        Nmax = N2>=1 ? N2: 1;
        for(int i=N1; i>=Nmax; i--){
             y.push_back(x[i-1]);
        }
        if(N2<0){
            for(int i=1; i>=(-N2); i--){
                y.push_back(DfltVal);
            }
        }
    }
    return y;
}
template <typename T>std::vector<T> Array1DGetSubArray_byNs(std::vector<T>x,  int N1=1, int N2=-1, T*DfltValParam=NULL){
    return  Array1DGetSubArray_byNs(x.data(), x.size(), N1, N2, DfltValParam);
}

template <typename T>std::vector<T> Array1DGetSubArray_byLs(T*x, int Lold, int Lnew=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    std::vector<T>y;
    T DfltVal;
    bool contin;
    int whereCurN, whatCurN;
    if(DfltValParam!=NULL){
        DfltVal=(*(DfltValParam));
    }
    if(Lnew==0){
        Lnew=Lold-(FromN-1)+FirstDefaultValues;
    }
    for(int whereCurN=1; whereCurN<=FirstDefaultValues; whereCurN++){
        y.push_back(DfltVal);
    }
    whereCurN=FirstDefaultValues;
    whatCurN=FromN-1;
    contin=(Lold>0);
    //contin=(whereN>=1 && whereN<Lold && whatN<Lnew);
    if(x!=NULL){
        while(contin){
            whatCurN++;
            whereCurN++;
            y.push_back(x[whatCurN-1]);
            if(whereCurN==Lnew){
                contin=false;
            }
            if(whatCurN==Lold){
                contin=false;
            }
        }
    }else{
        while(contin){
            whatCurN++;
            whereCurN++;
            y.push_back(DfltVal);
            //contin=(whereN<Lold && whatN<Lnew);
            if(whereCurN==Lnew){
                contin=false;
            }
            if(whatCurN==Lold){
                contin=false;
            }
        }
    }
    whereCurN=Lold-(FromN-1)+FirstDefaultValues;
    if(whereCurN<Lnew){
        for(int i=whereCurN+1; i<=Lnew; i++){
            y.push_back(DfltVal);
        }
    }
    return y;
}

template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    std::vector<T>y;
    T DefaultValue, CurrentValue;
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lnew=0;
    if(DfltValParam!=NULL)DefaultValue=*DfltValParam;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesBefore=0);
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(Lnew, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lreq, whatFromN, FirstDefaultValues);
    //wa ef corr: Calc_Array1DSubArray_byLs_MarkupNs(preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lnew, FromN, FirstDefaultValues);
    for(int i=1; i<=preN2_; i++){
        y.push_back(DefaultValue);
    }
    if(ForOwnN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurrentValue=x[i-1];
            y.push_back(CurrentValue);
        }
    }
    if(postN1>0){
        for(int i=postN1; i<=postN2_; i++){
            //CurrentValue=x[i-1];
            y.push_back(DefaultValue);
        }
    }
    return y;
}
template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(std::vector<T>x, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    std::vector<T>y;
    int Lold = x.size();
    T DefaultValue, CurrentValue;
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lnew=0;
    if(DfltValParam!=NULL)DefaultValue=*DfltValParam;
    //wa ef corr: Calc_Array1DSubArray_byLs_MarkupNs(preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lnew, FromN, FirstDefaultValues);
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(Lnew, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lreq, whatFromN, FirstDefaultValues);//taks in ef-fn, ms'arb hin
    for(int i=1; i<=preN2_; i++){
        y.push_back(DefaultValue);
    }
    if(ForOwnN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurrentValue=x[i-1];
            y.push_back(CurrentValue);
        }
    }
    if(postN1>0){
        for(int i=postN1; i<=postN2_; i++){
            //CurrentValue=x[i-1];
            y.push_back(DefaultValue);
        }
    }
    return y;
}


template <typename T>std::vector<T> Array1DGetSubArray_byLs(std::vector<T>x, int Lnew=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    //std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    return Array1DGetSubArray_byLs(             x.data(), x.size(),       Lnew,       FromN,       FirstDefaultValues, DfltValParam);
}




template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T*DefaultRow, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, int dfltRowL_ifNegativeThanETLold=-1){
    //woi abls T*DefaultRow=NULL, ma so S'ak fn co no dfltVal et no shift
    //if DefaultRow==NULL so used random default val et dfltRowL_ifNegativeThanETLold=0, ma so - qut utf hic fn? Es fns co dflt 1 val et co no dflts
    //if DefaultRow s'satq long, dfltRowL_ifNegativeThanETLold s'am fin et by dflt <0
    //
    std::vector<T>y;
    T DefaultRandomValue, CurrentValue;
    if(DefaultRow==NULL){
        dfltRowL_ifNegativeThanETLold=0;
    }else if(dfltRowL_ifNegativeThanETLold<0){
        dfltRowL_ifNegativeThanETLold=Lold;
    }
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lnew=0;
    //if(DfltValParam!=NULL)DefaultValue=*DfltValParam;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesBefore=0);
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(Lnew, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lreq, whatFromN, FirstDefaultValues);
    if(dfltRowL_ifNegativeThanETLold>=preN2_){
        for(int i=1; i<=preN2_; i++){
            CurrentValue=DefaultRow[i-1];
            y.push_back(CurrentValue);
        }
    }else{//if >0 && < preN2_ for cycle wi arbf S auto
        for(int i=1; i<=dfltRowL_ifNegativeThanETLold; i++){
            CurrentValue=DefaultRow[i-1];
            y.push_back(CurrentValue);
        }
        CurrentValue=DefaultRandomValue;
        for(int i=dfltRowL_ifNegativeThanETLold+1; i<=preN2_; i++){
            y.push_back(CurrentValue);
        }
    }
    if(ForOwnN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurrentValue=x[i-1];
            y.push_back(CurrentValue);
        }
    }
    if(postN1>0){
        if(dfltRowL_ifNegativeThanETLold>=postN2_){
            for(int i=postN1; i<=postN2_; i++){
                CurrentValue=DefaultRow[i-1];
                y.push_back(CurrentValue);
            }
        }else if(dfltRowL_ifNegativeThanETLold>=postN1&& dfltRowL_ifNegativeThanETLold<=postN2_){
            for(int i=postN1; i<=dfltRowL_ifNegativeThanETLold; i++){
                CurrentValue=DefaultRow[i-1];
                y.push_back(CurrentValue);
            }
            CurrentValue=DefaultRandomValue;
            for(int i=dfltRowL_ifNegativeThanETLold+1; i<=postN2_; i++){
                y.push_back(CurrentValue);
            }
        }else{//dfltRowL_ifNegativeThanETLold<postN1
            CurrentValue=DefaultRandomValue;
            for(int i=postN1; i<=postN2_; i++){
                y.push_back(CurrentValue);
            }
        }
    }
    return y;
}

template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
    std::vector<T>dfltRow;
    int LDfltMax=Lold+Lreq;
    if(whatFromN>0)LDfltMax+=whatFromN;
    if(FirstDefaultValues>0)LDfltMax+=FirstDefaultValues;
    for(int i=1; i<=LDfltMax; i++) dfltRow.push_back(DefaultValue);
    //std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T*DefaultRow, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, int dfltRowL_ifNegativeThanETLold=-1){
    return           Array1DGetSubArray_byLs_PreMark_v1(  x,     Lold, dfltRow.data(),   Lreq,       whatFromN,       FirstDefaultValues=0, dfltRow.size());
}

template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
    T DefaultRandomValue;
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0)
    return Array1DGetSubArray_byLs_PreMark_v1(                                 x,     Lold, DefaultRandomValue, Lreq,       whatFromN,       FirstDefaultValues);
    //also possible:
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T*DefaultRow, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, int dfltRowL_ifNegativeThanETLold=-1){
    //return                                Array1DGetSubArray_byLs_PreMark_v1(x,       Lold,    NULL,          Lreq,          whatFromN,      FirstDefaultValues,      0);
}






template <typename T>void Array1DSetSize(T*&x, int QOld, int QNew,  T*DfltValExt=NULL, int PreserveVals=true){
    T*y=NULL;
    T DefaultVal;
    if(DfltValExt!=NULL){
        DefaultVal=(*(DfltValExt));
    }
    int mn= QOld <= QNew ? QOld : QNew;
    if(x!=NULL && QOld!=QNew){
        y=new T[QNew];
        if(PreserveVals){
            for(int i=1; i<=mn; i++){
                y[i-1]=x[i-1];
            }
            for(int i=mn+1; i<=QNew; i++){
                y[i-1]=DefaultVal;
            }
        }
        delete[]x;
        x=y;
    }
}

template <typename T>void Array1DSetSize(std::vector<T>&x, int QNew,  T*DfltValExt=NULL, int PreserveVals=true){
    T*y=NULL;
    T DefaultVal;
    int QOld=x.size();
    if(DfltValExt!=NULL){
        DefaultVal=(*(DfltValExt));
    }
    int mn= QOld <= QNew ? QOld : QNew;
    if(x!=NULL && QOld!=QNew){
        y=new T[QNew];
        if(PreserveVals){
            for(int i=1; i<=mn; i++){
                y[i-1]=x[i-1];
            }
            for(int i=mn+1; i<=QNew; i++){
                y[i-1]=DefaultVal;
            }
        }
        x.clear();
        for(int i=1; i<=QNew; i++){
            x.push_back(y[i-1]);
        }
        delete[]y;
        y=NULL;
    }
}

template <typename T>void Array1DSetSize_v1(T*&x, int LOld, int LNew, T*dfltRow, int dfltRowLen_ifNegativeETLOld){
    std::vector<T>rowTmp=Array1DGetSubArray_byLs_PreMark_v1(x, LOld, dfltRow, LNew, 1, 0, dfltRowLen_ifNegativeETLOld);
    T val;
    if(x!=NULL){
        delete[]x;
        x=NULL;
    }
    if(LNew>0){
        x=new T[LNew];
        for(int i=1; i<=LNew; i++){
            val=rowTmp[i-1];
            x[i-1]=val;
            //x[i-1]=rowTmp[i-1];
        }
    }
}
template <typename T>void Array1DSetSize_v1(T*&x, int LOld, int LNew, T dfltVal){
    //std::vector<T>rowTmp=Array1DGetSubArray_byLs_PreMark_v1(x, LOld, dfltVal, LNew, 1, 0);
    std::vector<T>rowTmp;
    for(int i=1; i<=LNew; i++)rowTmp.push_back(dfltVal);
    Array1DSetSize_v1(x, LOld, LNew, rowTmp.data(), rowTmp.size());
}
template <typename T>void Array1DSetSize_v1(T*&x, int LOld, int LNew){
    T DfltRndmVal;
    Array1DSetSize_v1(x, LOld, LNew, DfltRndmVal);
}

template <typename T>void Array1DReSize(T*&x, int&Q, int dQ, T*DfltVal=NULL, int PreserveVals=true){
    int QOld=Q;
    Q+=dQ;
    Array1DSetSize(x, QOld, Q, DfltVal, PreserveVals);
}

template <typename T>void Array1DReSize(std::vector<T>&x, int dQ, T*DfltVal=NULL, int PreserveVals=true){
    int Q=x.size();
    int QOld=Q;
    Q+=dQ;
    Array1DSetSize(x, QOld, Q, DfltVal, PreserveVals);
}

template <typename T>void Array1DAddElement(T*&x, int&Q, T z){//new considers vrn x=NULL
    T*y=NULL;
    T buf;
    if(x==NULL) Q=0;
    y=new T[Q+1];
    if(x!=NULL){
        for(int i=1; i<=Q; i++){
            //y[i-1]=x[i-1];
            buf=x[i-1];
            y[i-1]=buf;
        }
    }
    y[Q+1-1]=z;
    if(x!=NULL){
        delete[]x;
    }
    x=y;
    Q++;
}
template <typename T>void Array1DAddElement(std::vector<T>&x, T z){
    x.push_back(z);
}


template <typename T>void Array1DInsElementToN(T*&x, int&Q, int N, T z, TValsShowHide*vsh=NULL/*, int PreserveVals=true*/){
    T*y;
   // int OldN, NewN;
    std::string msg="VectorInsElementToN starts working";
    writeln(vsh,msg);//"VectorInsElementToN starts working");
    if(N<1) N=Q+N;//N=CalcElementNIfNegativeOf(int N, int Q);
    if(N>=1 && N<=Q){
        msg="N is within range of arrays size";
        writeln(vsh,msg);//"N is within range of arrays size");
        y=new T[Q+1];
       // if(PreserveVals){
        for(int i=1; i<=Q+1; i++){
            writeln(vsh," i="+IntToStr(i)+" N="+IntToStr(N)+" Q="+IntToStr(Q));
            if(i<N){
                //oldN=i;
                //newN=i;
                y[i-1]=x[i-1];
                writeln(vsh,IntToStr(i)+" -> "+IntToStr(i));
            } else if(i>N){
                //oldN=i;
                //newN=i-1;
                y[i-1]=x[i-1-1];
                writeln(vsh,IntToStr(i)+" -> "+IntToStr(i-1));
            }else{
                writeln(vsh,IntToStr(i)+" =N! ");
            }
        }
        y[N-1]=z;
        delete[]x;
        x=y;
        Q++;
    }
    msg="VectorInsElementToN finishes working";
    writeln(vsh,msg);//"VectorInsElementToN finishes working");
}

template <typename T>void Array1DInsElementToN(std::vector<T>&x, int N, T z){
    x.insert(x.begin()+N-1, z);
}

template <typename T>void Array1DDelElementFromN(T*&x, int&Q, int N){
    T*y=NULL;
    if(N<1) N=Q-N;
    if(N>=1 && N<=Q){
        y=new T[Q-1];
        for(int i=1; i<=Q; i++){
            if(i<N)y[i-1]=x[i-1];
            else if(i>N) y[i-1-1]=x[i-1];
        }
        delete[]x;
        x=y;
        Q--;
    }
}

template <typename T>void Array1DDelElementFromN(std::vector<T>&x, int N){
    int Q=x.size();
    if(N>=1 && N<=Q){
        x.erase(x.begin()+N-1);
    }
}

//
template <typename T>void Array1DSwapElements(T*&x, int Q, int N1, int N2){
    T buf;
    if(N1<1) N1=Q+N1; //if(N1<1) N1=Q+N1;//N=CalcElementNIfNegativeOf(int N1, int Q);
    if(N2<1) N2=Q+N2; //if(N2<1) N2=Q+N2;//N=CalcElementNIfNegativeOf(int N2, int Q);
    if(N1>=1 && N1<=Q && N2>=1 && N2<=Q){
        buf=x[N1-1];
        x[N1-1]=x[N2-1];
        x[N2-1]=buf;
    }
}
template <typename T>void Array1DSwapElements(std::vector<T>&x, int N1, int N2){
    T buf;
    int Q=x.size();
    if(N1<1) N1=Q+N1; //if(N1<1) N1=Q+N1;//N=CalcElementNIfNegativeOf(int N1, int Q);
    if(N2<1) N2=Q+N2; //if(N2<1) N2=Q+N2;//N=CalcElementNIfNegativeOf(int N2, int Q);
    if(N1>=1 && N1<=Q && N2>=1 && N2<=Q){
        buf=x[N1-1];
        x[N1-1]=x[N2-1];
        x[N2-1]=buf;
    }
}
template <typename T>void Array1DReverse(T*&x, int Q){
    int N, N1, N2;
    if(Q%2==0){
        N=Q/2;
    }else{
        N=(Q-1)/2;
    }
    for(int i=1; i<=N; i++){
        N1=i;
        N2=Q-i+1;
        Array1DSwapElements(x, Q, N1, N2);
    }
}

template <typename T>void Array1DReverse(std::vector<T>&x){
    int N, N1, N2;
    int Q=x.size();
    if(Q%2==0){
        N=Q/2;
    }else{
        N=(Q-1)/2;
    }
    for(int i=1; i<=N; i++){
        N1=i;
        N2=Q-i+1;
        Array1DSwapElements(x, N1, N2);
    }
}

template <typename T> std::vector<int>Array1DSeek(T*data, T val, int curL, bool(*Equals)(const T& x1, const T& x2, int params)=EqualSimple, int FromN=1, int ToN=0){
    std::vector<int> Ns;
    int Q=curL;
    if(Q>0){
        if(ToN<1){
            ToN=Q;
            if(FromN>ToN){
                FromN=ToN;
            }
            if(FromN<1){
                FromN=1;
            }
            for(int i=FromN; i<=ToN; i++){
                 //if(data[i-1]==val){
                 if(Equals(data[i-1],val)){
                    Ns.push_back(i);
                }
            }
        }
    }
    return Ns;
}//fn
template <typename T> std::vector<int>Array1DSeek(const std::vector<T>&data, T val, bool(*Equals)(const T& x1, const T& x2, int params)=EqualSimple, int FromN=1, int ToN=0){
    std::vector<int> Ns;
    int curL=data.size();
    int Q=curL;
    if(Q>0){
        if(ToN<1){
            ToN=Q;
            if(FromN>ToN){
                FromN=ToN;
            }
            if(FromN<1){
                FromN=1;
            }
            for(int i=FromN; i<=ToN; i++){
                 //if(data[i-1]==val){
                 if(Equals(data[i-1],val)){
                    Ns.push_back(i);
                }
            }
        }
    }
    return Ns;
}//fn
template <typename T> std::vector<int>Array1DSeekValSimply(T*data, T val, int curL, int FromN=1, int ToN=0, int param=0){
    std::vector<int> Ns;
    int Q=curL;
    if(ToN==0 or ToN>Q) ToN=Q;
    if(FromN<1){
        //FromN= CalcElementNIfNegativeOf(FromN, curL);
        FromN=Q+FromN+1;
    }
    //if(FromN<=ToN){
    if(FromN<=ToN && FromN>=1){
        for(int i=FromN; i<=ToN; i++){
            if(data[i-1]==val){
                Ns.push_back(i);
            }
        }
    }
    //else
    //{
    //    for(int i=FromN; i>=ToN; i--){
    //        if(data[i-1]==val){
    //            Ns.push_back(i);
    //        }
    //    }
    //}
    return Ns;
}//fn
template <typename T> std::vector<int>Array1DSeekValSimply(std::vector<T>data, T val,  int FromN=1, int ToN=0, int param=0){
    std::vector<int> Ns;
    int Q=data.size();
    if(ToN==0 or ToN>Q) ToN=Q;
    if(FromN<=ToN){
        for(int i=FromN; i<=ToN; i++){
            if(data[i-1]==val){
                Ns.push_back(i);
            }
        }
    }else{
        for(int i=FromN; i>=ToN; i--){
            if(data[i-1]==val){
                Ns.push_back(i);
            }
        }
    }
    return Ns;
}//fn
template <typename T> bool Array1DSuccIsAtPos(T*data, T*succ, int L, int PosN, int succL, bool(*Equals)(const T& x1, const T& x2, int param)=EqualSimple, TValsShowHide*vsh=NULL){
    bool verdict;
    int ChkN;
    writeln(vsh,"SuccIsAtPos starts working");
    writeln(vsh,"Search: in Length: "+IntToStr(L)+" at PosN="+IntToStr(PosN)+" Length to seek: "+IntToStr(succL));
    verdict=(PosN+succL-1<=L); //check if it can contain so long part
    if(verdict) writeln(vsh,"check passed/ It can contain so long part");
    else  writeln(vsh,"check done/ It can NOT contain so long part");
    if(verdict){
        for(int i=1; i<=succL; i++){
            ChkN=PosN+i-1;
            //if(!(succ[i-1]==data[ChkN-1])){
            //if(Equals(succ[i-1], data[ChkN-1], 0)==false){
            //    verdict=false;
            //}
            if(Equals(succ[i-1], data[ChkN-1], 0)==false){
                verdict=false;
            }
        }
    }
    writeln(vsh,"SuccIsAtPos finishes working");
    return verdict;
}
template <typename T> bool Array1DSuccIsAtPos(const std::vector<T>&data, const std::vector<T>&succ, int PosN, bool(*Equals)(const T& x1, const T& x2, int param)=EqualSimple, TValsShowHide*vsh=NULL){
    int L=data.size();
    int succL=succ.size();
    bool verdict;
    int ChkN;
    writeln(vsh,"SuccIsAtPos starts working");
    writeln(vsh,"Search: in Length: "+IntToStr(L)+" at PosN="+IntToStr(PosN)+" Length to seek: "+IntToStr(succL));
    verdict=(PosN+succL-1<=L); //check if it can contain so long part
    if(verdict) writeln(vsh,"check passed/ It can contain so long part");
    else  writeln(vsh,"check done/ It can NOT contain so long part");
    if(verdict){
        for(int i=1; i<=succL; i++){
            ChkN=PosN+i-1;
            //if(!(succ[i-1]==data[ChkN-1])){
            //if(Equals(succ[i-1], data[ChkN-1], 0)==false){
            //    verdict=false;
            //}
            if(Equals(succ[i-1], data[ChkN-1], 0)==false){
                verdict=false;
            }
        }
    }
    writeln(vsh,"SuccIsAtPos finishes working");
    return verdict;
}
template <typename T> bool Array1DSuccIsAtPosSimply(T*data, T*succ, int L, int succL, int PosN, int param=0, TValsShowHide*vsh=NULL){
    bool verdict=true;
    int j;
    for(int i=1; i<=succL; i++){
        j=PosN+i-1;
        if(data[j-1]!=succ[i-1]){
            verdict=false;
        }
    }
    return verdict;
}
//new fn:
template <typename T> bool Array1DSuccIsAtPosSimply_v1(T*where, T*what, int whereL, int whatL, int posN, bool Reversed=false, int param=0, TValsShowHide*vsh=NULL){
    bool verdict=true;
    int whereCurN, whatCurN;
    if(!Reversed){
        if((posN+whatL-1)<=whereL){
            for(int i=1; i<=whatL; i++){
                whatCurN=i;
                whereCurN=posN+i-1;
                if(where[whereCurN-1]!=what[whatCurN-1]){
                    verdict=false;
                }
            }
        }
    }else{//Reversed
        if((posN-whatL+1)>=1){
            for(int i=1; i<=whatL; i++){
                whatCurN=i;
                whereCurN=posN-i+1;
                if(where[whereCurN-1]!=what[whatCurN-1]){
                    verdict=false;
                }
            }
        }
    }
    return verdict;
}
template <typename T> bool Array1DSuccIsAtPosSimply(std::vector<T>data, std::vector<T>succ, int PosN, int param=0, TValsShowHide*vsh=NULL){
    bool verdict=true;
    int j, L=data.size(), succL=succ.size();
    for(int i=1; i<=succL; i++){
        j=PosN+i-1;
        if(data[j-1]!=succ[i-1]){
            verdict=false;
        }
    }
    return verdict;
}
template <typename T> std::vector<int>Array1DSeekSubArraySimply(T*where, T*what, int whereL, int whatL, int FromN=1, int ToN=0, int param=0, TValsShowHide*vsh=NULL){
    bool found;
    std::vector<int>Ns;
    if(FromN<0){
        FromN=whereL+FromN+1;
    }
    if(ToN<0){
        ToN=whereL+ToN+1;
    }else if(ToN==0){
        ToN=whereL;
    }
    if(abs(ToN-FromN)+1>=whatL){

    }else{

    }

    if(FromN>=1 && FromN<=whereL && ToN>=1 && ToN<=whereL && where!=NULL && what!=NULL && abs(ToN-FromN)+1>=whatL){
        if(FromN<=ToN){
            //if(FromN+whatL-1<=ToN){
                //for(int N=FromN; N<=ToN-whatL+1; N++){
                for(int N=FromN; N<=ToN; N++){
                    // bool Array1DSuccIsAtPosSimply(T*data, T*succ, int L, int succL, int PosN, int param=0, TValsShowHide*vsh=NULL)
                    found = Array1DSuccIsAtPosSimply(where, what, whereL, whatL, N, param, vsh);
                    if(found){
                        Ns.push_back(N);
                    }
                }
            //}
        }else{
            //for(int N=FromN; N>=ToN+whatL-1; N--){
            for(int N=FromN; N>=ToN; N--){
                // bool Array1DSuccIsAtPosSimply(T*data, T*succ, int L, int succL, int PosN, int param=0, TValsShowHide*vsh=NULL)
                found = Array1DSuccIsAtPosSimply(where, what, whereL, whatL, N, param, vsh);
                if(found){
                    Ns.push_back(N);
                }
            }
        }
    }
    return Ns;
}

template <typename T> std::vector<int>Array1DSeek(T*data, T*succ, int succL, int curL, bool (*Equals)(const T& x1, const T& x2, int params)=EqualSimple, int FromN=1, int ToN=0, TValsShowHide*vsh=NULL){
    std::vector<int> Ns;
    int Q=succL-curL+1;
    TValsShowHide vsh1;
    if(vsh!=NULL)vsh1=*vsh;
    vsh1.EnableWriting();
    writeln(&vsh1, "Seek(1D in 1D) starts working");
    if(Q>0){
        if(ToN<1){
            ToN=Q;
        }
       if(FromN>ToN){
           FromN=ToN;
       }
       if(FromN<1){
           FromN=1;
       }
       writeln(&vsh1,"Length to seek in: "+IntToStr(Q)+" Length to seek: "+IntToStr(succL));
       for(int i=FromN; i<=ToN; i++){
           writeln(&vsh1,"PosNn: "+IntToStr(i)+"checking... ");
           if(Array1DSuccIsAtPos(data, succ, curL, i, succL, Equals, &vsh1)){
               Ns.push_back(i);
               writeln(&vsh1,"Found!");
           }else  writeln(&vsh1,"NOT found");
        }
    }
    writeln(&vsh1, "Seek(1D in 1D) finishes working");
    return Ns;
}

template<typename T>void Array1DConcatRow(T*&X1, int&L1, T*X2, int L2, T DfltValParam, int Lreq=0, int whatFromN=1, int QDefaultValsBefore=0){
    std::vector<T>X2fact=Array1DGetSubArray_byLs_PreMark(X2, L2, Lreq, whatFromN, QDefaultValsBefore, &DfltValParam);
    T val;
    int L2fact=X2fact.size();
    for(int i=1; i<=L2fact; i++){
        val=X2fact[i-1];
        Array1DAddElement(X1, L1, val);
    }
}
template<typename T>void Array1DConcatRow(T*&X1, int&L1, T*X2, int L2, T*DfltValParam=NULL, int Lreq=0, int whatFromN=1, int QDefaultValsBefore=0){
    std::vector<T>X2fact=Array1DGetSubArray_byLs_PreMark(X2, L2, Lreq, whatFromN, QDefaultValsBefore, DfltValParam);
    T val;
    int L2fact=X2fact.size();
    for(int i=1; i<=L2fact; i++){
        val=X2fact[i-1];
        Array1DAddElement(X1, L1, val);
    }
}


int Array2DSizeBasedOn1D_PosByCoords(int ExtRowN, int IneRowN, int QExtRows, int*Ls);
int Array2DSizeBasedOn1D_PosByCoords(int ExtRowN, int IneRowN, std::vector<int>Ls);
void Array2DSizeBasedOn1D_CoordsByPos(int PosN, std::vector<int>Ls, int&ExtRowN, int&IneRowN);
int Array2DSizeBasedOn1D_ExtRowNByPos(int PosN, std::vector<int>Ls);
int Array2DSizeBasedOn1D_IneRowNByPos(int PosN, std::vector<int>Ls);
int Array2DSizeBasedOn1D_ExtRowNByPos(int PosN, int QExtRows, int*Ls);
int Array2DSizeBasedOn1D_IneRowNByPos(int PosN, int QExtRows, int*Ls);

//== wa 1D arrays === wi 2D size =======================================================================================================================

class Int2DVectorOfSizeOrCoords{
public:
    int d1, d2;
    Int2DVectorOfSizeOrCoords(int d1=0, int d2=0);

};

class TDataShiftParams{
  private:
    void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        int LreqGiven=this->QReq, whatFromN=this->FromN, QDefaultValuesBefore=this->QDfltBefore;
        int LownMax;//, LreqGiven;
        if(whatFromN<0){
            whatFromN=Lini+whatFromN+1;
        }
        //DefaultValuesBefore
        if(QDefaultValuesBefore>0){
            preN1_=1;
            if(LreqGiven <= 1 || LreqGiven >= QDefaultValuesBefore){
                preN2_=QDefaultValuesBefore;
            }else{
                preN2_=LreqGiven;
            }
        }else{
            preN1_=0;
            preN2_=0;
        }
        //Own values
        if(whatFromN <= Lini && (LreqGiven <= 1 || (LreqGiven >= 1 && LreqGiven >= QDefaultValuesBefore))) {
            ownN1_=whatFromN;
            //ForOwnN1_ = preN2_+ownN1_;
            ForOwnN1_=preN2_+1;
            //ForOwnN2 wi def'd af
        }else{
            ownN1_=0;
            ownN2=0;
            ForOwnN1_=0;
            ForOwnN2=0;//tgo S ablb def'd nu
        }
        //Lown(Max), et, if D ns'def'd, ownN2 et ForOwnN2
        if(ownN1_>=1){
            LownMax=Lini-whatFromN+1;
            if(LreqGiven <= 1 || LreqGiven >= QDefaultValuesBefore + LownMax){//unlimited
                ownN2=Lini;
                ForOwnN2 = ForOwnN1_ + LownMax - 1;//corr'd
            }else{//limited
                ForOwnN2=LreqGiven;
                ownN2=ownN1_+(ForOwnN2-ForOwnN1_+1)-1;//vikts! fml qvi'dd!
            }
        }else{
            LownMax=0;
        }
        //LreqCalcd
        //if(LreqGiven<=0){
        //    LreqCalcd=QDefaultValuesBefore+LownMax;//LownMax==0 if whatFromN>Lini
        //}else if(LreqGiven>=)
        //post
        if(ForOwnN2>0 && ForOwnN2<LreqGiven){
            postN1=ForOwnN2+1;
            postN2_=LreqGiven;
        }else{
            postN1=0;
            postN2_=0;
        }
        //LreqCalcd
        if(LreqGiven>0){
            LreqCalcd=LreqGiven;
        }else{
             LreqCalcd=QDefaultValuesBefore+LownMax;//LownMax==0 if whatFromN>Lini
        }
    }//fn
  public:
    int FromN, QReq, QDfltBefore;
    TDataShiftParams(int FromN=1, QReq=0, QDfltBefore=0){
        this->FromN=FromN;
        this->QReq=QReq;
        this->QDfltBefore=QDfltBefore;
    }
    int CalcFromN(int QGiven){
        int y=FromN;
        y=FromN+QGiven+1;//ob FromN<0
        return y;
    }

    //int CalcQFactAll(int QGiven){
    //    int QFactAll=0;
    //    int FromN=this->CalcFromN(QGiven);
    //    if(QReq==0){
    //        QFactAll=QDfltBefore+QGiven-FromN+1;
    //    }else{
    //        QFactAll=QReq;
    //    }
    //    return QFactAll;
    //}

    int GetQAll(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return LreqCalcd;
    }
    int GetQPre(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        int QPre=0;
        if(preN2_>0){
            QPre=preN2_-preN1_+1;
        }
        return QPre;
    }
    int GetPreN2(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return preN2_;
    }
    int GetOwnN1Own(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return ownN1_;
    }
    int GetOwnN1InRow(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return ForOwnN1_;
    }
    int GetOwnN2Own(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return ownN2;
    }
    int GetOwnN2InRow(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return ForOwnN2;
    }
    int GetQOwn(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        int QOwn=0;
        if(preN2_>0){
            QOwn=ownN2-ownN1_+1;
        }
        return QOwn;
    }
    int GetPostN1(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return postN1;
    }
    int GetPostN2(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        return postN2_;
    }
    int GetQPost(int Lini){
        //int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini
        int LreqCalcd,  preN1_,  preN2_,  ownN1_,  ownN2, ForOwnN1_,  ForOwnN2,  postN1,  postN2_;
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini){
        this->Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini);
        int QPost=0;
        if(postN2_>0){
            QPost=postN2_-postN1+1;
        }
        return QPost;
    }

    QString ToString(QString delim="; "){
        QString sc, sn, ss;
        ss="";
        //ss="DataShiftParams: ";
        sc="FromN=";
        sn.setNum(this->FromN);
        ss==ss+sc;
        ss=ss+sn;
        ss=ss+delim;
        //
        sc="QReq=";
        sn.setNum(this->QReq);
        ss==ss+sc;
        ss=ss+sn;
        ss=ss+delim;
        //
        sc="QDflt=";
        sn.setNum(this->QDfltBefore);
        ss==ss+sc;
        ss=ss+sn;
        ss=ss+delim;
        //
        return ss;
    }
};

class Array2DSize
{
    int*Ls;
    int QExtRows, IneRowsLength;
public:
    Array2DSize();
    Array2DSize(const Array2DSize&obj);
    Array2DSize(int QExtRows, int  IneRowsLength, bool isNotVaria=true);
    Array2DSize(int QExtRows, int*Ls);//, int isNotVariaAndSetByMin1Max2=1);
    Array2DSize operator =(const Array2DSize&obj);
    ~Array2DSize();
    void Assign(const Array2DSize&obj);
    void Construct();
    void SetNull();
    void SetOne(bool isVaria=false);
    bool ExtRowNBelongsTo(int extRowN)const;
    bool PosBelongsTo(int extRowN, int ineRowN);
    void Set(int QExtRows, int IneRowsLength, bool preserveType=false);
    void Set(int QExtRows,int*Ls);
    void Set1ExtRowVaria(int L);
    void SetVaria(int QExtRows, int IneRowsLength);
    void ConvertToRectIfAllLengthesAreEqual();
    //void Add(int L, int ifConstAndNotEqual_Ignore0AddExisting1SetAll2=2);
    //void Ins(int N, int L);
    void AddExt(int L=0);
    void InsExt(int N=0, int L=0);
    void DelExt(int N);
    void DelIneRow();
    void AddOrInsIneRow();
    //void AddOrInsTo(int L=0, int N_0ToAllPreserveType_GTT0AndMakeVaria=0);
    //void DelFrom(int L, int N_0ToAllPreserveType_GTT0AndMakeVaria=0);
    void AddOrInsTo(int N, int L);
    void DelFrom(int N, int L);
    int GetQExtRows() const;
    bool GetIfIsVariaLength()const;
    bool isVariaLength();
    // bool isRectangularEvenByStr() const;//wa isRectangular, mut'b by refactor ma mab co err

    int GetLength(int N=0) const;
    int GetMinLength()const;
    int GetMaxLength()const;
    void SwapExtRows(int N1, int N2);
    void Reverse();
    void SetQExtRows(int N);
    void SetIneRowsLength(int L_Minus1MinMinus2Max=-1, bool preserveTypeIfVaria=false);
    //void SetLength(int L, int N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria=0);
    void SetLength(int L, int N=0);
    QString GetAsQString(QString delim=", ") const;
    std::string GetAsStdString(std::string delim=", ") const;
    void ShowToConsole() const;
    bool isSame(const Array2DSize&obj) const;
    int GetIneRowsLength(bool EvenIfVarButAllEqual=false) const;
    void Transpose();
    bool IsForTranspose() const;
    int LengthFullOfIneRowN(int N) const;//from start to 1st stop
    int GetPositionByCoordsIfRealizedAs1D(int ExtRowN, int IneRowN) const;
    void GetCoordsByPositionIfRealizedAs1D(int PosN, int&ExtRowN, int&IneRowN);
    int GetExtRowNByPositionIfRealizedAs1D(int PosN);
    int GetIneRowNByPositionIfRealizedAs1D(int PosN);
    std::vector<int>GetLengthes()const;
    int GetQElements()const;
    bool isRectangularInFact()const;
    bool isRectangularEvenByStr()const;
    Array2DSize GetSubSuccessionOfExtRows(int FromN=1, int QReq=0, int QDfltBefore=0, int ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2=2)const;
};


Array2DSize Array2DSize_GetSubSuccessionOfExtRows(const Array2DSize& size1, int FromN, int QReq, int QDfltBefore, int ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2);
void Array2DSize_ConcatAdding(const Array2DSize& size1, const Array2DSize& size2, Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ=0, int FromN=1, int QReq=0, int QDfltBefore=0, bool SetRect=true);
void Array2DSize_ConcatStretching(const Array2DSize& size1, const Array2DSize& size2,  Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ=0, int FromN=1, int QDfltBefore=0, bool Stretch1ToMax=true, bool SetRect=true);



//=== wa 2D size === wi some Arr Fns ========================================================================

template<typename T> Array2DSize GetSizeOf2DVector(std::vector<std::vector<T>>X, bool VarIfAllEqual=false){
    Array2DSize size;
    int Q, L, Lcur;
    int *Ls=NULL;
    bool equal=true;
    Q=X.size();
    if(Q==0){
        L=0;
        size.Set(Q, L);
    }else{
        L=X[1-1].size();
        Ls=new int[Q];
        for(int i=1; i<=Q; i++){
            Lcur=X[i-1].size();
            Ls[i-1]=Lcur;
            //Ls[i-1]=X[i-1].size();
            if(Ls[i-1]!=L) equal=false;
        }
     if(equal && !VarIfAllEqual){
            size.Set(Q, L);
        }else{
            size.Set(Q,Ls);
        }
        delete[]Ls;
    }
    return size;
}
template<typename T> int GetMinLengthOfVector2DExtRows(std::vector<std::vector<T>>X){
    int Q=X.size();
    int L, mn, mx;
    for(int i=1; i<=Q; i++){
        L=X[i-1].size();
        if(i==1 || (i>1 && L<mn)) mn=L;
        if(i==1 || (i>1 && L>mx)) mx=L;
    }
    return mn;
}
template<typename T> int GetMaxLengthOfVector2DExtRows(std::vector<std::vector<T>>X){
    int Q=X.size();
    int L, mn, mx;
    for(int i=1; i<=Q; i++){
        L=X[i-1].size();
        if(i==1 || (i>1 && L<mn)) mn=L;
        if(i==1 || (i>1 && L>mx)) mx=L;
    }
    return mx;
}
template<typename T> int GetLengthFullOfIneRowOfVector2D(std::vector<std::vector<T>>X, int N){
    int Q=X.size(), Lmax=GetMaxLengthOfVector2DExtRows(X), Lmin=GetMinLengthOfVector2DExtRows(X), Lcur, RowL=0;
    if(Q>0){
        for(int i=1; i<=Q; i++){
            Lcur=X[i-1].size();
            if(Lcur<=N){
                RowL++;
            }
        }
    }
    return RowL;
}
template<typename T> bool Vector2DIsForTranspose(std::vector<std::vector<T>>X) {
    int Q=X.size(), Lmax=GetMaxLengthOfVector2DExtRows(X), Lmin=GetMinLengthOfVector2DExtRows(X);
    int L1, L2;
    bool b=true;
    if(Q>0){
        L1=GetLengthFullOfIneRowOfVector2D(X, 1);
        for(int j=2; j<=Lmax; j++){
            L2=GetLengthFullOfIneRowOfVector2D(X, j);
            if(L2>L1){
                b=false;
            }
            L1=L2;
        }
    }
    return b;
}

//=== wa some Arr Fns === wi 2D arr ========================================================================

template<typename T> void Array2DSetSize_DfltNeeded(T**&X, const Array2DSize&size1, const Array2DSize&size2, T DfltValParam){
    int L1, L2, minOfL, maxOfL, Q1=size1.GetQExtRows(), Q2=size2.GetQExtRows(), Qmin= Q1<=Q2 ? Q1 : Q2;
    T**Y=NULL;
    if(Q2==0){
        if(X!=NULL){
            for(int i=1; i<=Q1; i++){
                delete[]X;
            }
         X=NULL;
        }
    }else{
        Y=new T*[Q2];
        for(int i=1; i<=Q2; i++){
            L2=size2.GetLength(i);
            Y[i-1]=new T[L2];
        }
        if(X!=NULL){
            for(int i=1; i<=Qmin; i++){
                L1=size1.GetLength(i);
                L2=size2.GetLength(i);
                minOfL = L1<=L2 ? L1 : L2;
                if(L1!=0 && L2!=0){
                    for(int j=1; j<=minOfL; j++){
                        Y[i-1][j-1]=X[i-1][j-1];
                    }
                    for(int j=minOfL+1; j<=L2; j++){
                        Y[i-1][j-1]=DfltValParam;
                    }
                }
                for(int i=1; i<=Q1; i++){
                    delete[]X;
                }
                X=NULL;
            }
        }else{
            for(int i=1; i<=Qmin; i++){
                L2=size2.GetLength(i);
                for(int j=1; j<=L2; j++){
                    Y[i-1][j-1]=DfltValParam;
                }
            }
        }
        for(int i=Qmin+1; i<=Q2; i++){
            L2=size2.GetLength(i);
            for(int j=1; j<=L2; j++){
                Y[i-1][j-1]=DfltValParam;
            }
        }
        //
        X=Y;
        //size1=size2;
    }
}

template<typename T> void Array2DSetSize(T**&X, Array2DSize&size1, const Array2DSize&size2, T*DfltValParam=NULL, bool PreserveVals=true){//16
    T**Y=NULL;
    //T DefaultVal=GetDefaultVal(DfltValParam);
    T DefaultVal;
    int Q1=size1.GetQExtRows(), Q2=size2.GetQExtRows(),  minL, L1, L2, minQ=Q1<=Q2?Q1:Q2;
    if(DfltValParam!=NULL){
        DefaultVal=(*(DfltValParam));
    }
    if(size1.isSame(size2)==false){
        //1 set size
        Y=new T*[Q2];
        for(int i=1; i<=Q2; i++){
            L2=size2.GetLength(i);
            Y[i-1]=new T[L2];
        }
        //2 assign, preserving vals
        if(X!=NULL && PreserveVals){
            for(int i=1; i<=minQ; i++){
                L1=size1.GetLength(i);
                L2=size2.GetLength(i);//hin wa size1 et err - acc viol
                minL=L1<=L2?L1:L2;
                for(int j=1; j<=minL; j++){
                    Y[i-1][j-1]=X[i-1][j-1];
                }
                for(int j=minL+1; j<=L2; j++){
                    Y[i-1][j-1]=DefaultVal;
                }
                //if(minL==L1){
                //    for(int j=minL+1; j<=L2; j++){
                //        Y[i-1][j-1]=X[i-1][j-1];
                //    }
                //}else{
                //    for(int j=minL+1; j<=L2; j++){
                //        Y[i-1][j-1]=DefaultVal;
                //    }
                //}
            }
            for(int i=minQ+1; i<=Q2; i++){
                 for(int j=1; j<=size2.GetLength(i); j++){
                     Y[i-1][j-1]=DefaultVal;
                }
            }
            //if(minQ==Q1){
            //    for(int i=minQ+1; i<=Q2; i++){
            //        for(int j=1; j<=size2.GetLength(i); j++){
            //             Y[i-1][j-1]=X[i-1][j-1];
            //        }
            //     }
            //}else{
            //    for(int i=minQ+1; i<=Q2; i++){
            //         for(int j=1; j<=size2.GetLength(i); j++){
            //             Y[i-1][j-1]=DefaultVal;
            //        }
            //     }
            //}
        }else if(DfltValParam!=NULL){
            for(int i=1; i<=Q2; i++){
                L2=size2.GetLength(i);
                for(int j=1; j<=L2; j++){
                    Y[i-1][j-1]=DefaultVal;
                }
            }
        }
        //3 del old
        if(X!=NULL){
            for(int i=1; i<=Q1; i++){
                delete[]X[i-1];
            }
            delete[]X;
        }
        //4 set new
        X=Y;
        size1=size2;
    }
}
template<typename T> void Array2DSetSize(T**&X, const Array2DSize&size1, int Q, int*Ls, T*DfltValParam=NULL, bool PreserveVals=true){//16
    Array2DSize size2;
    size2.Set(Q, Ls);
    Array2DSetSize(X, size1, size2, DfltValParam, PreserveVals);
}
template<typename T> void Array2DSetSize(T**&X, Array2DSize&size1, int Q, int IneRowslength, T*DfltValParam=NULL, bool PreserveVals=true){//16
    Array2DSize size2;
    size2.Set(Q, IneRowslength);
    //template<typename T> void Array2DSetSize(T**&X, Array2DSize&size1, const Array2DSize&size2, T*DfltValParam=NULL, bool PreserveVals=true){//16p
    Array2DSetSize(                               X,              size1,                   size2,   DfltValParam,           PreserveVals);
 }
template<typename T> void Array2DSetSize(std::vector<std::vector<T>>&X, const Array2DSize&size, T*DfltValParam=NULL){//16
    int Q1=X.size(), Q2=size.GetQExtRows(), L1, L2, QMin=Q1<=Q2?Q1:Q2, Lmin;
    T DefaultVal;//=GetDefaultVal(DfltValParam);
    if(DfltValParam!=NULL)DefaultVal=(*(DfltValParam));
    Array2DSize sizeOld=GetSizeOf2DVector(X);
    X.resize(Q2);
    for(int i=1; i<=Q2; i++){
        L2=size.GetLength(i);
        X[i-1].resize(L2);
    }
    if(DfltValParam!=NULL){
        for(int i=1; i<=QMin; i++){
            L1=sizeOld.GetLength(i);
            L2=size.GetLength(i);
            Lmin=L1<=L2?L1:L2;
            for(int j=Lmin+1; j<=L2; j++){
                X[i-1][j-1]=DefaultVal;
            }
        }
        for(int i=QMin+1; i<=Q2; i++){
            L2=size.GetLength(i);
            for(int j=1; j<=L2; j++){
                X[i-1][j-1]=DefaultVal;
            }
        }
    }
}
template<typename T> void Array2DSetSize(std::vector<std::vector<T>>&X, int Q, int*Ls, T*DfltValParam=NULL){//16
     Array2DSize size;
     size.Set(Q, Ls);
     Array2DSetSize(X, size, DfltValParam);
}
template<typename T> void Array2DSetSize(std::vector<std::vector<T>>&X, int Q, int IneRowslength, T*DfltValParam=NULL){//16
     Array2DSize size;
     int QOld=X.size(), LcurOld, LcurNew;
     size.Set(Q, IneRowslength);
     Array2DSetSize(X, size, DfltValParam);
}
//set ext row
template<typename T> void Array2DSetRect(T**&X, Array2DSize&size, int QIneRows_m1_1st_m2_last_m3_min_Other_max=-4, int QExtRows=0, T*DefaultValParam=NULL, bool PreserveVals=true){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), L1=size.GetLength(1), LLast=size.GetLength(Q);
    if(QIneRows_m1_1st_m2_last_m3_min_Other_max==-1){
         QIneRows_m1_1st_m2_last_m3_min_Other_max=L1;
    }else if(QIneRows_m1_1st_m2_last_m3_min_Other_max==-2){
        QIneRows_m1_1st_m2_last_m3_min_Other_max=LLast;
   }else if(QIneRows_m1_1st_m2_last_m3_min_Other_max==-3){
        QIneRows_m1_1st_m2_last_m3_min_Other_max=Lmin;
   }else if(QIneRows_m1_1st_m2_last_m3_min_Other_max<0){
        QIneRows_m1_1st_m2_last_m3_min_Other_max=Lmax;
   }
    if(QExtRows==0){
        if(X==NULL){
            QExtRows=1;
        }else{
            QExtRows=size.GetQExtRows();
        }
        Array2DSetSize(X, size, QExtRows, QIneRows_m1_1st_m2_last_m3_min_Other_max, DefaultValParam, PreserveVals);
    }
}
template<typename T> void Array2DSetRect(std::vector<std::vector<T>>&X, int QIneRows, int QExtRows=0, T*DefaultValParam=NULL, bool PreserveVals=true){
    if(QExtRows==0){
        if(X==NULL){
            QExtRows=1;
        }else{
            QExtRows=X.size();
        }
        Array2DSetSize(X, QExtRows, QIneRows, DefaultValParam);
    }
}
template<typename T> void Array2DAssign(std::vector<std::vector<T>>&X, int L, T*data=NULL, bool QExtRowsNotIneRowLength=true, T*DefaultValParam=NULL){
    T DefaultVal, CurVal;
    std::vector<T>row;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    X.clear();
    if(L>0){
        if(QExtRowsNotIneRowLength){
            if(row!=NULL){
                for(int i=1; i<=L; i++){
                    row.clear();
                    CurVal=data[i-1];
                    row.push_back(CurVal);
                    X.push_back(row);
                }
            }else{
                for(int i=1; i<=L; i++){
                    row.clear();
                    CurVal=DefaultVal;
                    row.push_back(CurVal);
                    X.push_back(row);
                }
            }
        }else{
            if(row!=NULL){
                row.clear();
                for(int i=1; i<=L; i++){
                    CurVal=data[i-1];
                    row.push_back(CurVal);
                }
            }else{
                for(int i=1; i<=L; i++){
                    CurVal=DefaultVal;
                    row.push_back(CurVal);
                }
            }
            X.push_back(row);
        }
    }
}

//SetExtRow

template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
    std::vector<T>rowVect;
    int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_,
        //Lold=wholeRowL,
        LreqGiven, LreqCalcd,
        //FromN,
        //DefaultValuesBefore
        //;
        minL, Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), LERN;
    T DefaultVal, CurVal;
    if(ExtRowN<0){
        ExtRowN=Q+ExtRowN+1;
    }
    if(ExtRowN>=1 && ExtRowN<=Q){
        LERN=size.GetLength(ExtRowN);
        if(wholeRowL==0){
            wholeRowL=LERN;
        }
        if(DefaultValParam!=NULL){
            DefaultVal=(*(DefaultValParam));
        }
        if(size.isRectangularEvenByStr() && KeepIfRect){
            //LreqGiven=size.GetIneRowsLength();//os irr!
            LreqGiven=Lmin;//or max, D s'egal
        }else{
            LreqGiven=0;
        }
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
        //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesBefore=0);
        Calc_Array1DSubArray_byLs_MarkupNs_vFmls( LreqCalcd,     preN1_,    preN2_,     ownN1_,     ownN2,      ForOwnN1_,    ForOwnN2,      postN1,     postN2_, wholeRowL,       LreqGiven,       whatFromN,       QDefaultValuesBefore);
        //pre part
        if(preN2_>0){
            if(DefaultIsSpecNotOwn){
                minL = wholeRowL<=preN2_ ? wholeRowL : preN2_; //ab ini s'ver
                for(int i=preN1_; i<=minL; i++){
                    CurVal=X[ExtRowN-1][i-1];
                    rowVect.push_back(CurVal);
                }
                //for(int i=minL+1; i<=preN2_; i++){
                //    rowVect.push_back(DefaultVal);
                //}
            }//else{
            //    for(int i=preN1_; i<=preN2_; i++){
            //        rowVect.push_back(DefaultVal);
            //    }
            //}
        }
        //self part
        if(ownN2>0){
            for(int i=ownN1_; i<=ownN2; i++){
                CurVal=rowParam[i-1];
                rowVect.push_back(CurVal);
            }
        }
        //post part
        if(postN2_>0){
            minL = wholeRowL <= postN2_ ? wholeRowL : postN2_; // I men et hin S'ver
            if(DefaultIsSpecNotOwn){
                for(int i=postN1; i<=minL; i++){
                    CurVal=rowParam[i-1];
                    rowVect.push_back(CurVal);
                }
                //for(int i=minL+1; i<=postN2_; i++){
                //    rowVect.push_back(DefaultVal);
                //}
            }//else{//else row ha dflt vals
            //    for(int i=postN1; i<=postN2_; i++){
            //        rowVect.push_back(DefaultVal);
            //    }
            //}
            //for(int i=postN1; i<=postN2_; i++){
            //    if(DefaultIsSpecNotOwn && i<=wholeRowL){
            //        CurVal=rowParam[i-1];
            //    }else{
            //        CurVal=DefaultVal;
            //    }
            //    rowVect.push_back(CurVal);
            //}
        }
        //assign
        delete[]X[ExtRowN-1];
        X[ExtRowN-1]=new T[LreqCalcd];
        for(int i=1; i<=LreqCalcd; i++){
            X[ExtRowN-1][i-1]=rowVect[i-1];
        }
        //reflect
        size.SetLength(LreqCalcd, ExtRowN);
    }
}
template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, bool DefaultIsSpecNotOwn=false){
    //void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
     Array2DSetExtRowN          (X,             size,     ExtRowN, rowParam.size(), rowParam.data(),         FromN,       QDefaultValuesBefore,        KeepIfRect,        DefaultValParam,           DefaultIsSpecNotOwn);
    //Array2DSetExtRowN(X, size, ExtRowN, rowParam, DefaultValParam, FromN, QDefaultValuesBefore, KeepIfRect);

}
template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>&X, int ExtRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){//, int ifDiff_ByArr0ByNew1Min2Max3=0){
    std::vector<T>rowVect;
    Array2DSize size=GetSizeOf2DVector(X);
    int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_,
        //Lold=wholeRowL,
        LreqGiven, LreqCalcd,
        //FromN,
        //DefaultValuesBefore
        //;
        minL, Q=X.size(), LERN, Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), wholeRowL=rowParam.size();
    T DefaultVal, CurVal;
    if(ExtRowN<0){
        ExtRowN=Q+ExtRowN+1;
    }
    if(ExtRowN>=1 && ExtRowN<=Q){
        LERN=X[ExtRowN-1].size();
        //if(wholeRowL==0){
        //    wholeRowL=LERN;
        //}
        if(DefaultValParam!=NULL){
            DefaultVal=(*(DefaultValParam));
        }
        if(Lmin==Lmax && KeepIfRect){
            LreqGiven=Lmin;
        }else{
            LreqGiven=0;
        }
        Calc_Array1DSubArray_byLs_MarkupNs_vFmls( LreqCalcd,     preN1_,    preN2_,     ownN1_,     ownN2,      ForOwnN1_,    ForOwnN2,      postN1,     postN2_, wholeRowL,       LreqGiven,       whatFromN,       QDefaultValuesBefore);
        //pre part
        if(preN2_>0){
            if(DefaultIsSpecNotOwn){
                minL = wholeRowL<=preN2_ ? wholeRowL : preN2_;
                for(int i=preN1_; i<=minL; i++){
                    CurVal=X[ExtRowN-1][i-1];
                    rowVect.push_back(CurVal);
                }
                //for(int i=minL+1; i<=preN2_; i++){
                //    rowVect.push_back(DefaultVal);
                //}
            }//else{
            //    for(int i=preN1_; i<=preN2_; i++){
            //        rowVect.push_back(DefaultVal);
            //     }
            //}
        }
        //self part
        if(ownN2>0){
            for(int i=ownN1_; i<=ownN2; i++){
                CurVal=rowParam[i-1];
                rowVect.push_back(CurVal);
            }
        }
        //post part
        if(postN2_>0){
            minL = wholeRowL <= postN2_ ? wholeRowL : postN2_;
            if(DefaultIsSpecNotOwn){
                for(int i=postN1; i<=minL; i++){
                    CurVal=rowParam[i-1];
                    rowVect.push_back(CurVal);
                }
                //for(int i=minL+1; i<=postN2_; i++){
                //    rowVect.push_back(DefaultVal);
                //}
            }//else{
            //    for(int i=postN1; i<=postN2_; i++){
            //        rowVect.push_back(DefaultVal);
            //    }
            //}
            //for(int i=postN1; i<=postN2_; i++){
            //    if(DefaultIsSpecNotOwn && i<=wholeRowL){
            //        CurVal=rowParam[i-1];
            //    }else{
            //        CurVal=DefaultVal;
            //    }
            //    rowVect.push_back(CurVal);
            //}
        }
        //assign
        //delete[]X[ExtRowN-1];X[ExtRowN-1]=new T[LreqCalcd];
        //X.clear();
        //for(int i=1; i<=LreqCalcd; i++){
        //    CurVal=rowVect[i-1];
        //    X.push_back(CurVal);
        //}
        X[ExtRowN-1].clear();
        X[ExtRowN-1]=rowVect;
        //reflect
        //size.SetLength(LreqCalcd, ExtRowN);
    }
}
template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>&X, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int FromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){//, int ifDiff_ByArr0ByNew1Min2Max3=0){
    //template <typename T> std::vector<T> Array1DAssign_VbyP(T*y=NULL, int Qy=0,  T*DfltValParam=NULL){
    std::vector<T>row=Array1DAssign_VbyP(wholeRowL, rowParam,  DefaultValParam);
    //Array2DSetExtRowN(std::vector<std::vector<T>>&X, int ExtRowN, std::vector<T>rowParam, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
    Array2DSetExtRowN(                              X,     ExtRowN,                     row,      FromN,      QDefaultValuesBefore,           KeepIfRect,        DefaultValParam,      DefaultIsSpecNotOwn);
}
//
template<typename T> void Array2DSetExtRowN_DfltNeeded(T**&X, Array2DSize&size, int ExtRowN, T DefaultVal, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, bool DefaultIsSpecNotOwn=false){
    //keep_if_rect seems exutz
    int QE=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    std::vector<T>rowTmp;
    int Lreq=0;
    //Lreq;
    if(Lmin==Lmax && (wholeRowL==0 || wholeRowL==Lmin)){
       wholeRowL=Lmin;
    }else{
        size.SetLength(wholeRowL, ExtRowN);
    }
    if(ExtRowN>=1 && ExtRowN<=QE){
        if(wholeRowL>0){
            if(DefaultIsSpecNotOwn){
                rowTmp=Array1DGetSubArray_byLs_PreMark_v1(rowParam, wholeRowL, X[ExtRowN-1], Lreq, whatFromN, QDefaultValuesBefore, wholeRowL);
            }else{
                rowTmp=Array1DGetSubArray_byLs_PreMark_v1(rowParam, wholeRowL, DefaultVal, Lreq, whatFromN, QDefaultValuesBefore);
            }
            Array1DAssign(X[ExtRowN-1], rowTmp);
        }else{
            if(X[ExtRowN-1]!=NULL){
                delete[]X[ExtRowN-1];
                X[ExtRowN-1]=NULL;
            }
        }
    }
}
template<typename T> void Array2DSetExtRowN_v1(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, T*DefaultValParam=NULL, bool KeepIfRect=true, bool DefaultIsSpecNotOwn=false){
    //keep_if_rect seems exutz
    int QE=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    std::vector<T>rowTmp;
    int Lreq=0;
    T DefaultVal;
    if(*DefaultValParam!=NULL)DefaultVal=(*(DefaultValParam));
    //Lreq;
    if(Lmin==Lmax && (wholeRowL==0 || wholeRowL==Lmin)){
       wholeRowL=Lmin;
    }else{
        size.SetLength(wholeRowL, ExtRowN);
    }
    if(ExtRowN>=1 && ExtRowN<=QE){
        if(wholeRowL>0){
            if(DefaultIsSpecNotOwn){
                rowTmp=Array1DGetSubArray_byLs_PreMark_v1(rowParam, wholeRowL, X[ExtRowN-1], Lreq, whatFromN, QDefaultValuesBefore, wholeRowL);
            }else{
                rowTmp=Array1DGetSubArray_byLs_PreMark_v1(rowParam, wholeRowL, DefaultVal, Lreq, whatFromN, QDefaultValuesBefore);
            }
            Array1DAssign(X[ExtRowN-1], rowTmp);
        }else{
            if(X[ExtRowN-1]!=NULL){
                delete[]X[ExtRowN-1];
                X[ExtRowN-1]=NULL;
            }
        }
    }
}
template<typename T> void Array2DSetExtRowN_v2(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, T*DefaultValParam=NULL, bool KeepIfRect=true, bool DefaultIsSpecNotOwn=false){
    T DefaultVal;
    if(*DefaultValParam!=NULL)DefaultVal=(*(DefaultValParam));
    Array2DSetExtRowN_DfltNeeded(X, size, ExtRowN, DefaultVal, wholeRowL, rowParam, whatFromN, QDefaultValuesBefore, KeepIfRect, DefaultIsSpecNotOwn);
}

//
template<typename T> void Array2DSwapVals(T**&X, const Array2DSize& size, int ExtRowN1, int IneRowN1, int ExtRowN2, int IneRowN2){
    int Q=size.GetQExtRows(), L1, L2, Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    T bufVal;
    if(ExtRowN1<0){
        ExtRowN1=Q+ExtRowN1+1;
    }
    if(ExtRowN2<0){
        ExtRowN2=Q+ExtRowN2+1;
    }
    if(ExtRowN1>=1 && ExtRowN1<=Q && ExtRowN2>=1 && ExtRowN2<=Q){
        L1=size.GetLength(ExtRowN1);
        L2=size.GetLength(ExtRowN2);
        if(IneRowN1<0){
            IneRowN1=L1+IneRowN1+1;
            IneRowN1=Lmax+IneRowN1+1;
        }
        if(IneRowN2<0){
            IneRowN2=L2+IneRowN2+1;
            IneRowN2=Lmax+IneRowN2+1;
        }
        if(IneRowN1>=1 && IneRowN1<=L1 && IneRowN1>=1 && IneRowN1<=L2){
            bufVal=X[ExtRowN1-1][IneRowN1-1];
            X[ExtRowN1-1][IneRowN1-1]=X[ExtRowN2-1][IneRowN2-1];
            X[ExtRowN2-1][IneRowN2-1]=bufVal;
        }
    }
}

template<typename T>Array2DSwapVals(std::vector<std::vector<T>>&X, int ExtRowN1, int IneRowN1, int ExtRowN2, int IneRowN2){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), L1, L2, Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    T bufVal;
    if(ExtRowN1<0){
        ExtRowN1=Q+ExtRowN1+1;
    }
    if(ExtRowN2<0){
        ExtRowN2=Q+ExtRowN2+1;
    }
    if(ExtRowN1>=1 && ExtRowN1<=Q && ExtRowN2>=1 && ExtRowN2<=Q){
        L1=size.GetLength(ExtRowN1);
        L2=size.GetLength(ExtRowN2);
        if(IneRowN1<0){
            IneRowN1=L1+IneRowN1+1;
            IneRowN1=Lmax+IneRowN1+1;
        }
        if(IneRowN2<0){
            IneRowN2=L2+IneRowN2+1;
            IneRowN2=Lmax+IneRowN2+1;
        }
        if(IneRowN1>=1 && IneRowN1<=L1 && IneRowN1>=1 && IneRowN1<=L2){
            bufVal=X[ExtRowN1-1][IneRowN1-1];
            X[ExtRowN1-1][IneRowN1-1]=X[ExtRowN2-1][IneRowN2-1];
            X[ExtRowN2-1][IneRowN2-1]=bufVal;
        }
    }
}
//
template<typename T>Array2DSwapExtRows(T**&X, Array2DSize& size, int ExtRowN1, int ExtRowN2){
    T*bufPtr=NULL, *ptr1=NULL, *ptr2=NULL;
    int Q=size.GetQExtRows(), L1, L2, Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    T bufVal;
    if(ExtRowN1<0){
        ExtRowN1=Q+ExtRowN1+1;
    }
    if(ExtRowN2<0){
        ExtRowN2=Q+ExtRowN2+1;
    }
    if(ExtRowN1>=1 && ExtRowN1<=Q && ExtRowN2>=1 && ExtRowN2<=Q){
        bufPtr=X[ExtRowN1-1];
        X[ExtRowN1-1]=X[ExtRowN2-1];
        X[ExtRowN2-1]=bufPtr;
        //
        //all id below s' uz try et debug, ob hic vrn narb'te, ma nu arb
        //
        //bufPtr=X[ExtRowN1-1];
        //X[ExtRowN1-1]=NULL;
        //X[ExtRowN1-1]=X[ExtRowN2-1];
        //X[ExtRowN2-1]=NULL;
        //X[ExtRowN2-1]=bufPtr;
        //
        //ptr1=X[ExtRowN1-1];
        //ptr2=X[ExtRowN2-1];
        //bufPtr=ptr1;
        //ptr1=ptr2;
        //ptr2=bufPtr;
        //X[ExtRowN1-1]=ptr1;
        //X[ExtRowN2-1]=ptr2;
        //
        //ptr1=X[ExtRowN1-1];
        //ptr2=X[ExtRowN2-1];
        //bufPtr=ptr1;
        //ptr1=NULL;
        //ptr1=ptr2;
        //ptr2=NULL;
        //ptr2=bufPtr;
        //X[ExtRowN1-1]=NULL;
        //X[ExtRowN2-1]=NULL;
        //X[ExtRowN1-1]=ptr1;
        //X[ExtRowN2-1]=ptr2;
        //
        L1=size.GetLength(ExtRowN1);
        L2=size.GetLength(ExtRowN2);
        size.SetLength(L1, ExtRowN2);
        size.SetLength(L2, ExtRowN1);
    }
}
template<typename T>Array2DSwapExtRows(std::vector<std::vector<T>>&X, int ExtRowN1, int ExtRowN2){
    std::vector<T>bufRow;
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), L1, L2, Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    T bufVal;
    if(ExtRowN1<0){
        ExtRowN1=Q+ExtRowN1+1;
    }
    if(ExtRowN2<0){
        ExtRowN2=Q+ExtRowN2+1;
    }
    if(ExtRowN1>=1 && ExtRowN1<=Q && ExtRowN2>=1 && ExtRowN2<=Q){
        bufRow=X[ExtRowN1-1];
        X[ExtRowN1-1]=X[ExtRowN2-1];
        X[ExtRowN2-1]=bufRow;
    }
}
//
template<typename T>Array2DSwapIneRows(T**&X, const Array2DSize& size, int IneRowN1, int IneRowN2){
    int Q=size.GetQExtRows(), L1, L2, Lmin, Lmax;
    if(Q>0){
        Lmin=size.GetMinLength();
        Lmax=size.GetMaxLength();
        if(IneRowN1<0){
            IneRowN1=Lmax+IneRowN1+1;
        }
        if(IneRowN2<0){
            IneRowN2=Lmax+IneRowN2+1;
        }
        if(IneRowN1>=1 && IneRowN1<=Lmin && IneRowN2>=1 && IneRowN2<=Lmin){
            for(int i=1; i<=Q; i++){
                Array2DSwapVals(X, size, i, IneRowN1, i, IneRowN2);
            }
        }
    }
}
template<typename T>Array2DSwapIneRows(std::vector<std::vector<T>>&X, int IneRowN1, int IneRowN2){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), L1, L2, Lmin, Lmax;
    if(Q>0){
        Lmin=size.GetMinLength();
        Lmax=size.GetMaxLength();
        if(IneRowN1<0){
            IneRowN1=Lmax+IneRowN1+1;
        }
        if(IneRowN2<0){
            IneRowN2=Lmax+IneRowN2+1;
        }
        if(IneRowN1>=1 && IneRowN1<=Lmin && IneRowN2>=1 && IneRowN2<=Lmin){
            for(int i=1; i<=Q; i++){
                Array2DSwapVals(X, size, i, IneRowN1, i, IneRowN2);
            }
        }
    }
}
//Reverse ext rows
template<typename T>Array2DReverseExtRows(T**&X, Array2DSize& size){
    int Q=size.GetQExtRows(), N1, N2, Nmid;
    if(Q%2==0){
        Nmid=Q/2;
    }else{
        Nmid=(Q-1)/2;
    }
    for(N1=1; N1<=Nmid; N1++){
        N2=Q-N1+1;
        Array2DSwapExtRows(X, size, N1, N2);
    }
}
template<typename T>Array2DReverseExtRows(std::vector<std::vector<T>>&X){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    //int Q=size.GetQExtRows(), L1, L2, Lmin=size.GetMinLength(), Lmax=size.GetMaxLength();
    int Q=size.GetQExtRows(), N1, N2, Nmid;
    if(Q%2==0){
        Nmid=Q/2;
    }else{
        Nmid=(Q-1)/2;
    }
    for(N1=1; N1<Nmid; N1++){
        N2=Q-N1+1;
        Array2DSwapExtRows(X, N1, N2);
    }
}
//
template<typename T>Array2DReverseIneRows(T**&X, const Array2DSize& size){
    int Q=size.GetQExtRows(), N1, N2, Nmid, Lmax=size.GetMaxLength(), Lmin=size.GetMinLength();
    if(Lmin==Lmax){
        if(Lmax%2==0){
            Nmid=Q/2;
        }else{
            Nmid=(Lmax-1)/2;
        }
        for(N1=1; N1<Nmid; N1++){
            N2=Lmax-N1+1;
            for(int j=1; j<=Q; j++){
                Array2DSwapVals(X, size, j, N1, j, N2);
            }
        }
    }
}
template<typename T>Array2DReverseIneRows(std::vector<std::vector<T>>&X){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), N1, N2, Nmid, Lmax=size.GetMaxLength(), Lmin=size.GetMinLength();
    if(Lmin==Lmax){
        if(Lmax%2==0){
            Nmid=Q/2;
        }else{
            Nmid=(Lmax-1)/2;
        }
        for(N1=1; N1<Nmid; N1++){
            N2=Lmax-N1+1;
            for(int j=1; j<=Q; j++){
                Array2DSwapVals(X, size, j, N1, j, N2);
            }
        }
    }
}
//
template<typename T>Array2DReverseExtRowN(T**&X, const Array2DSize& size, int ExtRowN){
    int Lcur;
    if(ExtRowN>=1 && ExtRowN<=size.GetQExtRows()){
        Lcur=size.GetLength(ExtRowN);
        Array1DReverse(X[ExtRowN-1], Lcur);
    }
}
template<typename T>Array2DReverseExtRowN(std::vector<std::vector<T>>&X, int ExtRowN){
    int Lcur;
    if(ExtRowN>=1 && ExtRowN<=X.size()){
        Lcur=X[ExtRowN-1].size();
        Array1DReverse(X[ExtRowN-1]);
    }
}
template<typename T>Array2DReverseIneRowN(T**&X, const Array2DSize& size, int IneRowN){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Nmid, N1, N2;
    if(Q>0 && IneRowN>=1 && IneRowN<=Lmin){
        if(Q%2==0){
            Nmid=Q/2;
        }else{
            Nmid=(Q-1)/2;
        }
        for(N1=1; N1<=Nmid; N1++){
            N2=Q-N1+1;
            Array2DSwapVals(X, size, N1, IneRowN, N2, IneRowN);
        }
    }
}
template<typename T>Array2DReverseIneRowN(std::vector<std::vector<T>>&X, int IneRowN){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Nmid, N1, N2;
    if(Q>0 && IneRowN>=1 && IneRowN<=Lmin){
        if(Q%2==0){
            Nmid=Q/2;
        }else{
            Nmid=(Q-1)/2;
        }
        for(N1=1; N1<=Nmid; N1++){
            N2=Q-N1+1;
            Array2DSwapVals(X, N1, IneRowN, N2, IneRowN);
        }
    }
}
//AddToExtRow
template<typename T>Array2DAddToExtRowN(T**&X, Array2DSize& size, int ExtRowN, T val){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(ExtRowN>=1 && ExtRowN<=Q){
        Lcur=size.GetLength(ExtRowN);
        Array1DAddElement(X[ExtRowN-1], Lcur, val);
        size.SetLength(Lcur, ExtRowN);
    }
}
template<typename T>Array2DAddToExtRowN(std::vector<std::vector<T>>&X, int ExtRowN, T val){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(ExtRowN>=1 && ExtRowN<=Q){
        Lcur=size.GetLength(ExtRowN);
        Array1DAddElement(X[ExtRowN-1], val);
        size.SetLength(Lcur, ExtRowN);
    }
}
//InsToExtRow
template<typename T>Array2DInsToExtRowN(T**&X, Array2DSize& size, int ExtRowN, T val, int IneRowPosN){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(ExtRowN>=1 && ExtRowN<=Q){
        Lcur=size.GetLength(ExtRowN);
        Array1DInsElementToN(X[ExtRowN-1], Lcur, IneRowPosN, val);
        size.SetLength(Lcur, ExtRowN);
    }
}
template<typename T>Array2DInsToExtRowN(std::vector<std::vector<T>>&X, int ExtRowN, T val, int IneRowPosN){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(ExtRowN>=1 && ExtRowN<=Q){
        Lcur=size.GetLength(ExtRowN);
        Array1DInsElementToN(X[ExtRowN-1],IneRowPosN, val);
        size.SetLength(Lcur, ExtRowN);
    }
}
//DelFromExtRow
template<typename T>Array2DDelFromExtRowN(T**&X, Array2DSize& size, int ExtRowN, int IneRowPosN){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(ExtRowN>=1 && ExtRowN<=Q){
        Lcur=size.GetLength(ExtRowN);
        Array1DDelElementFromN(X[ExtRowN-1], Lcur, IneRowPosN);
        size.SetLength(Lcur, ExtRowN);
    }
}
template<typename T>Array2DDelFromExtRowN(std::vector<std::vector<T>>&X, int ExtRowN, int IneRowPosN){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(ExtRowN>=1 && ExtRowN<=Q){
        Lcur=size.GetLength(ExtRowN);
        Array1DDelElementFromN(X[ExtRowN-1], IneRowPosN);
        size.SetLength(Lcur, ExtRowN);
    }
}
//
//adding ext rows
template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectNotVar=true, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){
    std::vector<T> row;
    T DefaultVal, CurVal, *TmpPtr=NULL;
    int Lreq, QTmp;
    Array2DSize NewSize=size;
    if(DfltValParam!=NULL){
        DefaultVal=(*(DfltValParam));
    }
    int vrnN=0;//0-add NULL et Set, 1-add 1-member row et Set,
               //2- add needed row et reset, 3 - 2 ac reset
               //4
    if((size.GetQExtRows()==0 || X==NULL) && wholeRowL>0){//creating new on NULL base
        QTmp=0;
        Lreq=0;
        //std::vector<T> std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL);
        row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DfltValParam);
        //
        Array1DAddElement(X, QTmp, row.data());
        //
        if(RectNotVar){
            size.SetVaria(1, 1);
        }else{
            size.Set(1, 1);
        }
    }else{//creating
        if(size.isRectangularEvenByStr() && RectNotVar){
            Lreq=size.GetIneRowsLength();
        }else{
            // int CalcLreq_Array1DSubArray_byLs_MarkupNs_vFmls(int Lini, int whatFromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
            Lreq=CalcLreq_Array1DSubArray_byLs_MarkupNs_vFmls(wholeRowL, whatFromN, QDefaultValsBefore, 0);
        }
        //std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL)
        row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DfltValParam);
        QTmp=size.GetQExtRows();
        //
        //Array1DAddElement(X, QTmp, row.data());//
        //I men S narb, et ob af fn stop arb, row, ad ic ptr zeig, deda, et ptr adbe noin, ne null, ma zeig ad anid random
        //T*TmpPtr=NULL;//narb, I men ob am mub
        //Array1DAddElement(X, QTmp, NULL);//S nint if ptr = NULL?! Ja, param tam ms'be ne unes NULL, ma ptr of T type, qof val=NULL!
        //std::cout<<"Add ext row: vrnN="<<vrnN<<std::endl;
        switch(vrnN){
            case 0:
                //LetIt remain NULL
            break;
            case 1:
                TmpPtr=new T[1];
                TmpPtr[1-1]=DefaultVal;
            break;
            case 2:
            case 3:
                TmpPtr=new T[Lreq];
                for(int i=1; i<=Lreq; i++){
                    CurVal=row[i-1];
                    TmpPtr[i-1]=CurVal;
                    //TmpPtr[i-1]=row[i-1];
                }
            break;
            case 4:
            case 5:
                //NOp, see further
                //ne tested yet
            break;
            case 6:
                NewSize.AddExt(row.size());
                Array2DSetSize(X, size, NewSize, DfltValParam, true);
                //ne tested yet
            break;
        }
        if(vrnN!=6 && vrnN!=4 && vrnN!=5){
            Array1DAddElement(X, QTmp, TmpPtr);
        }
        if( vrnN==4 || vrnN==5){
             Array1DAddElement(X, QTmp, row.data());
             //ne tested yet
        }
        //it makes QTmp++
        switch(vrnN){
            case 0:
                size.AddExt(0);
            break;
            case 1:
                size.AddExt(1);
            break;
            case 2:
            case 3:
                size.AddExt(Lreq);
            break;
        }
        //;
        //std::cout<<"Temporally arr2D's last row is:"<<std::endl;
        //void Arr1DStdCOut(T*X, int L, QString delim="; ", bool useBrackets=true){
        //Arr1DStdCOut(X[QTmp-1], Lreq, " ", false);//defined later
        //for(int i=1; i<=1; i++)std::cout<<X[QTmp-1][i-1]<<" ";
        //for(int i=1; i<=Lreq; i++)std::cout<<X[QTmp-1][i-1]<<" ";
        //std::cout<<std::endl;
        //
        //Array1DAddElement(X, QTmp,  row.data());
        //template<typename T> void Array2DSetExtRowN(T**&X, Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false){
        if(vrnN!=3 &&  vrnN!=4 && vrnN!=5){
            Array2DSetExtRowN(X, size, QTmp, Lreq, row.data(), whatFromN, QDefaultValsBefore, RectNotVar, DfltValParam, true);
        }
        //
        //size.AddExt(Lreq);//zu afnot!
    }
}
template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, bool RectNotVar=true, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){
    Array2DAddExtRow(X, size, rowParam.data(), rowParam.size(), whatFromN, QDefaultValsBefore, RectNotVar, DfltValParam, vsh);
}
template<typename T>void Array2DAddExtRow(std::vector<std::vector<T>>&X, std::vector<T>rowParam,  int whatFromN=1, int QDefaultValsBefore=0, bool RectNotVar=true, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){
    std::vector<T> row;
    T DefaultVal, CurVal;
    int wholeRowL=rowParam.size();
    int Lreq;
    int  preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0;//, Lnew=0;
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    if(DfltValParam!=NULL){
        DefaultVal=(*(DfltValParam));
    }
    if(size.GetQExtRows()==0  && wholeRowL>0){
        Lreq=0;
        //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(std::vector<T>x,  int Lreq=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
        row=Array1DGetSubArray_byLs_PreMark(rowParam,  Lreq, whatFromN, QDefaultValsBefore, DfltValParam);
        Array1DAddElement(X, row);
    }else{
        if(size.isRectangularEvenByStr() && RectNotVar){
            Lreq=size.GetIneRowsLength();
        }else{
            //void CalcLreq_Array1DSubArray_byLs_MarkupNs_vFmls(int Lini, int whatFromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
            Lreq=CalcLreq_Array1DSubArray_byLs_MarkupNs_vFmls(rowParam.size(), whatFromN, QDefaultValsBefore, 0);
        }
        //std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL)
        //row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DfltValParam);
        row=Array1DGetSubArray_byLs_PreMark(rowParam, Lreq, whatFromN, QDefaultValsBefore, DfltValParam);
        //QTmp=size.GetQExtRows();
        Array1DAddElement(X, row);
        //
        //size.AddExt(Lreq);
    }
}
template<typename T>void Array2DAddExtRow(std::vector<std::vector<T>>&X, int wholeRowL=0, T*rowParam=NULL,  int FromN=1, int QDefaultValsBefore=0, bool RectNotVar=true, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){
    std::vector<T>rowIni;
    //template <typename T> std::vector<T> Array1DAssign_VbyP(T*y=NULL, int Qy=0,  T*DfltValParam=NULL){
    rowIni=Array1DAssign_VbyP(wholeRowL, rowParam, DfltValParam);
    Array2DAddExtRow(X, rowIni, FromN, QDefaultValsBefore, RectNotVar, DfltValParam, vsh);
}
//

template<typename T>void Array2DAddExtRow_ifDfltNeeded_v1(T**&X, Array2DSize&size, T dfltVal, T*rowParam,  int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectIfPossible=true, TValsShowHide*vsh=NULL){
    T*y=NULL;
    std::vector<T>rowTmp;
    int Q=size.GetQExtRows();
    if(size.isRectangularEvenByStr() && wholeRowL==0){
        wholeRowL=size.GetLength(1);
    }
    if(wholeRowL>0){
        if(rowParam!=NULL){
            rowTmp=Array1DGetSubArray_byLs_PreMark_v1(rowParam, wholeRowL, dfltVal, wholeRowL, whatFromN, QDefaultValsBefore);
        }else{
            for(int i=1; i<=wholeRowL; i++){
                rowTmp.push_back(dfltVal);
             }
        }
        y=new T[wholeRowL];
        for(int i=1; i<=wholeRowL; i++){
            y[i-1]=rowTmp[i-1];
        }
        Array1DAddElement(X, Q, y);//Q=Q+1
        size.AddExt(wholeRowL);
        if(size.GetMinLength()==size.GetMaxLength() && RectIfPossible){
            size.Set(Q, wholeRowL);
        }
    }
}
template<typename T>void Array2DAddExtRow_ifDfltNeeded_v2(T**&X, Array2DSize&size, T DfltValParam, T*rowParam,  int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectIfPossible=true, TValsShowHide*vsh=NULL){
    T*y=NULL;
    y=new T;
    (*(y))=DfltValParam;
    //template<typename T>void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectNotVar=true, T*DfltValParam=NULL, TValsShowHide*vsh=NULL){
    Arra2DAddExtRow(                                X,             size,   rowParam,     wholeRowL,       whatFromN,       QDefaultValsBefore,        RectIfPossible,    DfltValParam,                     vsh);
    delete y;
}
template<typename T>void Array2DAddExtRow_ifDfltNeeded_v3(T**&X, Array2DSize&size, T dfltVal, T*rowParam,  int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, int SizeSetMode_Varia0_Rect_ifPossible1_ByArr2ByAddedRow3ByMax4=1, TValsShowHide*vsh=NULL){
    T*y=NULL;
    int Lreq, minOfL, maxOfL, Lmax=size.GetMaxLength(), Q=size.GetQExtRows();
    std::vector<T>rowTmp;
    Array2DSize size2;
    if(size.isRectangularEvenByStr() && rowParam!=NULL && wholeRowL==0){
        wholeRowL=size.GetLength(1);
    }
    minOfL= wholeRowL <=Lmax ? wholeRowL : Lmax;
    maxOfL= wholeRowL >=Lmax ? wholeRowL : Lmax;
    switch(SizeSetMode_Varia0_Rect_ifPossible1_ByArr2ByAddedRow3ByMax4){
        case 0:
            Lreq=wholeRowL;
            //template<typename T>void Array2DAddExtRow_ifDfltNeeded_v1(T**&X, Array2DSize&size, T dfltVal, T*rowParam,  int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectIfPossible=true, TValsShowHide*vsh=NULL){
            Array2DAddExtRow_ifDfltNeeded_v1(                               X,             size,   dfltVal,   rowParam,      wholeRowL,       whatFromN,       QDefaultValsBefore,                       true,               vsh);
        break;
        case 1:
            Lreq=wholeRowL;
            //template<typename T>void Array2DAddExtRow_ifDfltNeeded_v1(T**&X, Array2DSize&size, T dfltVal, T*rowParam,  int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectIfPossible=true, TValsShowHide*vsh=NULL){
            Array2DAddExtRow_ifDfltNeeded_v1(                               X,             size,   dfltVal,   rowParam,      wholeRowL,       whatFromN,       QDefaultValsBefore,                       true,               vsh);
        break;
        case 2:

        break;
        case 3:

        break;
        case 4:

        break;
    }

    if(wholeRowL>0){
        if(rowParam!=NULL){
            rowTmp=Array1DGetSubArray_byLs_PreMark_v1(rowParam, wholeRowL, dfltVal, wholeRowL, whatFromN, QDefaultValsBefore);
        }else{
            for(int i=1; i<=wholeRowL; i++){
                rowTmp.push_back(dfltVal);
             }
        }
        y=new T[wholeRowL];
        for(int i=1; i<=wholeRowL; i++){
            y[i-1]=rowTmp[i-1];
        }
        Array1DAddElement(X, Q, y);//Q=Q+1
        size.AddExt(wholeRowL);
        if((size.GetMinLength()==size.GetMaxLength() && SizeSetMode_Varia0_Rect_ifPossible1_ByArr2ByAddedRow3ByMax4!=0==1) || SizeSetMode_Varia0_Rect_ifPossible1_ByArr2ByAddedRow3ByMax4>1){
            size.Set(Q, wholeRowL);
        }
    }
}

//
//Del ext row
template<typename T>void Array2DDelExtRow(T**&X, Array2DSize&size, int N){//42
    int Q=size.GetQExtRows(), L;
    if(N>=1 && N<=Q){
        Array1DDelElementFromN(X, Q, N);
        size.DelExt(N);
    }
}
template<typename T>void Array2DDelExtRow(std::vector<std::vector<T>>&X, int N){
    if(N>=1 && N<=X.size()){
        Array1DDelElementFromN(X, N);//if cany overload
        //X.erase(x.begin()+N-1);
    }
}
//
//Ins ext row
template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
    //writeln(&vsh,"Array2DInsExtRow(ptr, ptr) starts working");
    if(vsh!=NULL)std::cout<<" Array2DInsExtRow(ptr, ptr) starts working "<<std::endl;
    int Q=size.GetQExtRows();
    if(ExtRowN<0){
        ExtRowN=Q+ExtRowN+1;
    }
    if(ExtRowN>=1 && ExtRowN<=Q){
        //void Array2DAddExtRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, bool RectNotVar=true, T*DfltValParam=NULL, TValsShowHide*vsh=NULL)
        Array2DAddExtRow(           X,             size,   rowParam,     wholeRowL,       whatFromN,       QDefaultValuesBefore,      KeepIfRect,        DefaultValParam);
        //ob i add is done all complex work, et for Q=0 S narb
        Q=size.GetQExtRows();
        if(vsh!=NULL){
            std::cout<<" Seems to be added "<<std::endl;
        }
        if(vsh!=NULL){
            //void Arr2DStdCOut2D(T**X, const Array2DSize size, QString delimElem="; ", QString delimLines="; ", bool useBrackets=true){
            Arr2DStdCOut2D(X, size);
        }
        for(int i=Q-1; i>=ExtRowN; i--){
            Array2DSwapExtRows(X, size, i, i+1);
            if(vsh!=NULL){
                std::cout<<"Swapping rows "<<i<<" and "<<i+1<<std::endl;
                Arr2DStdCOut2D(X, size);
            }
        }
    }
    //writeln(&vsh,"Array2DInsExtRow(ptr, ptr) finishes working");
    if(vsh!=NULL)std::cout<<" Array2DInsExtRow(ptr, ptr) finishes working "<<std::endl;
}
template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
    Array2DInsExtRow(X, size, ExtRowN, rowParam.size(), rowParam.data(), DefaultValParam, whatFromN, QDefaultValuesBefore, KeepIfRect);
}
template<typename T> void Array2DInsExtRow(std::vector<std::vector<T>>&X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    //newSize=size;
    std::vector<T>row;
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lreq=0;
    if(ExtRowN<0){
        ExtRowN=Q+ExtRowN+1;
    }
    if(ExtRowN>=1 && ExtRowN<=Q){
        if(Lmin==Lmax && KeepIfRect){
            Lreq=Lmin;//or Lmax, D s'egal
        }
        row=Array1DGetSubArray_byLs_PreMark(rowParam, Lreq, whatFromN, QDefaultValuesBefore, DefaultValParam);
        Array1DInsElementToN(X, ExtRowN, row);
        //ob co vects all s'unes
    }
}
template<typename T> void Array2DInsExtRow(std::vector<std::vector<T>>&X, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
    Array2DSize size;//, newSize;
    size=GetSizeOf2DVector(X);
    //newSize=size;
    std::vector<T>row;
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lreq=0;
    if(ExtRowN<0){
        ExtRowN=Q+ExtRowN+1;
    }
    if(ExtRowN>=1 && ExtRowN<=Q){
        if(Lmin==Lmax && KeepIfRect){
            Lreq=Lmin;//or Lmax, D s'egal
        }
        row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValuesBefore, DefaultValParam);
        Array1DInsElementToN(X, ExtRowN, row);
        //ob co vects all s'unes
    }
}
//
//SetIneRow
template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n, Lreq=Q;
    std::vector<T>row;//=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
    T DefaultVal;
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0;
    //param Ns
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    if(wholeRowL==0 && rowParam!=NULL){
        wholeRowL=Lreq;
    }
    if(IneRowN<0){
        IneRowN=Lmax+IneRowN+1;
    }
    //row
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesBefore=0);
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, wholeRowL, Lreq, whatFromN, QDefaultValsBefore);
    row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
    if(ExistingInsteadOfDefault){
        //if(preN1_>0){//arb ac ce ob i=0 et length of 0. row =0, IneRowN>Lcur
            for(int i=preN1_; i<=preN2_; i++){
                Lcur=size.GetLength(i-1);
                if(IneRowN>=1 && IneRowN<=Lcur){
                    row[i-1]=X[i-1][IneRowN-1];
                }
            }
        //}
        //if(postN1>0){//arb ac ce ob i=0 et length of 0. row =0, IneRowN>Lcur
            for(int i=postN1; i<=postN2_; i++){
                Lcur=size.GetLength(i-1);
                if(IneRowN>=1 && IneRowN<=Lcur){
                    row[i-1]=X[i-1][IneRowN-1];
                }
            }
       //}
    }
    //set ipse
    if(IneRowN>=1 && IneRowN<=Lmax){
        if(IneRowN<=Lmin){
            for(int i=1; i<=Q; i++){
                X[i-1][IneRowN-1]=row[i-1];
            }
        }else if(ExistingOnlyForGTLminNotIgnore){
            for(int i=1; i<=Q; i++){
                Lcur=size.GetLength(i);
                if(IneRowN<=Lcur)
                X[i-1][IneRowN-1]=row[i-1];
            }
        }
    }else if(IneRowN==0 && LastPossIfNotRectAtPos0NotIgnore && Lmin!=Lmax){
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            X[i-1][Lcur-1]=row[i-1];
        }
    }
}
template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN,std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(X, size, IneRowN, rowParam.data(), rowParam.size(), whatFromN, QDefaultValsBefore, DefaultValParam, ExistingInsteadOfDefault, ExistingOnlyForGTLminNotIgnore, LastPossIfNotRectAtPos0NotIgnore);
}
template<typename T>Array2DSetIneRow(std::vector<std::vector<T>>&X, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int wholeRowL=rowParam.size();
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n, Lreq=Q;
    std::vector<T>row;//=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
    T DefaultVal;
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0;
    //param Ns
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    //if(wholeRowL==0 && rowParam!=NULL){
    //   wholeRowL=Lreq;
    //}
    if(IneRowN<0){
        IneRowN=Lmax+IneRowN+1;
    }
    //row
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesBefore=0);
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, wholeRowL, Lreq, whatFromN, QDefaultValsBefore);
    row=Array1DGetSubArray_byLs_PreMark(rowParam, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
    if(ExistingInsteadOfDefault){
        if(preN2_>0){
            for(int i=preN1_; i<=preN2_; i++){
                Lcur=size.GetLength(i-1);
                if(IneRowN>=1 && IneRowN<=Lcur){
                    row[i-1]=X[i-1][IneRowN-1];
                }
            }
        }
        if(postN1>0){
            for(int i=postN1; i<=postN2_; i++){
                Lcur=size.GetLength(i-1);
                if(IneRowN>=1 && IneRowN<=Lcur){
                    row[i-1]=X[i-1][IneRowN-1];
                }
            }
        }
    }
    //set ipse
    if(IneRowN>=1 && IneRowN<=Lmax){
        if(IneRowN<=Lmin){
            for(int i=1; i<=Q; i++){
                X[i-1][IneRowN-1]=row[i-1];
            }
        }else if(ExistingOnlyForGTLminNotIgnore){
            for(int i=1; i<=Q; i++){
                Lcur=size.GetLength(i);
                if(IneRowN<=Lcur)
                X[i-1][IneRowN-1]=row[i-1];
            }
        }
    }else if(IneRowN==0 && LastPossIfNotRectAtPos0NotIgnore && Lmin!=Lmax){
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            X[i-1][Lcur-1]=row[i-1];
        }
    }
}
template<typename T>Array2DSetIneRow(std::vector<std::vector<T>>&X, int IneRowN, T*rowParam, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    int Q=X.size();
    std::vector<T>row;
    //template <typename T> void Array1DAssign(std::vector<T>&vec, T y[], int L=0)
    Array1DAssign(row, rowParam, wholeRowL);
    //template<typename T>Array2DSetIneRow(std::vector<std::vector<T>>&X, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(                                                  X,     IneRowN,                    row,     whatFromN,        QDefaultValsBefore,    DefaultValParam,           ExistingInsteadOfDefault,           ExistingOnlyForGTLminNotIgnore,            LastPossIfNotRectAtPos0NotIgnore);
}
//
//AddIneRow
template<typename T>Array2DAddIneRow(T**&X, Array2DSize& size, T*rowParam=NULL, int wholeRowL=0, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool RectNotVariaIfFirst=true){
    std::vector<T>row;
    T DefaultVal;
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n;
    int Lreq;
    int *Ls=NULL;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    if(wholeRowL==0 && rowParam!=NULL){
        wholeRowL=Q;
    }
    if(Q==0 && wholeRowL>0){
        Lreq=0;
        row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
        Lcur=row.size();//in other if brunch Lcur means different thing! n not used
        //ob not from first et co Defaults before
        X=new T*[Lcur];
        for(int i=1; i<=Lcur; i++){
            X[i-1]=new T[1];
        }
        if(rowParam!=NULL){
            for(int i=1; i<=Lcur; i++){
                X[i-1][1-1]=row[i-1];
            }
        }else{
            for(int i=1; i<=Lcur; i++){
                X[i-1][1-1]=DefaultVal;
            }
        }
        //size:
        if(RectNotVariaIfFirst){
            size.Set(Lcur, 1);
        }else{
            Ls=new int[Lcur];
            for(int i=1; i<=Lcur; i++){
                Ls[i-1]=1;
            }
            size.Set(Lcur, Ls);
            delete[]Ls;
            Ls=NULL;
        }
    }else if(Q>0){
        Lmin=size.GetMinLength();
        Lmax=size.GetMaxLength();
        Lreq=Q;
        //row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Q, whatFromN, QDefaultValuesBefore, DefaultValParam);
        //ob ine row has length Q
        if(Lmin!=Lmax && IfNonRectIgnore0Add1Stretch2==2){
            for(int i=1; i<=Q; i++){
                Lcur=size.GetLength(i);
                n=Lcur;
                for(int j=Lcur+1; j<=Lmax; j++){
                    Array1DAddElement(X[i-1], n, DefaultVal);
                }
            }
            for(int i=1; i<=Q; i++){
                size.SetLength(Lmax, i);
            }
        }
        if(!((Lmin!=Lmax)&&(IfNonRectIgnore0Add1Stretch2==0))){
            if(rowParam!=NULL){
                row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
                for(int i=1; i<=Q; i++){
                    Lcur=size.GetLength(i);
                    n=Lcur;
                    Array1DAddElement(X[i-1], n, row[i-1]);
                }
            }else{
                for(int i=1; i<=Q; i++){
                    Lcur=size.GetLength(i);
                    n=Lcur;
                    Array1DAddElement(X[i-1], n, DefaultVal);
                }
            }
            if(Lmin!=Lmax || (Lmin==Lmax && size.GetIneRowsLength()==0)){
                for(int i=1; i<=Q; i++){
                    Lcur=size.GetLength(i);
                    size.SetLength(Lcur+1, i);
                }
            }else{
                size.SetIneRowsLength(Lmax+1);
            }
        }
    }
}//add ine row
template<typename T>Array2DAddIneRow(T**&X, Array2DSize& size, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DAddIneRow(X, size, rowParam.data(), rowParam.size(),  IfNonRectIgnore0Add1Stretch2, whatFromN, QDefaultValsBefore, DefaultValParam);
}
template<typename T>Array2DAddIneRow(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    int Q=X.size(), wholeRowL=rowParam.size();
    std::vector<T>rowM, rowCur;
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    T curVal, DefaultVal;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    int Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lreq=0, Lcur, n;
    if(Q==0 && wholeRowL>0){
        Lreq=0;
        rowM=Array1DGetSubArray_byLs_PreMark(rowParam, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
        Lcur=rowM.size();//in other if brunch Lcur means different thing! n not used
        //ob not from first et co Defaults before
        for(int i=1; i<=Lcur; i++){
            rowCur.clear();
            curVal=rowM[i-1];
            rowCur.push_back(curVal);
            X.push_back(rowCur);
        }
    }else{
        if(!((Lmin!=Lmax)&&(IfNonRectIgnore0Add1Stretch2==0))){
            Lreq=Q; //ob os ine row
            rowM=Array1DGetSubArray_byLs_PreMark(rowParam, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
            if(Lmin!=Lmax && IfNonRectIgnore0Add1Stretch2==2){
                for(int i=1; i<=Q; i++){
                    Lcur=X[i-1].size();
                    //n=Lcur;
                    for(int j=Lcur+1; j<=Lmax; j++){
                        Array1DAddElement(X[i-1], DefaultVal);
                    }
                }
                for(int i=1; i<=Q; i++){
                    size.SetLength(Lmax, i);
                }
            }
            if(wholeRowL>0){
                for(int i=1; i<=Q; i++){
                    Lcur=size.GetLength(i);
                    n=Lcur;
                    Array1DAddElement(X[i-1], rowM[i-1]);
                }
            }else{
                for(int i=1; i<=Q; i++){
                    Lcur=size.GetLength(i);
                    n=Lcur;
                    Array1DAddElement(X[i-1], DefaultVal);
                }
            }
            if(Lmin==Lmax && size.GetIneRowsLength()>0){
                size.SetIneRowsLength(Lmax+1);
            }else{
                for(int i=1; i<=Q; i++){
                     Lcur=size.GetLength(i);
                     size.SetLength(Lcur+1, i);
                }
            }
        }
    }
}//add ine row
template<typename T>Array2DAddIneRow(std::vector<std::vector<T>>&X, T*rowParam=NULL, int wholeRowL=0, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    int Q=X.size(), Lreq=0;
    std::vector<T>row;
    if(wholeRowL==0 && rowParam!=NULL){
        wholeRowL=Q;
    }
    Lreq=Q;//and 0 if 0
    row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
    //template<typename T>Array2DAddIneRow(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IfNonRectIgnore0Add1Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DAddIneRow(X, row, IfNonRectIgnore0Add1Stretch2, whatFromN, QDefaultValsBefore, DefaultValParam);
}////add ine row
//Ins ine row
template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n, Lreq;
    std::vector<T>row;
    T DefaultVal;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    if(rowParam!=NULL && wholeRowL==0){
        wholeRowL=Q;
    }
    if(Q>0 && IneRowPosN>=1 && IneRowPosN<=Lmax && !(IneRowPosN>Lmin && IfAfterLminIgnore0Stretch2==0)){
        if(IneRowPosN>Lmin && IfAfterLminIgnore0Stretch2==2){
            for(int i=1; i<=Q; i++){
                Lcur=size.GetLength(i);
                n=Lcur;
                for(int j=Lcur+1; j<=Lmax; j++){
                    Array1DAddElement(X[i-1], n, DefaultVal);
                }
            }
        }
        Lreq=Q;//and 0 if 0
        row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
        if(rowParam!=NULL){
            for(int i=1; i<=Q; i++){
                Array2DInsToExtRowN(X, size, i, row[i-1], IneRowPosN);
            }
        }else{
            for(int i=1; i<=Q; i++){
                Array2DInsToExtRowN(X, size, i, DefaultVal, IneRowPosN);
            }
        }
    }
}
template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DInsIneRow(X, size, IneRowPosN, rowParam.data(), rowParam.size(), IfAfterLminIgnore0Stretch2, whatFromN, QDefaultValsBefore, DefaultValParam);
}
template<typename T>Array2DInsIneRow(std::vector<std::vector<T>>&X, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    std::vector<T>row;
    T DefaultVal;
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n, Lreq;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    if(Q>0 && IneRowPosN>=1 && IneRowPosN<=Lmax && !(IneRowPosN>Lmin && IfAfterLminIgnore0Stretch2==0)){
        if(IneRowPosN>Lmin && IfAfterLminIgnore0Stretch2==2){
            for(int i=1; i<=Q; i++){
                Lcur=size.GetLength(i);
                //n=Lcur;
                for(int j=Lcur+1; j<=Lmax; j++){
                    Array1DAddElement(X[i-1],  DefaultVal);
                }
            }
        }
        Lreq=Q;//and 0 if 0
        row=Array1DGetSubArray_byLs_PreMark(rowParam, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
        if(rowParam.size()!=0){
            for(int i=1; i<=Q; i++){
                Array2DInsToExtRowN(X, i, row[i-1], IneRowPosN);
            }
        }else{
            for(int i=1; i<=Q; i++){
                Array2DInsToExtRowN(X, i, DefaultVal, IneRowPosN);
            }
        }
    }
}
template<typename T>Array2DInsIneRow(std::vector<std::vector<T>>&X, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0,  int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    std::vector<T>row;
    T DefaultVal;
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n, Lreq;
    //if(wholeRowL==0)wholeRowL=Lmin;
    Lreq=Q;//and 0 if 0
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(std::vector<T>x, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    row=Array1DGetSubArray_byLs_PreMark(rowParam, wholeRowL, Lreq, whatFromN, QDefaultValsBefore, DefaultValParam);
    //template<typename T>Array2DInsIneRow(std::vector<std::vector<T>>&X, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
    Array2DInsIneRow(X, IneRowPosN, row, IfAfterLminIgnore0Stretch2, whatFromN, QDefaultValsBefore, DefaultValParam);
}
//del ine row
template<typename T>Array2DDelIneRow(T**&X, Array2DSize& size, int IneRowPosN, bool ifPos0IgnoreNotDelLastOfVariaNotIgnore=false){
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur, n;
    if(IneRowPosN>=1 && IneRowPosN<=Lmax){
        for(int i=1; i<=Q; i++){
            Array2DDelFromExtRowN(X, size, i, IneRowPosN);
        }
    }else if(IneRowPosN==0 && ifPos0IgnoreNotDelLastOfVariaNotIgnore==true && Lmin!=Lmax){
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            n=Lcur;
            Array1DDelElementFromN(X[i-1], n, Lcur);
            size.SetLength(n, i);
        }
    }
}
template<typename T>Array2DDelIneRow(std::vector<std::vector<T>>&X, int IneRowPosN, bool ifPos0IgnoreNotDelLastOfVariaNotIgnore=false){
    Array2DSize size;
    size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmin=size.GetMinLength(), Lmax=size.GetMaxLength(), Lcur;
    if(IneRowPosN>=1 && IneRowPosN<=Lmax){
        for(int i=1; i<=Q; i++){
            Array2DDelFromExtRowN(X, i, IneRowPosN);
        }
    }else if(IneRowPosN==0 && ifPos0IgnoreNotDelLastOfVariaNotIgnore==true && Lmin!=Lmax){
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            Array1DDelElementFromN(X[i-1], Lcur);
        }
    }
}
//Assign
template<typename T>void Array2DAssign(T**&XTo, Array2DSize& sizeTo, T**XFrom, const Array2DSize& sizeFrom){
    //void Array2DSetSize(T**&X, const Array2DSize&size1, const Array2DSize&size2, T*DfltValParam=NULL, bool PreserveVals=true)
    T*DfltValParam=NULL;
    int Q=sizeFrom.GetQExtRows(), Lcur;
    Array2DSetSize(XTo, sizeTo, sizeFrom, DfltValParam, false);
    for(int i=1; i<=Q; i++){
       Lcur=sizeFrom.GetLength(i);
       for(int j=1; j<=Lcur; j++){
          XTo[i-1][j-1]=XFrom[i-1][j-1];
       }
    }
}
template<typename T>void Array2DAssign(T**&X, Array2DSize& size, std::vector<std::vector<T>>Z){
    int Q=size.GetQExtRows(), Lcur;
    //Array2DSize  size1=GetSizeOf2DVector(X);
    T val;
    if(X!=NULL){
        for(int i=1; i<=Q; i++){
            delete[]X[i-1];
        }
        delete[]X;
        size=GetSizeOf2DVector(Z);
        Q=size.GetQExtRows();
    }
    if(X.size()!=0){
        X=new T*[Q];
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            X[i-1]=new T[Lcur];
        }
         for(int i=1; i<=Q; i++){
             Lcur=size.GetLength(i);
             for(int j=1; j<=Lcur; j++){
                 val=Z[i-1][j-1];
                 X[i-1][j-1]=val;
             }
         }
    }
}
template<typename T>void Array2DAssign(std::vector<std::vector<T>>&X, Array2DSize& size, T**Z=NULL, T*DefaultValParam=NULL){
    int Q=size.GetQExtRows(), Lcur;
    //Array2DSize  size1=GetSizeOf2DVector(X);
    T curVal, DefaultVal;
    X.clear();
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    std::vector<T>row;
    if(Z!=NULL){
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            row.clear();
            for(int j=1; j<=Lcur; j++){
                curVal=Z[i-1][j-1];
                row.push_back(curVal);
            }
            X.push_back(row);
        }
    }else{
        for(int i=1; i<=Q; i++){
            Lcur=size.GetLength(i);
            row.clear();
            for(int j=1; j<=Lcur; j++){
                curVal=DefaultVal;
                row.push_back(curVal);
            }
            X.push_back(row);
        }
    }
}
//
//get val
template<typename T> T Array2DGetVal(T**X, const Array2DSize&size, int extRowN, int ineRowN){//40
    T y;
    if(extRowN>=1 && extRowN<=size.GetQExtRows() && ineRowN>=1 && ineRowN<=size.GetLength(extRowN)){
       y=X[extRowN][ineRowN];
    }
    return y;
}
template<typename T> T* Array2DGetVal_AsPtr(T**X, const Array2DSize&size, int extRowN, int ineRowN){//40
    T y;
    if(extRowN>=1 && extRowN<=size.GetQExtRows() && ineRowN>=1 && ineRowN<=size.GetLength(extRowN)){
       y=X[extRowN][ineRowN];
    }
    return y;
}
template<typename T> T Array2DGetVal(std::vector<std::vector<T>>X, int extRowN, int ineRowN){//40
    T y;
    if(extRowN>=1 && extRowN<=X.size() && ineRowN>=1 && ineRowN<=X[extRowN-1].size){
       y=X[extRowN][ineRowN];
    }
    return y;
}
template<typename T> T* Array2DGetVal_AsPtr(std::vector<std::vector<T>>X, int extRowN, int ineRowN){//40
    T*y=NULL;
    if(extRowN>=1 && extRowN<=X.size() && ineRowN>=1 && ineRowN<=X[extRowN-1].size()){
       y=X[extRowN][ineRowN];
    }
    return y;
}
//
template<typename T> std::vector<T> Array2DGetExtRowN_AsVals(T**X, int ExtRowN){//30
    std::vector<T>y;
    int L;
    if(ExtRowN>=1 && ExtRowN<=X.size()){
        L=X[ExtRowN-1].size();
        for(int i=1; i<=L; i++){
            y.push_back(X[ExtRowN-1][i-1]);
        }
    }
    return y;
}
template<typename T> T* Array2DGetExtRowN_AsPtr(T**X, const Array2DSize&size, int ExtRowN){//30
    T*y=NULL;
    if(size.ExtRowNBelongsTo(ExtRowN)){
        y=X[ExtRowN-1];
    }
    return y;
}
template<typename T> std::vector<T> Array2DGetExtRowN(std::vector<std::vector<T>>X, int ExtRowN){//30
    std::vector<T>y;
    if(ExtRowN>=1 && ExtRowN<=X.size()){
        y=X[ExtRowN-1];
    }
    return y;
}
//transpose
template <typename T>bool SizeIsForTtanspose(std::vector<std::vector<T>>X){
    Array2DSize size=GetSizeOf2DVector(X);
    return size.IsForTranspose();
}
template<typename T>void Array2DTranspose(T**&X, Array2DSize&size){//
    T**Y=NULL;
    int Q=size.GetQExtRows(), Lmax=size.GetMaxLength(), Lmin=size.GetMinLength(), Lcur;
    //if(X!=NULL && Q>0 && L>0 && size.GetMinLength()==L){
    bool isForTranspose=size.IsForTranspose();
    if(Q>0 && Lmax>0 && Lmin>0 && isForTranspose){
    //LengthFullOfIneRowN(int N){//from start to 1st stop
        Y=new T*[Lmax];
        for(int i=1; i<=Lmax; i++){
            Lcur=size.LengthFullOfIneRowN(i);
            Y[i-1]=new T[Lcur];
        }
        //
        for(int i=1; i<=Lmax; i++){
            Lcur=size.LengthFullOfIneRowN(i);
            for(int j=1; j<=Lcur; j++){
                Y[i-1][j-1]=X[j-1][i-1];
            }
        }
        //
        for(int i=1; i<=Q; i++){
            delete[]X[i-1];
        }
        delete[]X;
        //
        X=Y;
        //
        size.Transpose();
    }
}
template<typename T>void Array2DTranspose(std::vector<std::vector<T>>&X){
    std::vector<std::vector<T>>Y;
    std::vector<T>Z;
    T val;
    Array2DSize size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows(), Lmax=size.GetMaxLength(), Lmin=size.GetMinLength(), hcur;
    bool isForTranspose=size.IsForTranspose();
    if(Q>0 && Lmax>0 && Lmin>0 && isForTranspose){
        for(int i=1; i<=Lmax; i++){
            Z.clear();
            hcur=size.LengthFullOfIneRowN(i);
            for(int j=1; j<=hcur; j++){
                val=X[j-1][i-1];
                Z.push_back(val);
            }
            Y.push_back(Z);
        }
        X=Y;
    }
    //X=Y;//may gbe this is more correct then place this operator before as is realized
}
template<typename T>void Array2DTransposeTo(std::vector<std::vector<T>>X){
    std::vector<std::vector<T>>Y;
    Y=X;
    Array2DTranspose(Y);
    return Y;
}

//Seek
template <typename T> std::vector<std::vector<int>> Array2D_SeekVal_Simply(T**X, const Array2DSize& size, const T& Val, int paramN=0){
    //std::vector<T>rowVect=Array1DAssign(row, L);
    std::vector<std::vector<int>>NsAll;
    std::vector<int>NsSnglLine;
    std::vector<int>pair;
    int Q=size.GetQExtRows(), count, N;
    int FromN=1, ToN=0;
    for(int i=1; i<=Q; i++){
        pair.clear();
        count=0;
        NsSnglLine=Array1DSeekValSimply(X[i-1], Val, size.GetLength(i), 1, 0, paramN);
        count=NsSnglLine.size();
        if(count>0){
            for(int j=1; j<=count; j++){
                N=NsSnglLine[j-1];
                pair.push_back(i);
                pair.push_back(N);
                NsAll.push_back(pair);
            }
        }
    }
    return NsAll;
}

template <typename T> std::vector<std::vector<int>> Array2D_SeekExtRow_Simply(T**X, const Array2DSize& size, T*row, int L, int paramN=0){
    std::vector<T>rowVect=Array1DAssign(row, L);
    std::vector<std::vector<int>>NsAll;
    std::vector<int>NsSnglLine;
    std::vector<int>pair;
    int Q=size.GetQExtRows(), count, N;
    int FromN=1, ToN=0;
    for(int i=1; i<=Q; i++){
        pair.clear();
        count=0;
        NsSnglLine=Array1DSeekSubArraySimply(X[i-1], row, size.GetLength(i), size.GetLength(i-1), L, FromN, ToN, paramN);
        count=NsSnglLine.size();
        if(count>0){
            for(int j=1; j<=count; j++){
                N=NsSnglLine[j-1];
                pair.push_back(i);
                pair.push_back(N);
                NsAll.push_back(pair);
            }
        }
    }
    return NsAll;
}
template <typename T> std::vector<std::vector<int>> Array2D_SeekExtRow_Simply(T**X, const Array2DSize& size, std::vector<T>row, int paramN=0){
    Array2D_SeekExtRow(row.data(), row.size(), paramN);
}


template <typename T>bool Array2D_Arrs2ndIsAtPosIn1st(T**Where, const Array2DSize& sizeWhere, T**What, const Array2DSize& sizeWhat, int ExtRowN, int IneRowN, bool IsTransposed=false, bool EachExtRowIsReversed=false){
    int whereQ=sizeWhere.GetQExtRows(), whatQ=sizeWhat.GetQExtRows(), whereL, whatL, whereH, whatH, whereLcur, whatLcur, whereExtRowN, whereIneRowN, whatExtRowN, whatIneRowN;
    bool verdict=true;
    if(IsTransposed==false){
        if(ExtRowN+whatQ>=whereQ){
            verdict=false;
        }else{
            if(EachExtRowIsReversed==false){
                // 11 12 13
                // 21 22
                // 31 32 33
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereExtRowN=ExtRowN+whatExtRowN-1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    whatL=sizeWhat.GetLength(whatExtRowN);
                    if(IneRowN-1+whatL>whereL){
                        verdict=false;
                    }
                }
                if(!verdict==false){
                    for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                        whereExtRowN=ExtRowN+whatExtRowN-1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        whatL=sizeWhat.GetLength(whatExtRowN);
                        for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                            whereIneRowN=IneRowN+whatIneRowN-1;
                            if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                                verdict=false;
                            }
                        }
                    }
                }
            }else{//EachExtRowIsReversed==true
                // 13 12 11
                //    22 21
                // 33 32 31
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereExtRowN=ExtRowN+whatExtRowN-1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    whatL=sizeWhat.GetLength(whatExtRowN);
                    if(IneRowN-whatL+1<1){
                        verdict=false;
                    }
                }
                if(!verdict==false){
                    for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                        whereExtRowN=ExtRowN+whatExtRowN-1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        whatL=sizeWhat.GetLength(whatExtRowN);
                        for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                            whereIneRowN=IneRowN-whatIneRowN+1;
                            if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                                verdict=false;
                            }
                        }
                    }
                }
            }
        }
    }else{//transposed //task s'harder
        if(EachExtRowIsReversed==false){
            // 11 21 31
            // 12 22 32
            // 13    33
            for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                whereIneRowN=IneRowN+whatExtRowN-1;
                whatL=sizeWhat.GetLength(whatExtRowN);
                for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                    whereExtRowN=ExtRowN+whatIneRowN-1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    if(whereExtRowN>=1 && whereExtRowN<=whereQ && whereIneRowN>=1 &&whereIneRowN<=whereL){
                        //NOp
                    }else{
                        verdict=false;
                    }
                }
            }
            if(!verdict==false){
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereIneRowN=IneRowN+whatExtRowN-1;
                    whatL=sizeWhat.GetLength(whatExtRowN);
                    for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                        whereExtRowN=ExtRowN+whatIneRowN-1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                            verdict=false;
                        }
                    }
                }
            }
        }else{
            // 13    33
            // 12 22 32
            // 11 21 31
            for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                whereIneRowN=IneRowN+whatExtRowN-1;
                whatL=sizeWhat.GetLength(whatExtRowN);
                for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                    whereExtRowN=ExtRowN-whatIneRowN+1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    if(whereExtRowN>=1 && whereExtRowN<=whereQ && whereIneRowN>=1 &&whereIneRowN<=whereL){
                        //NOp
                    }else{
                        verdict=false;
                    }
                }
            }
            if(!verdict==false){
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereIneRowN=IneRowN+whatExtRowN-1;
                    whatL=sizeWhat.GetLength(whatExtRowN);
                    for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                        whereExtRowN=ExtRowN-whatIneRowN+1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                            verdict=false;
                        }
                    }
                }
            }
        }
    }
    return verdict;
}
template <typename T>bool Array2D_Arrs2ndIsAtPosIn1st(std::vector<std::vector<T>>Where,  std::vector<std::vector<T>>What, int ExtRowN, int IneRowN, bool IsTransposed=false, bool EachExtRowIsReversed=false){
    Array2DSize sizeWhere=GetSizeOf2DVector(Where), sizeWhat=GetSizeOf2DVector(What);
    int whereQ=sizeWhere.GetQExtRows(), whatQ=sizeWhat.GetQExtRows(), whereL, whatL, whereH, whatH, whereLcur, whatLcur, whereExtRowN, whereIneRowN, whatExtRowN, whatIneRowN;
    bool verdict=true;
    if(IsTransposed==false){
        if(ExtRowN+whatQ>=whereQ){
            verdict=false;
        }else{
            if(EachExtRowIsReversed==false){
                // 11 12 13
                // 21 22
                // 31 32 33
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereExtRowN=ExtRowN+whatExtRowN-1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    whatL=sizeWhat.GetLength(whatExtRowN);
                    if(IneRowN-1+whatL>whereL){
                        verdict=false;
                    }
                }
                if(!verdict==false){
                    for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                        whereExtRowN=ExtRowN+whatExtRowN-1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        whatL=sizeWhat.GetLength(whatExtRowN);
                        for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                            whereIneRowN=IneRowN+whatIneRowN-1;
                            if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                                verdict=false;
                            }
                        }
                    }
                }
            }else{//EachExtRowIsReversed==true
                // 13 12 11
                //    22 21
                // 33 32 31
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereExtRowN=ExtRowN+whatExtRowN-1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    whatL=sizeWhat.GetLength(whatExtRowN);
                    if(IneRowN-whatL+1<1){
                        verdict=false;
                    }
                }
                if(!verdict==false){
                    for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                        whereExtRowN=ExtRowN+whatExtRowN-1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        whatL=sizeWhat.GetLength(whatExtRowN);
                        for(whatIneRowN=1; whatIneRowN<=whatL; whatIneRowN++){
                            whereIneRowN=IneRowN-whatIneRowN+1;
                            if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                                verdict=false;
                            }
                        }
                    }
                }
            }
        }
    }else{//transposed //task s'harder
        if(EachExtRowIsReversed==false){
            // 11 21 31
            // 12 22 32
            // 13    33
            for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                whereIneRowN=IneRowN+whatExtRowN-1;
                for(whatIneRowN=1; whatIneRowN<=whatQ; whatIneRowN++){
                    whereExtRowN=ExtRowN+whatIneRowN-1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    if(whereExtRowN>=1 && whereExtRowN<=whereQ && whereIneRowN>=1 &&whereIneRowN<=whereL){
                        verdict=false;
                    }
                }
            }
            if(!verdict==false){
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereIneRowN=IneRowN+whatExtRowN-1;
                    for(whatIneRowN=1; whatIneRowN<=whatQ; whatIneRowN++){
                        whereExtRowN=ExtRowN+whatIneRowN-1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                            verdict=false;
                        }
                    }
                }
            }
        }else{
            // 13    33
            // 12 22 32
            // 11 21 31
            for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                whereIneRowN=IneRowN+whatExtRowN-1;
                for(whatIneRowN=1; whatIneRowN<=whatQ; whatIneRowN++){
                    whereExtRowN=ExtRowN-whatIneRowN+1;
                    whereL=sizeWhere.GetLength(whereExtRowN);
                    if(whereExtRowN>=1 && whereExtRowN<=whereQ && whereIneRowN>=1 &&whereIneRowN<=whereL){
                        verdict=false;
                    }
                }
            }
            if(!verdict==false){
                for(whatExtRowN=1; whatExtRowN<=whatQ; whatExtRowN++){
                    whereIneRowN=IneRowN+whatExtRowN-1;
                    for(whatIneRowN=1; whatIneRowN<=whatQ; whatIneRowN++){
                        whereExtRowN=ExtRowN-whatIneRowN+1;
                        whereL=sizeWhere.GetLength(whereExtRowN);
                        if(Where[whereExtRowN-1][whereIneRowN-1]!=What[whatExtRowN-1][whatIneRowN-1]){
                            verdict=false;
                        }
                    }
                }
            }
        }
    }
    return verdict;
}

template <typename T> std::vector<std::vector<int>> Array2D_SeekArrs2ndIn1st(T**Where, const Array2DSize& sizeWhere, T**What, const Array2DSize& sizeWhat, bool IsTransposed=false, bool EachExtRowIsReversed=false){
    std::vector<std::vector<int>>Ns;
    std::vector<int>Coords;
    bool isPresentHere;
    int whereQ=sizeWhere.GetQExtRows(), Lcur;
    for(int ExtRowN=1; ExtRowN<=whereQ; ExtRowN++){
        Lcur=sizeWhere.GetLength(ExtRowN);
        for(int IneRowN=1; IneRowN<=Lcur; IneRowN++){
            isPresentHere=Array2D_Arrs2ndIsAtPosIn1st(Where, sizeWhere, What, sizeWhat, ExtRowN, IneRowN, IsTransposed, EachExtRowIsReversed);
            if(isPresentHere){
                Coords.clear();
                Coords.push_back(ExtRowN);
                Coords.push_back(IneRowN);
                Ns.push_back(Coords);
            }
        }
    }
    return Ns;
}
template <typename T> std::vector<std::vector<int>> Array2D_SeekArrs2ndIn1st(std::vector<std::vector<T>>Where,  std::vector<std::vector<T>>What, bool IsTransposed=false, bool EachExtRowIsReversed=false){
    Array2DSize sizeWhere=GetSizeOf2DVector(Where), sizeWhat=GetSizeOf2DVector(What);
    std::vector<std::vector<int>>Ns;
    std::vector<int>Coords;
    bool isPresentHere;
    int whereQ=sizeWhere.GetQExtRows(), Lcur;
    for(int ExtRowN=1; ExtRowN<=whereQ; ExtRowN++){
        Lcur=sizeWhere.GetLength(ExtRowN);
        for(int IneRowN=1; IneRowN<=Lcur; IneRowN++){
            //isPresentHere=Array2D_Arrs2ndIsAtPosIn1st(Where, sizeWhere, What, sizeWhat, ExtRowN, IneRowN, IsTransposed, EachExtRowIsReversed);
            isPresentHere=Array2D_Arrs2ndIsAtPosIn1st(Where, What, ExtRowN, IneRowN, IsTransposed, EachExtRowIsReversed);
            if(isPresentHere){
                Coords.clear();
                Coords.push_back(ExtRowN);
                Coords.push_back(IneRowN);
                Ns.push_back(Coords);
            }
        }
    }
    return Ns;
}


template <typename T> std::vector<std::vector<int>> Array2D_SeekIneRow_Simply(T**X, const Array2DSize& size, T*row, int L, int paramN=0){
    std::vector<std::vector<T>>data;
    Array2DAssign(data, L, row, true);

}

template <typename T> std::vector<std::vector<T>> Array2DExtractSuccOfExtRowsByLs(T**X1, const Array2DSize& size1, T DefaultValParam, int QDfltBefore=0, int QRec=0, int FromN=1, int DfltRowL_ETZero0_ETLmax1=1){
    std::vector<std::vector<T>>R;
    std::vector<T>row;
    T DefaultVal, curVal;
    TDataShiftParams ShiftParams(FromN, QReq, QDfltBefore);
    int QExtRows=size1.GetQExtRows(), Lmax=size1.GetMaxLength(), ownN1=ShiftParams.GetOwnN1Own(QExtRows), ownN2=ShiftParams.GetOwnN2Own(QExtRows), pre2=ShiftParams.GetPreN2(QExtRows),
        postN1=ShiftParams.GetPostN1(), postN2=ShiftParams.GetPostN2(), curL;
    if(FromN<0){
       FromN-=(QExtRows+1);
    }
    //if(DefaultValParam!=NULL){
    //    DefaultVal=(*(DefaultValParam));
    //}
    DefaultVal=DefaultValParam;
    if(FromN>0){
        if(preN2>0){
            if(DfltRowL_ETZero0_ETLmax1==0){
                for(int i=1; i<=preN2; i++){
                    row.clear;
                    R.push_back(row);
                }
            }else if(DfltRowL_ETZero0_ETLmax1==1){
                for(int i=1; i<=preN2; i++){
                    row.clear;
                    for(int j=1; j<=Lmax; j++){
                        row.push_back(DefaultVal);
                    }
                    R.push_back(row);
                }
            }
        }
        if(ownN2>0){
            for(int i=ownN1; i<=ownN2; i++){
                row.clear;
                curL=size1.GetLength(i);
                for(int j=1; j<=curL; j++){
                    curVal=X[i-1][j-1];
                    row.push_back(curVal);
                }
                R.push_back(row);
            }
        }
        if(postN2>0){
            if(DfltRowL_ETZero0_ETLmax1==0){
                for(int i=postN1; i<=postN2; i++){
                    row.clear;
                    R.push_back(row);
                }
            }else if(DfltRowL_ETZero0_ETLmax1==1){
                for(int i=postN1; i<=postN2; i++){
                    row.clear;
                    for(int j=1; j<=Lmax; j++){
                        row.push_back(DefaultVal);
                    }
                    R.push_back(row);
                }
            }
        }
    }
    return R;
}

template <typename T> std::vector<std::vector<T>> Array2DExtractSuccOfExtRowsByLs(std::vector<std::vector<T>>X1, T DefaultValParam, int QDfltBefore=0, int QRec=0, int FromN=1, int DfltRowL_ETZero0_ETLmax1=1){
    Array2DSize size1=GetSizeOf2DVector(X1);
    std::vector<std::vector<T>>R;
    std::vector<T>row;
    T DefaultVal, curVal;
    TDataShiftParams ShiftParams(FromN, QReq, QDfltBefore);
    int QExtRows=size1.GetQExtRows(), Lmax=size1.GetMaxLength(), ownN1=ShiftParams.GetOwnN1Own(QExtRows), ownN2=ShiftParams.GetOwnN2Own(QExtRows), pre2=ShiftParams.GetPreN2(QExtRows),
        postN1=ShiftParams.GetPostN1(), postN2=ShiftParams.GetPostN2(), curL;
    if(FromN<0){
       FromN-=(QExtRows+1);
    }
    //if(DefaultValParam!=NULL){
    //    DefaultVal=(*(DefaultValParam));
    //}
    DefaultVal=DefaultValParam;
    if(FromN>0){
        if(preN2>0){
            if(DfltRowL_ETZero0_ETLmax1==0){
                for(int i=1; i<=preN2; i++){
                    row.clear;
                    R.push_back(row);
                }
            }else if(DfltRowL_ETZero0_ETLmax1==1){
                for(int i=1; i<=preN2; i++){
                    row.clear;
                    for(int j=1; j<=Lmax; j++){
                        row.push_back(DefaultVal);
                    }
                    R.push_back(row);
                }
            }
        }
        if(ownN2>0){
            for(int i=ownN1; i<=ownN2; i++){
                row.clear;
                curL=size1.GetLength(i);
                for(int j=1; j<=curL; j++){
                    curVal=X[i-1][j-1];
                    row.push_back(curVal);
                }
                R.push_back(row);
            }
        }
        if(postN2>0){
            if(DfltRowL_ETZero0_ETLmax1==0){
                for(int i=postN1; i<=postN2; i++){
                    row.clear;
                    R.push_back(row);
                }
            }else if(DfltRowL_ETZero0_ETLmax1==1){
                for(int i=postN1; i<=postN2; i++){
                    row.clear;
                    for(int j=1; j<=Lmax; j++){
                        row.push_back(DefaultVal);
                    }
                    R.push_back(row);
                }
            }
        }
    }
    return R;
}

template <typename T> std::vector<std::vector<T>> Array2DBExtractSuccOfExtRowsByLs(T**X1, const Array2DSize& size1, T*DefaultValParam=NULL, int QDfltBefore=0, int QRec=0, int FromN=1, int DfltRowL_ETZero0_ETLmax1=1){
    std::vector<std::vector<T>>R;
    T DefaultVal;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    R=Array2DExtractSuccOfExtRowsByLs(X1, size1, DefaultVal, QDfltBefore, QRec, FromN, DfltRowL_ETZero0_ETLmax1);
    return R;
}

template <typename T> std::vector<std::vector<T>> Array2DExtractSuccOfExtRowsByLs(std::vector<std::vector<T>>X1, T*DefaultValParam=NULL, int QDfltBefore=0, int QRec=0, int FromN=1, int DfltRowL_ETZero0_ETLmax1=1){
    std::vector<std::vector<T>>R;
    T DefaultVal;
    if(DefaultValParam!=NULL){
        DefaultVal=(*(DefaultValParam));
    }
    R=Array2DExtractSuccOfExtRowsByLs(X1, DefaultVal, QDfltBefore, QRec, FromN, DfltRowL_ETZero0_ETLmax1);
    return R;
}

template <typename T>std::vector<std::vector<T>> Array2DConcatAdding(std::vector<std::vector<T>>X1, std::vector<std::vector<T>>X2, T DefaultValParam, int shiftVal=0, bool Rect=true, int QReq=0, int FromN=1, int QDfltBefore, int DfltRowL_ETZero0_ETLmax1=1){
    Array2DSize size1=GetSizeOf2DVector(X1), size2=GetSizeOf2DVector(X2), size2fact, size3;
    std::vector<std::vector<T>> X2fact, X3;
    std::vector<Int2DVectorOfSizeOrCoords>Ns1OfData1, Ns1OfData2;
    T defaultVal=DefaultValParam, curVal;
    //template <typename T> std::vector<std::vector<T>> Array2DExtractSuccOfExtRowsByLs(std::vector<std::vector<T>>X1, T DefaultValParam, int QDfltBefore=0, int QRec=0, int FromN=1, int DfltRowL_ETZero0_ETLmax1=1){
    X2fact=                                             Array2DExtractSuccOfExtRowsByLs(                           X2,   DefaultValParam,     QDfltBefore,       QRec,       FromN,       DfltRowL_ETZero0_ETLmax1=1);
    size2fact=GetSizeOf2DVector(X2);
    size3=Array2DSize_ConcatAdding(size1, size2,Ns1OfData1, Ns1OfData2, shiftVal, FromN, QReq, QDfltBefore, Rect);
    Array2DSetSize(X3, size3, &DefaultValParam);
    int QE1=size1.GetQExtRows(), QE2=size2.GetQExtRows(), QE2fact=size2fact.GetQExtRows(), L1, L2, ERN, IRN;
    for(int i=1; i<=QE1; i++){
        L1=size1.GetLength(i);
        for(int j=1; j<=L1; j++){
            curVal=X1[i-1][j-1];
            ERN=Ns1OfData1[i-1].d1;
            IRN=Ns1OfData1[i-1].d2;
            X3[ERN-1][IRN-1]=curVal;
        }
    }
    for(int i=1; i<=QE2fact; i++){
        L2=size2fact.GetLength(i);
        for(int j=1; j<=L2; j++){
            curVal=X2fact[i-1][j-1];
            ERN=Ns1OfData2[i-1].d1;
            IRN=Ns1OfData2[i-1].d2;
            X3[ERN-1][IRN-1]=curVal;
        }
    }
    return X3;
}

template <typename T>std::vector<std::vector<T>> Array2DConcatStretching(std::vector<std::vector<T>>X1, std::vector<std::vector<T>>X2, T DefaultValParam, int shiftVal=0, bool Rect=true, int QReq=0, int FromN=1, int QDfltBefore, int DfltRowL_ETZero0_ETLmax1=1){
    Array2DSize size1=GetSizeOf2DVector(X1), size2=GetSizeOf2DVector(X2), size2fact, size3;
    std::vector<std::vector<T>> X2fact, X3;
    std::vector<Int2DVectorOfSizeOrCoords>Ns1OfData1, Ns1OfData2;
    T defaultVal=DefaultValParam, curVal;
    //template <typename T> std::vector<std::vector<T>> Array2DExtractSuccOfExtRowsByLs(std::vector<std::vector<T>>X1, T DefaultValParam, int QDfltBefore=0, int QRec=0, int FromN=1, int DfltRowL_ETZero0_ETLmax1=1){
    X2fact=                                             Array2DExtractSuccOfExtRowsByLs(                           X2,   DefaultValParam,     QDfltBefore,       QRec,       FromN,       DfltRowL_ETZero0_ETLmax1=1);
    size2fact=GetSizeOf2DVector(X2);
    //void Array2DSize_ConcatAdding(const Array2DSize& size1, const Array2DSize& size2, Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ=0, int FromN=1, int QReq=0, int QDfltBefore=0, bool SetRect=true);
    //void Array2DSize_ConcatStretching(const Array2DSize& size1, const Array2DSize& size2,  Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ=0, int FromN=1, int QDfltBefore=0, bool Stretch1ToMax=true, bool SetRect=true);
    size3= Array2DSize_ConcatStretching(                   size1,                    size2,               size3,                                        Ns1OfData1,                                        Ns1OfData2,     shiftQ,       FromN,       QDfltBefore,        Stretch1ToMax,           SetRect);
    Array2DSetSize(X3, size3, &DefaultValParam);
    int QE1=size1.GetQExtRows(), QE2=size2.GetQExtRows(), QE2fact=size2fact.GetQExtRows(), L1, L2, ERN, IRN;
    for(int i=1; i<=QE1; i++){
        L1=size1.GetLength(i);
        for(int j=1; j<=L1; j++){
            curVal=X1[i-1][j-1];
            ERN=Ns1OfData1[i-1].d1;
            IRN=Ns1OfData1[i-1].d2;
            X3[ERN-1][IRN-1]=curVal;
        }
    }
    for(int i=1; i<=QE2fact; i++){
        L2=size2fact.GetLength(i);
        for(int j=1; j<=L2; j++){
            curVal=X2fact[i-1][j-1];
            ERN=Ns1OfData2[i-1].d1;
            IRN=Ns1OfData2[i-1].d2;
            X3[ERN-1][IRN-1]=curVal;
        }
    }
    return X3;
}

//-------------------------------------------------
template <typename T>void Arr1DStdCOut(T*X, int L, QString delim="; ", bool useBrackets=true){
    if(useBrackets) std::cout<<"[";
    for(int i=1; i<=L-1; i++){
        std::cout<<X[i-1];
        std::cout<<delim.toStdString().c_str();
    }
    std::cout<<X[L-1];
    if(useBrackets)std::cout<<"]";
}
template <typename T>void Arr1DStdCOut(std::vector<T>X, int L, QString delim="; ", bool useBrackets=true){
    if(useBrackets) std::cout<<"[";
    for(int i=1; i<=L-1; i++){
        std::cout<<X[i-1];
        std::cout<<delim.toStdString().c_str();
    }
    std::cout<<X[L-1];
    if(useBrackets)std::cout<<"]";
}
//------------
template <typename T>void Arr2DStdCOut2D(T**X, const Array2DSize size, QString delimElem="; ", QString delimLines="; ", bool useBrackets=true){
    int Q=size.GetQExtRows();
    size.ShowToConsole();
    if(useBrackets) std::cout<<"[";
    Arr1DStdCOut(X[1-1], size.GetLength(1), delimElem, useBrackets);
    std::cout<<delimLines.toStdString().c_str();
    std::cout<<std::endl;
    for(int i=2; i<=Q-1; i++){
        //if(useBrackets && i>1)std::cout<<" ";
        if(useBrackets)std::cout<<" ";
        Arr1DStdCOut(X[i-1], size.GetLength(i), delimElem, useBrackets);
        std::cout<<delimLines.toStdString().c_str();
        std::cout<<std::endl;
    }
    if(useBrackets)std::cout<<" ";
    Arr1DStdCOut(X[Q-1], size.GetLength(Q), delimElem, useBrackets);
    if(useBrackets)std::cout<<"]";
    std::cout<<std::endl;
}
template <typename T>void Arr2DStdCOut2D(std::vector<std::vector<T>>X, QString delimElem="; ", QString delimLines="; ", bool useBrackets=true){
    Array2DSize size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows();
    size.ShowToConsole();
    if(useBrackets) std::cout<<"[";
    Arr1DStdCOut(X[1-1], size.GetLength(1), delimElem, useBrackets);
    std::cout<<delimLines.toStdString().c_str();
    std::cout<<std::endl;
    for(int i=2; i<=Q-1; i++){
        //if(useBrackets && i>1)std::cout<<" ";
        if(useBrackets)std::cout<<" ";
        Arr1DStdCOut(X[i-1], size.GetLength(i), delimElem, useBrackets);
        std::cout<<delimLines.toStdString().c_str();
        std::cout<<std::endl;
    }
    if(useBrackets)std::cout<<" ";
    Arr1DStdCOut(X[Q-1], size.GetLength(Q), delimElem, useBrackets);
    if(useBrackets)std::cout<<"]";
    std::cout<<std::endl;
}
template <typename T>void Arr2DStdCOut1D(T**X, const Array2DSize size, QString delimElem=", ", QString delimLines="; ", bool useBrackets=true){
    int Q=size.GetQExtRows();
    if(useBrackets) std::cout<<"[";
    for(int i=1; i<=Q-1; i++){
        Arr1DStdCOut(X[i-1], size.GetLength(i), delimElem, useBrackets);
        std::cout<<delimLines.toStdString().c_str();
    }
    Arr1DStdCOut(X[Q-1], size.GetLength(Q), delimElem, useBrackets);
    if(useBrackets)std::cout<<"]";
}
template <typename T>void Arr2DStdCOut1D(std::vector<std::vector<T>>X,  QString delimElem=", ", QString delimLines="; ", bool useBrackets=true){
     Array2DSize size=GetSizeOf2DVector(X);
    int Q=size.GetQExtRows();
    if(useBrackets) std::cout<<"[";
    for(int i=1; i<=Q-1; i++){
        Arr1DStdCOut(X[i-1], size.GetLength(i), delimElem, useBrackets);
        std::cout<<delimLines.toStdString().c_str();
    }
    Arr1DStdCOut(X[Q-1], size.GetLength(Q), delimElem, useBrackets);
    if(useBrackets)std::cout<<"]";
}

//=== wa2D arr === wi 2D arrbased on 1D ========================================================================



#endif // MYARRAYLIB1_H
