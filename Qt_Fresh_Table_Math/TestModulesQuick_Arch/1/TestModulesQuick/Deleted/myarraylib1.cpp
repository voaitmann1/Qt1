#include "myarraylib1.h"

//MyArrayLib1::MyArrayLib1()
//{

//}

int Array2DSizeBasedOn1D_PosByCoords(int ExtRowN, int IneRowN, int QExtRows, int*Ls){
    int PosN=0, curL;
    if(ExtRowN>=1 && ExtRowN<=QExtRows){
        if(Ls!=NULL){
            for(int i=1; i<=ExtRowN-1; i++){
                curL=Ls[i-1];
                PosN+=curL;
            }
            PosN+=IneRowN;
        }else{
            for(int i=1; i<=ExtRowN-1; i++){
                curL=0;
                PosN+=curL;
            }
            PosN+=IneRowN;
        }
    }
    return PosN;
}
int Array2DSizeBasedOn1D_PosByCoords(int ExtRowN, int IneRowN, std::vector<int>Ls){
    return Array2DSizeBasedOn1D_PosByCoords(ExtRowN, IneRowN, Ls.size(), Ls.data());
}
void Array2DSizeBasedOn1D_CoordsByPos(int PosN, int QExtRows, int*Ls, int&ExtRowN, int&IneRowN){
    int Ncur=0, Lcur, QElements=0;
    ExtRowN=0;
    IneRowN=0;
    bool contin, reasonably;
    reasonably=(PosN>=1 && Ls!=NULL && PosN<=QElements);
    if(reasonably){
        for(int i=1; i<=QExtRows; i++){
            Lcur=Ls[i-1];
            QElements+=Lcur;
        }
    }
    contin=reasonably;
    while(contin){
        ExtRowN++;
        Lcur=Ls[ExtRowN-1];
        if(Ncur<PosN && Ncur+Lcur>=PosN){
            contin=false;
        }
    }
    if(reasonably){
        IneRowN=PosN-Ncur;
    }
}
void Array2DSizeBasedOn1D_CoordsByPos(int PosN, std::vector<int>Ls, int&ExtRowN, int&IneRowN){
    Array2DSizeBasedOn1D_CoordsByPos(PosN, Ls.size(), Ls.data(), ExtRowN, IneRowN);
}

int Array2DSizeBasedOn1D_ExtRowNByPos(int PosN, std::vector<int>Ls){
    int IneRowN=0, ExtRowN=0;
    Array2DSizeBasedOn1D_CoordsByPos(PosN, Ls, ExtRowN, IneRowN);
    return ExtRowN;
}
int Array2DSizeBasedOn1D_IneRowNByPos(int PosN, std::vector<int>Ls){
    int IneRowN=0, ExtRowN=0;
    Array2DSizeBasedOn1D_CoordsByPos(PosN, Ls, ExtRowN, IneRowN);
    return ExtRowN;
}
int Array2DSizeBasedOn1D_ExtRowNByPos(int PosN, int QExtRows, int*Ls){
    int IneRowN=0, ExtRowN=0;
    Array2DSizeBasedOn1D_CoordsByPos(PosN, QExtRows, Ls, ExtRowN, IneRowN);
    return ExtRowN;
}
int Array2DSizeBasedOn1D_IneRowNByPos(int PosN, int QExtRows, int*Ls){
    int IneRowN=0, ExtRowN=0;
    Array2DSizeBasedOn1D_CoordsByPos(PosN, QExtRows, Ls, ExtRowN, IneRowN);
    return IneRowN;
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


int Array2DSize::GetPositionByCoordsIfRealizedAs1D(int ExtRowN, int IneRowN) const{
    int PosN=0;
    if(ExtRowN>=1 && ExtRowN<=this->GetQExtRows() && IneRowN>=1 && IneRowN<=this->GetLength(ExtRowN)){
        for(int i=1; i<=ExtRowN-1; i++){
            PosN+=this->GetLength(i);
        }
        PosN+=IneRowN;
    }
    return PosN;
}

void Array2DSize::GetCoordsByPositionIfRealizedAs1D(int PosN, int&ExtRowN, int&IneRowN){
    int QElementsInAll=0, QExtRows=this->GetQExtRows(), curN=0, curL;
    for(int i=1; i<=QExtRows; i++){
        QElementsInAll+=this->GetLength(i);
    }
    ExtRowN=0;
    IneRowN=0;
    bool contin=(PosN>=1 && PosN<=QElementsInAll);
    while(contin){
        ExtRowN++;
        curL=this->GetLength(ExtRowN);
        if(curN+curL<PosN){
            curN+=curL;
        }else{
            IneRowN=PosN-curN;
            contin=false;
        }
    }
}

int Array2DSize::GetExtRowNByPositionIfRealizedAs1D(int PosN){
    int ExtRowN=0, IneRowN=0;
    this->GetCoordsByPositionIfRealizedAs1D(PosN, ExtRowN, IneRowN);
    return ExtRowN;
}

int Array2DSize::Array2DSize::GetIneRowNByPositionIfRealizedAs1D(int PosN){
    int ExtRowN=0, IneRowN=0;
    this->GetCoordsByPositionIfRealizedAs1D(PosN, ExtRowN, IneRowN);
    return IneRowN;
}

std::vector<int>Array2DSize::GetLengthes()const{
    std::vector<int>Ls;
    if(this->Ls!=NULL){
        for(int i=1; i<=this->QExtRows; i++){
            Ls.push_back(this->Ls[i-1]);
        }
    }else{
        for(int i=1; i<=this->QExtRows; i++){
            Ls.push_back(this->IneRowsLength);//wa this-IneRowsLength ma n'wa err!
        }
    }
    return Ls;
}
int Array2DSize::GetQElements()const{
    int count=0, L;
    if(this->Ls!=NULL){
        for(int i=1; i<=this->QExtRows; i++){
            L=this->GetLength(i);
            count+=L;
        }
    }else{
        count=this->QExtRows*this->IneRowsLength;
    }
    return count;
}

bool Array2DSize::isRectangularInFact()const{
    int Lmin=this->GetMinLength(), Lmax=this->GetMaxLength();
    return (Lmin==Lmax);
}

bool Array2DSize::isRectangularEvenByStr()const{
   return this->isRectangular();
}

Array2DSize Array2DSize::GetSubSuccessionOfExtRows(int FromN, int QReq, int QDfltBefore, int ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2)const{
    Array2DSize size2;
    std::vector<int>Ls1, Ls2;
    int Q1=this->GetQExtRows(), L1max=this->GetMaxLength(), L2max, curL2, Q2;
    Ls1=this->GetLengthes();
    int DfltVal=0;
    int LreqCalcd, preN1, preN2, ownN1, ownN2, ForOwnN1, ForOwnN2, postN1, postN2, Lini,
        LreqGiven=QReq;//,
        //whatFromN, QDefaultValuesAfter;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFml_FixedDfltsAfter(int&LreqCalcd, int&preN1, int&preN2, int&ownN1, int&ownN2, int&ForOwnN1, int&ForOwnN2, int&postN1, int&postN2, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesAfter=0);
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    Ls2=                                  Array1DGetSubArray_byLs_PreMark(          Ls1,     QReq,       whatFromN,       FirstDefaultValues,    &DfltVal);
    size2.Set(Ls2.size(), Ls2.data());
    Q2=size2.GetQExtRows();
    L2max=size2.GetMaxLength();

    if(size2.GetMinLength()==size2.GetMaxLength() && this->isRectangularEvenByStr()){
        size2.Set(Ls2.size(), L1max);
    }else{
        size2.Set(Ls2.size(), Ls2.data());
        switch(ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2){
            case 1:
                for(int i=1; i<=Q2; i++){
                    curL2=size2.GetLength(i);
                    if(curL2==0){
                        size2.SetLength(L1max, i);
                    }
                }
            break;
            case 2:
            for(int i=1; i<=Q2; i++){
                curL2=size2.GetLength(i);
                if(curL2==0){
                    size2.SetLength(L2max, i);
                }
            }

            break;
            //default: NOp;
        }
    }
    return size3;
}

//------------------------------------------------------------------------------------------------------

Array2DSize Array2DSize_GetSubSuccessionOfExtRows(const Array2DSize& size1, int FromN, int QReq, int QDfltBefore, int ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2){
    Array2DSize size2;
    std::vector<int>Ls1, Ls2;
    int Q1=size1.GetQExtRows(), L1max=size1.GetMaxLength(), L2max, curL2, Q2;
    Ls1=size1.GetLengthes();
    int DfltVal=0;
    int LreqCalcd, preN1, preN2, ownN1, ownN2, ForOwnN1, ForOwnN2, postN1, postN2, Lini,
        LreqGiven=QReq;//,
        //whatFromN, QDefaultValuesAfter;
    //void Calc_Array1DSubArray_byLs_MarkupNs_vFml_FixedDfltsAfter(int&LreqCalcd, int&preN1, int&preN2, int&ownN1, int&ownN2, int&ForOwnN1, int&ForOwnN2, int&postN1, int&postN2, int Lini, int LreqGiven=0, int whatFromN=1, int QDefaultValuesAfter=0);
    //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark(T*x, int Lold, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL){
    Ls2=                                  Array1DGetSubArray_byLs_PreMark(          Ls1,     QReq,       whatFromN,       FirstDefaultValues,    &DfltVal);
    size2.Set(Ls2.size(), Ls2.data());
    Q2=size2.GetQExtRows();
    L2max=size2.GetMaxLength();

    if(size2.GetMinLength()==size2.GetMaxLength() && size1.isRectangularEvenByStr()){
        size2.Set(Ls2.size(), L1max);
    }else{
        size2.Set(Ls2.size(), Ls2.data());
        switch(ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2){
            case 1:
                for(int i=1; i<=Q2; i++){
                    curL2=size2.GetLength(i);
                    if(curL2==0){
                        size2.SetLength(L1max, i);
                    }
                }
            break;
            case 2:
            for(int i=1; i<=Q2; i++){
                curL2=size2.GetLength(i);
                if(curL2==0){
                    size2.SetLength(L2max, i);
                }
            }

            break;
            //default: NOp;
        }
    }
    return size3;
}

//void Array2DSize_ConcatAdding(const Array2DSize& size1, const Array2DSize& size2, Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ=0, int FromN=1, int QReq=0, int QDfltBefore=0, bool SetRect=true);
void   Array2DSize_ConcatAdding(const Array2DSize& size1, const Array2DSize& size2, Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ, int FromN, int QReq, int QDfltBefore, bool SetRect){
    int QE1=size1.GetQExtRows(), Lmax1=size1.GetMaxLength(), Lmin1=size1.GetMinLength(),
        QE2all=size2.GetQExtRows(),Lmax2all=size2.GetMaxLength(), Lmin2all=size2.GetMinLength();
        QE2fact, Lmax2fact, Lmin2fact;
    int QE3, Lmax3,size3;
    int ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2=0;
    Int2DVectorOfSizeOrCoords NsPair;
    if(SetRect){
        ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2=2;
    }
    size2fact=size2.GetSubSuccessionOfExtRows(FromN, QReq, QDfltBefore, ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2);
    QE2fact=size2fact.GetQExtRows();
    Lmax2fact=size2fact.GetMaxLength();
    if(shiftQ>=0){
        Lmax3 = Lmax1 >=  shiftQ+Lmax2fact ? Lmax1 : shiftQ+Lmax2fact;
        if(SetRect){
            size3.Set(QE2fact, Lmax3);
        }else{
            for(int i=1; i<=Q1; i++){
                size3.AddExt(size1.GetLength(i));
                //
                NsPair.d1=i;
                NsPair.d2=1;
                Ns1OfData1.push_back(NsPair);
            }
            for(int i=1; i<=QE2fact; i++){
                size3.AddExt(size2fact.GetLength(i)+shiftQ);
                //
                NsPair.d1=i;
                NsPair.d2=shiftQ+1;
                Ns1OfData2.push_back(NsPair);
            }
        }
    }else{
        Lmax3 =  -shift+L1max >= L2max ? -shift+L1max : L2max;
        if(SetRect){
            size3.Set(QE2fact, Lmax3);
        }else{
            for(int i=1; i<=Q1; i++){
                size3.AddExt( -shift+size1.GetLength(i));
                //
                NsPair.d1=i;
                NsPair.d2= -shift+1;
                Ns1OfData1.push_back(NsPair);
            }
            for(int i=1; i<=QE2fact; i++){
                size3.AddExt(size2fact.GetLength(i));
                //
                NsPair.d1=i;
                NsPair.d2=1;
                Ns1OfData2.push_back(NsPair);
            }
        }
    }
    return size3;
}

//void Array2DSize_ConcatStretching(const Array2DSize& size1, const Array2DSize& size2,  Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ=0, int FromN=1, int QDfltBefore=0, bool Stretch1ToMax=true, bool SetRect=true);
void Array2DSize_ConcatStretching(const Array2DSize& size1, const Array2DSize& size2,  Array2DSize& size3, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData1, std::vector<Int2DVectorOfSizeOrCoords>&Ns1OfData2, int shiftQ, int FromN, int QDfltBefore, bool Stretch1ToMax, bool SetRect){
    int QE1=size1.GetQExtRows(), Lmax1=size1.GetMaxLength(), Lmin1=size1.GetMinLength(),
        QE2all=size2.GetQExtRows(),Lmax2all=size2.GetMaxLength(), Lmin2all=size2.GetMinLength();
        QE2fact, Lmax2fact, Lmin2fact;
    int QE3, Lmax3, curL, minQ;
    Array2DSize  size2fact, size1fact, L1;
    int ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2=0;
    int data1OwnN, data2OwnN, data1NewN, data2NewN;
    Int2DVectorOfSizeOrCoords NsPair;
    //
    size2fact=size2.GetSubSuccessionOfExtRows(FromN, QReq, QDfltBefore, ifDefaultRowsPresent_LZero0_StretchToL1max1_StretchToLFinMax2);
    QE2fact=size2fact.GetQExtRows();
    Lmax2fact=size2fact.GetMaxLength();
    size1fact=size1;
    Lmax3=size1.GetmaxLength()+size2fact.GetMaxLength();
    if(Stretch1ToMax && !size1.isRectangularEvenByStr()){
        for(int i=1; i<=Q1; i++){
            curL=size1fact.GetLength(i);
            size1fact.SetLength(Lmax1, curL);
        }
    }
    if(shiftQ>=0){
        if(shiftQ<=QE1){
            for(data1OwnN=1; data1OwnN<=shiftQ; data1OwnN++){
                data1NewN=data1OwnN;
                size3.AddExt(size1.GetLength(data1OwnN));
                NsPair.d1=data1NewN;
                NsPair.d2=1;
                Ns1OfData1.push_back(NsPair);
            }
            if(shiftQ+QE2fact<=QE1){
                //if(Stretch1ToMax){//no need ob if true data1 s'nua stretch'd, see ov
                //commom data 1+2
                for(data2OwnN=1; data2OwnN<=QE2fact; data2OwnN++){
                    data2NewN=data2OwnN+shiftQ;
                    data1NewN=data2NewN;
                    data1OwnN=data1NewN;
                    size3.AddExt(size1.GetLength(data1OwnN)+size2fact.GetLength(data2OwnN));
                    NsPair.d1=data1NewN;
                    NsPair.d2=1;
                    Ns1OfData1.push_back(NsPair);
                    NsPair.d1=data2NewN;
                    NsPair.d2=size1.GetLength(data1OwnN)+1;//if Stretch1ToMax, S'nua stretch'd
                    Ns1OfData2.push_back(NsPair);
                }
                //rest data 1 only
                for(data1NewN=shiftQ+QE2fact+1; data1NewN<=QE1; data1NewN++){
                    //data2CurN=i;
                    data1OwnN=data1NewN;
                    size3.AddExt(size1.GetLength(data1OwnN));
                    NsPair.d1=data1NewN;
                    NsPair.d2=1;
                    Ns1OfData1.push_back(NsPair);
                }
                //}
            }else{//shiftQ+QE2fact>QE1
                //data 1 + data 2, part of it, wo data1 !=0
                for(data1OwnN=shiftQ+1; data1OwnN<=QE1; data1OwnN++){
                    data1NewN=data1OwnN;
                    data2NewN=data1NewN;
                    data2OwnN=data2NewN-shiftQ;
                    size3.AddExt(size1.GetLength(data1OwnN)+size2fact.GetLength(data2OwnN));
                    NsPair.d1=data1NewN;
                    NsPair.d2=1;
                    Ns1OfData1.push_back(NsPair);
                    NsPair.d1=data2NewN;
                    NsPair.d2=size1.GetLength(data1OwnN)+1;
                    Ns1OfData2.push_back(NsPair);
                }
                if(Stretch1ToMax){
                    L1=Lmax1;
                }else{
                    L1=0;
                }
                //data 2 rest part
                for(int data2NewN=QE1+1; data2NewN<=shiftQ+QE2fact; data2NewN++){
                    data2OwnN=data2NewN-shiftQ;
                    size3.AddExt(L1+size2fact.GetLength(i-shiftQ));
                    NsPair.d1=data2NewN;
                    NsPair.d2=L1+1;
                    Ns1OfData2.push_back(NsPair);
                }
            }
        }else{//shiftQ>QE1
            //data 1 all only
            for(int i=1; i<=QE1; i++){
                size3.AddExt(size1.GetLength(i));
                NsPair.d1=i;
                NsPair.d2=1;
                Ns1OfData1.push_back(NsPair);
            }
            if(Stretch1ToMax){
                L1=Lmax1;
            }else{
                L1=0;
            }
            //defaults between data 1 et 2
            for(int i=QE1+1; i<=shiftQ; i++){
                size3.AddExt(L1);
                //No Ns
            }
            //data 2 all only
            for(data2OwnN=1; data2OwnN<=QE2fact; data2OwnN++){
                data2NewN=data2OwnN+shiftQ;
                size3.AddExt(L1+size2fact.GetLength(i));
                NsPair.d1=data2NewN;
                NsPair.d2=L1+1;
                Ns1OfData2.push_back(NsPair);
            }
        }
    }else{//shiftQ<0 //this branch is not finished!
        if(-shiftQ<=QE2fact){
            //data 2 -shiftQ
            if(Stretch1ToMax){
                L1=Lmax1;
            }else{
                L1=0;
            }
            for(data2NewN=1; data2NewN<=-shiftQ; data2NewN++){
                data2OwnN=data2NewN;
                size3.AddExt(L1+size2fact.GetLength(data2OwnN));
                NsPair.d1=data2NewN;
                NsPair.d2=L1+1;
                Ns1OfData2.push_back(NsPair);
            }
            if(-shiftQ+QE2fact<=QE1){
                //data 1 + data 2, data 2 all exy erst -shiftQ, data 1 ab 1
                for(data2OwnN=-shiftQ+1; data2OwnN<=QE2fact; data2OwnN++){
                    L1=size1.GetLength(data1OwnN);//if stretch, S'fa nua
                    data2NewN=data2OwnN+(-shiftQ);
                    data1NewN=data2NewN;
                    data1OwnN=data1NewN-(-shiftQ);
                    size3.AddExt(L1+size2fact.GetLength(data2OwnN));
                    NsPair.d1=data1NewN;
                    NsPair.d2=1;
                    Ns1OfData1.push_back(NsPair);
                    NsPair.d1=data2NewN;
                    NsPair.d2=L1+1;//if stretch, S'fa nua
                    Ns1OfData2.push_back(NsPair);
                }
                //rest data 1
                for(data1NewN=-shiftQ+QE2fact+1; data1NewN<=-shiftQ+QE1; data1NewN++){
                    data1OwnN=data1NewN-(-shiftQ);
                    size3.AddExt(size1.GetLength(data1OwnN);//if stretch, S'fa
                    NsPair.d1=data1NewN;
                    NsPair.d2=1;
                    Ns1OfData1.push_back(NsPair);
                }
            }else{// -shiftQ+QE2fact > QE1
                //af -shiftQ
                //data 1 all, data 2 -shiftQ+1...-shiftQ+QE1
                for(data1OwnN=1; data1OwnN<=QE1; data1OwnN++){
                    data1NewN=data1OwnN-shiftQ;
                    data2NewN=data1NewN;
                    data2OwnN=data2NewN;
                    L1=size1.GetLength(data1OwnN);
                    size3.AddExt(L1+size2fact.GetLength(data2OwnN));
                    NsPair.d1=data1NewN;
                    NsPair.d2=1;
                    Ns1OfData1.push_back(NsPair);
                    NsPair.d1=data2NewN;
                    NsPair.d2=L1+1;//if stretch, S'fa nua
                    Ns1OfData2.push_back(NsPair);
                }
                //rest data 2 -shiftQ+QE1...-shiftQ+QE2fact
                if(Stretch1ToMax){
                    L1=Lmax1;
                }else{
                    L1=0;
                }
                for(data2OwnN=-shiftQ+QE1+1; data2OwnN<=-shiftQ+QE2fact; data2OwnN++){
                    data2NewN=data2OwnN;
                    size3.AddExt(L1+size2fact.GetLength(data2OwnN));
                    NsPair.d1=data2NewN;
                    NsPair.d2=L1+1;//if stretch, S'fa nua
                    Ns1OfData2.push_back(NsPair);
                }
            }
        }else{// (-shiftQ > QE2fact)
            //all data 2
            if(Stretch1ToMax){
                L1=Lmax1;
            }else{
                L1=0;
            }
            for(data2OwnN=1; data2OwnN<=QE2fact; data2OwnN++){
                data2NewN=data2OwnN;
                size3.AddExt(L1+size2fact.GetLength(data2OwnN));
                NsPair.d1=data2NewN;
                NsPair.d2=L1+1;//if stretch, S'fa nua
                Ns1OfData2.push_back(NsPair);
            }
            // defaults between 2 and 1
            for(i=QE2fact+1; i<=-shiftQ; i++){
                size3.AddExt(L1);
                //No Ns
            }
            //all data 1
            for(data1OwnN=1; data1OwnN<=QE1; data1OwnN++){
                L1=size1.GetLength(data1OwnN);
                size3.AddExt(L1);//if stretch, S'fa nua
                data1NewN=data1OwnN-shiftQ;
                NsPair.d1=data1NewN;
                NsPair.d2=1;
                Ns1OfData1.push_back(NsPair);
            }
        }// if(-shiftQ<=QE2fact) or >
    }//if(shiftQ>=0) or <0
    if(SetRect){
        size3.Set(size3.GetQExtRows(), Lmax3);
    }
}//fn
