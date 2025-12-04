#include "myarraylib.h"

//MyArrayLib::MyArrayLib()
//{
//
//}

// =======================================================================================================

std::vector<double>NumbersSubRow(std::vector<double> x, int LreqGiven, int FromN, int QDefaultBefore, double DefaultValParam){
    std::vector<double> R;
    //double*DefaultVal=new double;
    //*DefaultVal=DefaultValParam;
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(std::vector<T>x, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    //R= Array1DGetSubArray_byLs_PreMark(x, Lreq, FromN, QDefaultBefore, DefaultVal);
    //delete DefaultVal;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vCycls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lold, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lold=x.size();
    double CurVal;
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, LreqGiven, FromN, QDefaultBefore);
    if(preN1_>0){
        for(int i=preN1_; i<=preN2_; i++){
            R.push_back(DefaultValParam);
        }
    }
    if(ownN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurVal=x.at(i-1);
            R.push_back(CurVal);
        }
    }
    if(postN1>0){
        for(int i=postN1; i<=postN2_; i++){
            R.push_back(DefaultValParam);
        }
    }
    return R;
}

std::vector<int>NumbersSubRow(std::vector<int> x, int LreqGiven, int FromN, int QDefaultBefore, int DefaultValParam){
    std::vector<int> R;
    int CurVal;
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lold=x.size();
    //int, LreqGiven=0, whatFromN=0, QDefaultValuesBefore=0;
    //int*DefaultVal=new int;
    //*DefaultVal=DefaultValParam;
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(std::vector<T>x, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    //R= Array1DGetSubArray_byLs_PreMark(x,  Lreq, FromN, QDefaultBefore, DefaultVal);
    //delete DefaultVal;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vCycls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lold, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
    Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, LreqGiven, FromN, QDefaultBefore);
    if(preN1_>0){
        for(int i=preN1_; i<=preN2_; i++){
            R.push_back(DefaultValParam);
        }
    }
    if(ownN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurVal=x.at(i-1);
            R.push_back(CurVal);
        }
    }
    if(postN1>0){
        for(int i=postN1; i<=postN2_; i++){
            R.push_back(DefaultValParam);
        }
    }
    return R;
}

//===================================================================================================

Int2DVectorOfSizeOrCoords::Int2DVectorOfSizeOrCoords(int d1, int d2){
    this->d1=d1; this->d2=d2;
}

//---------------------------------------------------------------------------------------------------

Array2DSize::Array2DSize(){
    this->Construct();
}
Array2DSize::Array2DSize(const Array2DSize&obj){
    this->Construct();
    this->Assign(obj);
}
Array2DSize::Array2DSize(int QExtRows, int  IneRowsLength, bool isNotVaria){
    this->Construct();
    this->QExtRows=QExtRows;
    if(isNotVaria){
        this->IneRowsLength=IneRowsLength;
        this->Ls=NULL;
    }else{
        this->Ls=new int[this->QExtRows];
        for(int i=1; i<=this->QExtRows; i++){
             this->Ls[i-1]=IneRowsLength;
        }
        this->IneRowsLength=0;
    }
}
Array2DSize::Array2DSize(int QExtRows, int*Ls){//, int isNotVariaAndSetByMin1Max2){
    this->Construct();
    this->QExtRows=QExtRows;
    this->IneRowsLength=0;
    this->Ls=new int[this->QExtRows];
    if(Ls!=NULL){
        for(int i=1; i<=this->QExtRows; i++){
            this->Ls[i-1]=Ls[i-1];
        }
    }
}
Array2DSize Array2DSize::operator =(const Array2DSize&obj){
    this->Assign(obj);
    return *this;
}
Array2DSize::~Array2DSize(){
    this->SetNull();
}
void Array2DSize::Assign(const Array2DSize&obj){
    this->SetNull();
    this->QExtRows=obj.QExtRows;
    if(obj.Ls!=NULL){
        this->IneRowsLength=0;
        if(this->Ls!=NULL) delete [] this->Ls;
        this->Ls=new int[obj.QExtRows];
        for(int i=1; i<=obj.QExtRows; i++){
            this->Ls[i-1]=obj.Ls[i-1];
        }
    }else{
        if(this->Ls!=NULL) delete [] this->Ls;
        this->Ls=NULL;
        this->IneRowsLength=obj.IneRowsLength;
    }
    this->QExtRows=obj.QExtRows;
}
void Array2DSize::Construct(){
    this->Ls=NULL;
    this->IneRowsLength=0;
    this->QExtRows=0;
}
void Array2DSize::SetNull(){
    if(this->Ls!=NULL){
        delete[]this->Ls;
    }
    this->Ls=NULL;
    this->IneRowsLength=0;
    this->QExtRows=0;
}
void Array2DSize::SetOne(bool isVaria){
    this->SetNull();
    this->QExtRows=1;
    if(isVaria==false){
        this->IneRowsLength=1;
    }else{
        this->Ls=new int(1);
        this->Ls[1-1]=1;
    }
}
bool Array2DSize::ExtRowNBelongsTo(int extRowN)const{return (extRowN>=1 && extRowN<=this->QExtRows);}
bool Array2DSize::PosBelongsTo(int extRowN, int ineRowN){
    return (this->ExtRowNBelongsTo(extRowN) && ineRowN>=1 && ineRowN<=this->GetLength(extRowN));
}

void Array2DSize::Set(int QExtRows, int IneRowsLength, bool preserveTypeIfVaria){
    if(this->Ls!=NULL){
        if(preserveTypeIfVaria){
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=IneRowsLength;
            }
        }else{
            this->SetNull();
            this->IneRowsLength=IneRowsLength;
        }
    }else{
         this->IneRowsLength=IneRowsLength;
    }
    this->QExtRows=QExtRows;
}
void Array2DSize::Set(int QExtRows, int*Ls){
    if(Ls!=NULL){
        this->SetNull();
        this->Ls=new int[QExtRows];
        for(int i=1; i<=QExtRows; i++){
            this->Ls[i-1]=Ls[i-1];
        }
        this->QExtRows=QExtRows;
    }
}
void Array2DSize::Set1ExtRowVaria(int L){
    this->SetNull();
    this->QExtRows=1;
    this->Ls=new int[1];
    this->Ls[1-1]=L;
    this->IneRowsLength=0;
}
void Array2DSize::SetVaria(int QExtRows, int IneRowsLength){
    this->SetNull();
    this->QExtRows=QExtRows;
    this->IneRowsLength=0;
    this->Ls=new int[this->QExtRows];
    for(int i=1; i<=this->QExtRows; i++){
        this->Ls[i-1]=IneRowsLength;
    }
}
void Array2DSize::ConvertToRectIfAllLengthesAreEqual(){
    int mn=this->GetMinLength(), mx=this->GetMaxLength();
    if(mn=mx){
        delete[]this->Ls;
        this->Ls=NULL;
        this->IneRowsLength=mn;
    }
}

/*void Array2DSize::Add(int L, int ifConstAndNotEqual_Ignore0AddExisting1SetAll2){
    if(this->Ls!=NULL){
        Array1DAddElement(this->Ls, this->QExtRows, L);
    }else{
        if(ifConstAndNotEqual_Ignore0AddExisting1SetAll2==2){
            this->IneRowsLength=L;
        }
        if(ifConstAndNotEqual_Ignore0AddExisting1SetAll2==1 || ifConstAndNotEqual_Ignore0AddExisting1SetAll2==2){
            this->QExtRows+=1;
        }
    }
}
void Array2DSize::Ins(int N, int L){

}*/
void  Array2DSize::AddExt(int L){
    int LBefore=this->GetLength(this->GetQExtRows());
    if(L==0) L=LBefore;
    if(this->Ls!=NULL){
        Array1DAddElement(this->Ls, this->QExtRows, L);
    }else{
        if(L!=this->IneRowsLength){
            this->Ls=new int[this->QExtRows+1];
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=this->IneRowsLength;
            }
            this->Ls[this->QExtRows+1-1]=L;
            this->IneRowsLength=0;
        }
        this->QExtRows+=1;
    }
}
void  Array2DSize::InsExt(int N, int L){
    int LBefore=this->GetLength(this->QExtRows);
    if(N==0) N=this->QExtRows;
    if(L==0) L=LBefore;
    if(this->Ls!=NULL){
        Array1DInsElementToN(this->Ls, this->QExtRows, N, L);
    }else{
        if(L!=this->IneRowsLength){
            this->Ls=new int[this->QExtRows+1];
            for(int i=1; i<=N-1; i++){
                this->Ls[i-1]=this->IneRowsLength;
            }
            this->Ls[N-1]=L;
            for(int i=N+1; i<=this->QExtRows; i++){
                this->Ls[i-1]=this->IneRowsLength;
            }
            this->Ls[this->QExtRows+1-1]=L;
            this->IneRowsLength=0;
        }
        this->QExtRows+=1;
    }
}

void Array2DSize::DelExt(int N){
    if(this->ExtRowNBelongsTo(N)){
        if(this->Ls!=NULL){
            Array1DDelElementFromN(this->Ls, this->QExtRows, N);
        }
        //this->QExtRows-=1;//no need: Del mut l'QE
        if(this->QExtRows==0)this->IneRowsLength=0;//better let it be
    }
}
//void  Array2DSize::DelIne(int N){
//    int minL=this->GetMinLength();
//    if(N<1) N=N+minL;
//    if(N>=1 && N<=minL){
//        if(this->Ls!=NULL){
//            for(int i=1; i<=this->QExtRows; i++){
//                this->Ls[i-1]-=1;
//            }
//        }else{
//            this->IneRowsLength-=1;
//        }
//    }
//}
void  Array2DSize::DelIneRow(){
    int minL=this->GetMinLength();
    if(this->Ls!=NULL){
        for(int i=1; i<=this->QExtRows; i++){
            this->Ls[i-1]-=1;
        }
    }else{
        this->IneRowsLength-=1;
    }
}
void  Array2DSize::AddOrInsIneRow(){
    if(this->Ls!=NULL){
        for(int i=1; i<=this->QExtRows; i++){
            this->Ls[i-1]+=1;
        }
    }else{
        this->IneRowsLength+=1;
    }
}
//void  Array2DSize::InsIne(int N){
//    int minL=this->GetMinLength();
//    if(N<1) N=N+minL;
//    if(N>=1 && N<=minL){
//        if(this->Ls!=NULL){
//            for(int i=1; i<=this->QExtRows; i++){
//                this->Ls[i-1]+=1;
//            }
//        }else{
//            this->IneRowsLength+=1;
//        }
//    }
//}
//void  Array2DSize::AddIne(){
//    int minL=this->GetMinLength();
//    if(N<1) N=N+minL;
//    if(N>=1 && N<=minL){
//        if(this->Ls!=NULL){
//            for(int i=1; i<=this->QExtRows; i++){
//                this->Ls[i-1]+=1;
//            }
//        }else{
//            this->IneRowsLength+=1;
//        }
//    }
//}

/*void Array2DSize::AddOrInsTo(int L, int N_0ToAllPreserveType_GTT0AndMakeVaria){
    int curL;
    if(this->ExtRowNBelongsTo(N_0ToAllPreserveType_GTT0AndMakeVaria)){
        if(N_0ToAllPreserveType_GTT0AndMakeVaria>0){
            curL=this->GetLength(N_0ToAllPreserveType_GTT0AndMakeVaria);
            this->SetLength((curL+L), N_0ToAllPreserveType_GTT0AndMakeVaria);
        }else{
            if(N_0ToAllPreserveType_GTT0AndMakeVaria==0){//ToAllPreserveType
                if(this->Ls!=NULL){
                    for(int i=1; i<=this->QExtRows; i++){
                        this->Ls[i-1]+=L;
                    }
                }else{
                    this->IneRowsLength+=L;
                }
            }
        }
    }
}
void Array2DSize::DelFrom(int L, int N_0ToAllPreserveType_GTT0AndMakeVaria){
    int curLwas, curLwillbe;
    bool b;
    if(this->ExtRowNBelongsTo(N_0ToAllPreserveType_GTT0AndMakeVaria)){
        curLwas=this->GetLength(N_0ToAllPreserveType_GTT0AndMakeVaria);
        curLwillbe=curLwas-L;
        if(curLwillbe>0){
            this->SetLength(curLwillbe, N_0ToAllPreserveType_GTT0AndMakeVaria);
        }
    }else{
        if(N_0ToAllPreserveType_GTT0AndMakeVaria==0){//ToAllPreserveType
            if(this->GetMinLength()-L>=0){
                if(this->Ls!=NULL){
                    for(int i=1; i<=this->QExtRows; i++){
                        this->Ls[i-1]-=L;
                    }
                }else{
                    this->IneRowsLength-=L;
                }
            }
        }
    }
}*/
void Array2DSize::AddOrInsTo(int N, int L){
    if(this->ExtRowNBelongsTo(N) && L>=0){
        if(this->Ls==NULL && L!=0){
            this->Ls=new int[this->QExtRows];
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=this->IneRowsLength;
            }
            this->IneRowsLength=0;
        }
        this->Ls[N-1]+=L;
    }
}
void Array2DSize::DelFrom(int N, int L){
    if(this->ExtRowNBelongsTo(N) && L>=0){
        if(this->Ls==NULL && L!=0 && (this->GetLength(N-1)-L)>=0){
            this->Ls=new int[this->QExtRows];
            for(int i=1; i<=this->QExtRows; i++) this->Ls[i-1]=this->IneRowsLength;
            this->IneRowsLength=0;
        }
        this->Ls[N-1]+=L;
    }
}

int Array2DSize::GetQExtRows()const{ return this->QExtRows; }
bool Array2DSize::GetIfIsVariaLength()const{ return (this->Ls!=NULL); }
bool Array2DSize::isVariaLength(){ return (this->Ls!=NULL);}
bool Array2DSize::isRectangular()const{ return (this->Ls==NULL); }
int Array2DSize::GetLength(int N)const{
   int R=0;
   if(this->Ls!=NULL){
       if(N==0) N=this->QExtRows;
       if( this->ExtRowNBelongsTo(N)){
           R=this->Ls[N-1];
       }
   } else{
       R=this->IneRowsLength;
   }
   return R;
}
int Array2DSize::GetMinLength()const{
   int mn, mx;
    if(this->Ls!=NULL){
        mn=this->Ls[1-1];
        mx=this->Ls[1-1];
        for(int i=1; i<=this->QExtRows; i++){
            if(i==1 || (i>1 && this->Ls[i-1]<mn)) mn=this->Ls[i-1];
            if(i==1 || (i>1 && this->Ls[i-1]>mx)) mx=this->Ls[i-1];
        }
    }else{
        mn=this->IneRowsLength;
        mx=this->IneRowsLength;
    }
    return mn;
}

int Array2DSize::GetMaxLength()const{
    int mn, mx;
    if(this->Ls!=NULL){
        mn=this->Ls[1-1];
        mx=this->Ls[1-1];
        for(int i=1; i<=this->QExtRows; i++){
            if(i==1 || (i>1 && this->Ls[i-1]<mn)) mn=this->Ls[i-1];
            if(i==1 || (i>1 && this->Ls[i-1]>mx)) mx=this->Ls[i-1];
        }
    }else{
        mn=this->IneRowsLength;
        mx=this->IneRowsLength;
    }
    return mx;
 }

void Array2DSize::SwapExtRows(int N1, int N2){
    if(this->Ls!=NULL && this->ExtRowNBelongsTo(N1) && this->ExtRowNBelongsTo(N2)){
        Array1DSwapElements(this->Ls, this->QExtRows, N1, N2);
    }
}
void Array2DSize::Reverse(){
    if(this->Ls!=NULL)  Array1DReverse(this->Ls, this->QExtRows);
}
void Array2DSize::SetQExtRows(int N){
    int*R=NULL;
    int mn;
    if(N>=1){
        if(this->Ls!=NULL){
            mn=N>=this->QExtRows?N:this->QExtRows;
            R=new int[N];
            for(int i=1; i<=mn; i++){
                R[i-1]=this->Ls[i-1];
            }
            for(int i=mn+1; i<=N; i++){
                R[i-1]=1;
            }
            delete[]this->Ls;
            this->Ls=R;
        }
        this->QExtRows=N;
    }
}
void Array2DSize::SetIneRowsLength(int L_Minus1MinMinus2Max, bool setNotVaria){
    if(L_Minus1MinMinus2Max==-1) L_Minus1MinMinus2Max=this->GetMinLength();
    else if(L_Minus1MinMinus2Max==-2 )L_Minus1MinMinus2Max=this->GetMaxLength();
    if(L_Minus1MinMinus2Max>=1){
        if(this->Ls!=NULL && setNotVaria==false){
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=L_Minus1MinMinus2Max;
            }
        }else{
            delete[]this->Ls;
            this->IneRowsLength=L_Minus1MinMinus2Max;
        }
    }
}
/*void Array2DSize::SetLength(int L, int N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria){
    if(N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria==-1){
        if(this->Ls==NULL){
            delete[]this->Ls;
            this->Ls=NULL;
            this->IneRowsLength=L;
        }
    }else if(N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria==0){
        if(this->Ls==NULL){
            this->IneRowsLength=L;
        }else{
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=L;
            }
        }
    }else if(N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria>1 && this->ExtRowNBelongsTo(N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria)){
        if(this->Ls==NULL){
            this->Ls=new int[this->QExtRows];
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=this->IneRowsLength;
            }
            this->IneRowsLength=0;
        }
        this->Ls[N_0ToAllPreserveType_GTT0AndMakeVaria_Minus1ToAllMakeNotVaria-1]=L;
    }
}*/
void Array2DSize::SetLength(int L, int N){
    if(N<0){
        N=this->QExtRows+N;
    }
    if(this->Ls!=NULL){
        if(N==0){
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=L;
            }
        }else if(this->ExtRowNBelongsTo(N)){
            this->Ls[N-1]=L;
        }
    }else{
        if(this->ExtRowNBelongsTo(N) && L!=this->IneRowsLength){
            this->Ls=new int[this->QExtRows];
            for(int i=1; i<=this->QExtRows; i++){
                this->Ls[i-1]=this->IneRowsLength;
            }
            this->Ls[N-1]=L;
            this->IneRowsLength=0;
        }else{
            this->IneRowsLength=L;
        }
    }
}

bool  Array2DSize::isSame(const Array2DSize&obj)const{
    bool verdict=true;
    //int Lmy;//
    //int Ltheir;//
    if(this->QExtRows!=obj.QExtRows) verdict=false;
    //if(this->GetQExtRows()!=obj.GetQExtRows()) verdict=false;
    //else if((this->Ls==NULL  && obj.Ls!=NULL)||(this->Ls==NULL  && obj.Ls!=NULL)){
    //     verdict=false;
    //}
    else if(this->Ls==NULL  && obj.Ls==NULL){
        if(this->IneRowsLength!=obj.IneRowsLength){
            verdict=false;
        }
    }else{
       for(int i=1; i<=this->QExtRows; i++){
           //Lmy=this->GetLength(i);
           //Ltheir=obj.GetLength(i);
           //Lmy=this->Ls[i-1];//no
           //Ltheir=obj.Ls[i-1];//no
           //if(Lmy!=Ltheir) verdict=false;
           if(this->GetLength(i)!=obj.GetLength(i)) verdict=false;
       }
    }
    return verdict;
}

QString  Array2DSize::GetAsQString(QString delim)const{
    QString c, s;
    c.setNum(this->QExtRows);
    s="Rows: ";
    s=s+c;
    s=s+" Lengthes: ";
    if(this->Ls!=NULL){
        s=s+"(";
        for(int i=1; i<=this->QExtRows-1; i++){
            c.setNum(this->GetLength(i));
            s=s+c;
            s=s+delim;
        }
        c.setNum(this->GetLength(this->QExtRows));
        s=s+c;
        s=s+")";
    }else{
        //c.setNum(this->GetLength(this->QExtRows));
        c.setNum(this->IneRowsLength);
        s=s+c;
    }
    return s;
}

std::string Array2DSize::GetAsStdString(std::string delim)const{
    std::string s2;
    QString delimer=QString(delim.c_str());
    QString s1;
    s1=this->GetAsQString(delimer);
    s2=s1.toStdString();
    return s2;
}

void Array2DSize::ShowToConsole()const{
    std::cout<<this->GetAsStdString()<<std::endl;
}

int Array2DSize::GetIneRowsLength(bool EvenIfVarButAllEqual)const{
    int Lmin=this->GetMinLength(), Lmax=this->GetMaxLength(), Lrect;
    if(this->Ls!=NULL && Lmin==Lmax && EvenIfVarButAllEqual){
        Lrect=Lmin;
    }else{
        Lrect=this->IneRowsLength;
    }
    return Lrect;
}
void Array2DSize::Transpose(){
    int iL=this->GetIneRowsLength(true), Lmax=this->GetMaxLength();
    int *Ls=NULL;
    if(this->IsForTranspose()){
        if(this->IneRowsLength>0){
            this->Set(this->IneRowsLength, this->QExtRows);
        }else{
            Ls=new int[Lmax];
            for(int i=1; i<=Lmax; i++){
                iL=this->LengthFullOfIneRowN(i);
                Ls[i-1]=iL;
            }
            //if(this->Ls!=NULL){
            //    delete[]this->Ls;
            //}
            this->Set(Lmax, Ls);
            if(Ls!=NULL){
                delete[]Ls;
            }
        }
    }
}
bool Array2DSize::IsForTranspose() const{
    bool b=true;
    int L1=this->GetLength(1), L2 ;
    for(int i=2; i<=this->QExtRows; i++){
        L2=this->GetLength(i);
        if(L1<L2)b=false;
        L1=L2;
    }
    return b;
}
int Array2DSize::LengthFullOfIneRowN(int N)const{//from start to 1st stop
    int L=0;
    if(N>=1 && N<=this->GetMaxLength()){
        for(int i=1; i<=this->QExtRows; i++){
            if(this->GetLength(i)>=N){
                L++;
            }
        }
    }
    return L;
}

//=======================================================================================================

// ------------------------------------------------------------------------------------------------------

int CalcElementNIfNegativeOf(int N, int Q){
    int y=N;
    if(N<0){
        y=N+Q;
    }
    return y;
}


//===================================================================================================

//===================================================================================================

/*
//class Matrix_P{
//    Array2D_PS<double>data;
//public:
    Matrix_P::Matrix_P(int QLines, int QColumns, double**X){
        double*DefaultDouble=new double;
        (*(DefaultDouble))=0;
        this->data.Set(QLines, QColumns, true, X, DefaultDouble);
        delete DefaultDouble;
        //wi checked et appended by Set
    }

    Matrix_P::Matrix_P(std::vector<std::vector<double>>X){
        this->data.Set(X);//X, true, ics'dflt
    }

    Matrix_P::Matrix_P(int Q, double*X, bool VectNotLine){
        this->data.Set(Q, VectNotLine, X);//,true
    }

    Matrix_P::Matrix_P(std::vector<double>X, bool VectNotLine){
        this->data.Set(X, VectNotLine);//true
    }

    Matrix_P::Matrix_P(const Matrix_P& obj){

    }

    Matrix_P::~Matrix_P(){}

    void Matrix_P::Assign(const Matrix_P& obj){
        this->data=obj.data;
    }

    Matrix_P& Matrix_P::operator = (const Matrix_P& obj){
        this->Assign(obj);
        return *this;
    }

    void Matrix_P::SetSize(int QLines, int QColumns){
        double*DefaultDouble=new double;
        (*(DefaultDouble))=0;
        this->data.SetSize(QLines, QColumns, true, DefaultDouble);
        delete DefaultDouble;
    }

    int Matrix_P::GetQLines(){
        return this->data.GetQExtRows();
    }

    int Matrix_P::GetQColumns(){
        return this->data.GetLength(1);
    }

    void Matrix_P::Set(int QLines, int QColumns, double**X){
        double*DefaultDouble=new double;
        (*(DefaultDouble))=0;
        this->data.Set(QLines, QColumns, true, X, DefaultDouble);
        delete DefaultDouble;
    }

    void Matrix_P::Set(std::vector<std::vector<double>>X){
        this->data.Set(X);//true
        //append it with stretching!
    }

    void Matrix_P::Set(int Q, double*X, bool VectNotLine){
        double*DefaultDouble=new double;
        (*(DefaultDouble))=0;
        this->data.Set(Q, VectNotLine, X);//rect=true, defaultVal n'ved qut
        delete DefaultDouble;
    }

    void Matrix_P::Set(std::vector<double>X, bool VectNotLine){
        this->data.Set(X, VectNotLine);//,rect=true)
    }

    std::vector<double> Matrix_P::GetLineN(int LineN){

    }

    std::vector<double> Matrix_P::GetColumnN(int LineN){

    }

    double Matrix_P::GetElement(int LineN, int ColumnN){

    }

    void Matrix_P::SetElement(double x, int LineN, int ColumnN){

    }

//};

//class Matrix_V{
//    Array2D_V<double>data;
//public:
    Matrix_V::Matrix_V(int QLines, int QColumns, double**X){

    }

    Matrix_V::Matrix_V(std::vector<std::vector<double>>X){

    }

    Matrix_V::Matrix_V(int Q, double*X, bool VectNotLine){

    }

    Matrix_V::Matrix_V(std::vector<double>X, bool VectNotLine){

    }

    Matrix_V::Matrix_V(const Matrix_V& obj){

    }

    Matrix_V::~Matrix_V(){}

    void Matrix_V::Assign(const Matrix_V& obj){

    }

    Matrix_V& Matrix_V::operator = (const Matrix_V& obj){

    }

    void Matrix_V::SetSize(int QLines, int QColumns){

    }

    int Matrix_V::GetQLines(){

    }

    int Matrix_V::GetQColumns(){

    }

    void Matrix_V::Set(int QLines, int QColumns, double**X){

    }

    void Matrix_V::Set(std::vector<std::vector<double>>X){

    }

    void Matrix_V::Set(int Q, double*X, bool VectNotLine){

    }

    void Matrix_V::Set(std::vector<double>X, bool VectNotLinee){

    }

    std::vector<double> Matrix_V::GetLineN(int LineN){

    }

    std::vector<double> Matrix_V::GetColumnN(int LineN){

    }

    double Matrix_V::GetElement(int LineN, int ColumnN){

    }

    void Matrix_V::SetElement(double x, int LineN, int ColumnN){

    }
    */

//};
