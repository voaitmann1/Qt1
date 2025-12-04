#include "matrices1.h"

//Matrices1::Matrices1()
//{

//}


void Matrix_Prototype::SetOne(double val){
    this->SetNull();
    this->SetSize(1, 1);
    this->SetComponent(val, 1, 1);
}
//
bool Matrix_Prototype::LineNBelongsHere(int LineN) const{
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    bool b=(LineN >=1 && LineN <=QLines);
    return b;
}
bool Matrix_Prototype::ColNBelongsHere(int ColN) const{
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    bool b=(ColN>=1 && ColN<=QColumns);
    return b;
}
bool Matrix_Prototype::NsBelongHere(int LineN, int ColN) const{
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    bool b=(LineN >=1 && LineN <=QLines && ColN>=1 && ColN<=QColumns);
    return b;
}



std::vector<double> Matrix_Prototype::GetArrayOfLineN(int LineN) const{
    std::vector<double> row;
    double val;
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if(this->LineNBelongsHere(LineN)){
        for(int i=1; i<=QColumns; i++){
            val=this->GetComponent(LineN, i);
            row.push_back(val);
        }
    }
    return row;
}

std::vector<double> Matrix_Prototype::GetArrayOfColN(int ColN) const{
    std::vector<double> row;
    double val;
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if(this->LineNBelongsHere(ColN)){
        for(int i=1; i<=QLines; i++){
            val=this->GetComponent(i, ColN);
            row.push_back(val);
        }
    }
    return row;
}

std::vector<double> Matrix_Prototype::GetContentAsArray1DByLines() const{
    double val;
    int QLins=GetQLines(), QCols=GetQColumns();
    std::vector<double>data;
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            val=this->GetComponent(i, j);
            data.push_back(val);
        }
    }
    return data;
}
std::vector<std::vector<double>> Matrix_Prototype::GetContentAsArray2DByLines() const{
    int QLins=GetQLines(), QCols=GetQColumns();
    std::vector<double>row;
    std::vector<std::vector<double>>R;
    double val;
    if(QCols>-0 && QLins>0){
        for(int i=1; i<=QLins; i++){
            row.clear();
            for(int j=1; j<=QLins; j++){
                val=this->GetComponent(i, j);
                row.push_back(val);
            }
            R.push_back(row);
        }
    }
    return R;
}


void Matrix_Prototype::Set(double**y, int QLins, int QCols){
    //this->SetNull();
    this->SetSize(QLins, QCols);
    if(y!=NULL){
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->SetComponent(y[i-1][j-1], i, j);
            }
        }
    }else{
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                this->SetComponent(0, i, j);
            }
        }
    }
    //size
}
void Matrix_Prototype::Set(std::vector<std::vector<double>>y){
    //this->SetNull();
    int QLins=y.size(), QCols=y[1-1].size();
    this->SetSize(QLins, QCols);
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            //this->y[i-1][j-1]=y[i-1][j-1];
            this->SetComponent(y[i-1][j-1], i, j);
        }
    }
    //size
}
void Matrix_Prototype::Set(double*y, int QLins, int QCols){
    int N=0;
    //if(ColOfVectorNotHorLine){
        this->SetSize(QLins, QCols);
        for(int i=1; i<=QLins; i++){
            for(int j=1; j<=QCols; j++){
                N++;
                this->SetComponent(y[N-1], i, j);
            }
        }
        //this->QLins=Qlins;
        //this->QCols=QCols;
        //size - this is for concrete type!
    //}
}
void  Matrix_Prototype::Set(std::vector<double>y, int QCols){
    this->Set(y.data(), y.size()/QCols, QCols);
    //size
}
void Matrix_Prototype::Set(double x, double y, double z){
     this->SetNull();
     this->SetSize(3, 1);
      this->SetComponent(x, 1, 1);
      this->SetComponent(y, 1, 2);
      this->SetComponent(z, 1, 3);
     //size
}
void Matrix_Prototype::Set(double y, int QLins, int QCols){
    std::vector<double>z;
    this->SetSize(QLins, QCols);
    for(int i=1; i<=QLins; i++){
        for(int j=1; j<=QCols; j++){
            this->SetComponent(y, i, j);
        }
    }
}

void Matrix_Prototype::SetX(double val){ this->SetComponent(val, 1, 1); }
void Matrix_Prototype::SetY(double val){ this->SetComponent(val, 2, 1); }
void Matrix_Prototype::SetZ(double val){ this->SetComponent(val, 3, 1); }
double Matrix_Prototype::GetX(){ return this->GetComponent(1, 1); }
double Matrix_Prototype::GetY(){ return this->GetComponent(2, 1); }
double Matrix_Prototype::GetZ(){ return this->GetComponent(3, 1); }
//
void Matrix_Prototype::SetLine(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lold=Q;//x.size();
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    int LreqGiven=QColumns;
    double val;
    std::vector<double>R;
    if(N>=1 && N<=QLines){
        Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, LreqGiven, whatN1, QDfltValsBefore);
        if(preN1_>0){
            if(DefaulsAreZerosNotOwnVals){
                for(int i=preN1_; i<=preN2_; i++){
                    R.push_back(0);
                }
            }else{
                for(int i=preN1_; i<=preN2_; i++){
                    val=this->GetComponent(N, i);
                    R.push_back(val);
                }
            }
        }
        if(ownN1_>0){
            for(int i=ownN1_; i<=ownN2; i++){
                val=x[i-1];
                R.push_back(val);
            }
        }
        if(postN1>0){
            if(DefaulsAreZerosNotOwnVals){
                for(int i=postN1; i<=postN2_; i++){
                    R.push_back(0);
                }
            }else{
                for(int i=postN1; i<=postN2_; i++){
                    val=this->GetComponent(N, i);
                    R.push_back(val);
                }
            }
        }
        for(int i=1; i<=QColumns; i++){
            val=R[i-1];
            this->SetComponent(val, N, i);
        }
    }
}
void Matrix_Prototype::SetColumn(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lold=Q;//=x.size();
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    int LreqGiven=QLines;
    double val;
    std::vector<double>R;
    if(N>=1 && N<=QColumns){
        Calc_Array1DSubArray_byLs_MarkupNs_vFmls(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, LreqGiven, whatN1, QDfltValsBefore);
        if(preN1_>0){
            if(DefaulsAreZerosNotOwnVals){
                for(int i=preN1_; i<=preN2_; i++){
                    R.push_back(0);
                }
            }else{
                for(int i=preN1_; i<=preN2_; i++){
                    val=this->GetComponent(N, i);
                    R.push_back(val);
                }
            }
        }
        if(ownN1_>0){
            for(int i=ownN1_; i<=ownN2; i++){
                val=x[i-1];
                R.push_back(val);
            }
        }
        if(postN1>0){
            if(DefaulsAreZerosNotOwnVals){
                for(int i=postN1; i<=postN2_; i++){
                    R.push_back(0);
                }
            }else{
                for(int i=postN1; i<=postN2_; i++){
                    val=this->GetComponent(N, i);
                    R.push_back(val);
                }
            }
        }
        for(int i=1; i<=QLines; i++){
            val=R[i-1];
            this->SetComponent(val, i, N);
        }
    }
}
void  Matrix_Prototype::SetLine(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    this->SetLine(N, x.data(), x.size(), whatN1, QDfltValsBefore, DefaulsAreZerosNotOwnVals);
}
void  Matrix_Prototype::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
    this->SetColumn(N, x.data(), x.size(), whatN1, QDfltValsBefore, DefaulsAreZerosNotOwnVals);
}
//


//
void Matrix_Prototype::ConcatAdding(Matrix_Prototype*obj, int QShiftedCols, int FromN, int QAdded){
    std::vector<double>row;
    double val;
    int QLinesThisWas=this->GetQLines(),  QLinesObj=obj->GetQLines(),  QLinesRslt,
        QColsThisWas=this->GetQColumns(), QColsObj=obj->GetQColumns(), QColsRslt;
    if(QAdded==0){
        QAdded=QLinesObj-FromN+1;
    }
    if(QShiftedCols>0){
        QColsRslt = QColsThisWas >= QShiftedCols+QColsObj ? QColsThisWas : QShiftedCols+QColsObj;
    }else{
        QColsRslt = -QShiftedCols+QColsObj >= QColsThisWas ? -QShiftedCols+QColsObj : QColsThisWas;
    }
    QLinesRslt=QLinesThisWas+QAdded;
    if(QShiftedCols<0){
        for(int i=1; i<=-QShiftedCols; i++){
            this->InsColumn(1, NULL, this->GetQLines());//(1, 0);
        }
    }
    if(QShiftedCols>=0){
        for(int i=FromN; i<=FromN-1+QAdded; i++){
            for(int j=1; j<=QColsObj; j++){
                val=obj->GetComponent(i, j);
                this->SetComponent(val, QLinesThisWas+i, QShiftedCols+j);
            }
        }
    }else{
        for(int i=FromN; i<=FromN-1+QAdded; i++){
            for(int j=1; j<=QColsObj; j++){
                val=obj->GetComponent(i, j);
                this->SetComponent(val, QLinesThisWas+i, j);
            }
        }
    }
}

void Matrix_Prototype::ConcatStretching(Matrix_Prototype*obj, int QShiftedLines, int FromN, int QAdded){
    std::vector<double>row;
    double val;
    int QLinesThisWas=this->GetQLines(),  QLinesObj=obj->GetQLines(),  QLinesRslt,
        QColsThisWas=this->GetQColumns(), QColsObj=obj->GetQColumns(), QColsRslt;
    if(QAdded==0){
        QAdded=QColsObj-FromN+1;
    }
    if(QShiftedLines>0){
        QLinesRslt = QLinesThisWas >= QShiftedLines+QLinesObj ? QLinesThisWas : QShiftedLines+QLinesObj;
    }else{
        QLinesRslt = -QShiftedLines+QLinesThisWas >= QLinesObj ? -QShiftedLines+QLinesThisWas : QLinesObj;
    }
    QColsRslt=QColsThisWas+QAdded;
    if(QShiftedLines<0){
        for(int i=1; i<=-QShiftedLines; i++){
            this->InsLine(1, NULL, this->GetQColumns());//(1, 0);
        }
    }
    if(QShiftedLines>=0){
        for(int i=1; i<=QLinesObj; i++){
            for(int j=FromN; j<=FromN-1+QAdded; j++){
                val=obj->GetComponent(i, j);
                this->SetComponent(val, QShiftedLines+i, QColsThisWas+j);
            }
        }
    }else{
        for(int i=1; i<=QLinesObj; i++){
            for(int j=FromN; j<=FromN-1+QAdded; j++){
                val=obj->GetComponent(i, j);
                this->SetComponent(val, i, QColsThisWas+j);                }
        }
    }
}




QString Matrix_Prototype::LineToString(int LineN, QString delimElem, bool useBrackets){
    double val;
    QString s="", sc;
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if(useBrackets)s+="[";
    if(LineN>=1 && LineN<=QLines && QColumns>0){
        for(int i=1; i<=QColumns-1; i++){
            val=this->GetComponent(LineN, i);
            sc.setNum(val);
            s+=sc;
            s+=delimElem;
        }
        val=this->GetComponent(LineN, QColumns);
        sc.setNum(val);
        s+=sc;
        if(useBrackets)s+="]";
    }
    return s;
}
QString Matrix_Prototype::ColumnToString(int ColN, QString delimElem, bool useBrackets){
    double val;
    QString s="", sc;
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    if(useBrackets)s+="[";
    if(ColN>=1 && ColN<=QColumns && QLines>0){
        for(int i=1; i<=QLines-1; i++){
            val=this->GetComponent(i, ColN);
            sc.setNum(val);
            s+=sc;
            s+=delimElem;
        }
        val=this->GetComponent(QLines, ColN);
        sc.setNum(val);
        s+=sc;
        if(useBrackets)s+="]";
    }
    return s;
}
QString Matrix_Prototype::ToString(QString delimElem, QString delimLines, bool useBrackets){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    QString s="", sc;
    if(useBrackets)s+="[";
    if(QLines>0 && QColumns>0){
        for(int i=1; i<=QColumns-1; i++){
            //sc=this->GetLineAsStr(i, delimElem, useBrackets);
            sc=this->LineToString(i, delimElem, useBrackets);
            s+=sc;
            s+=delimLines;
        }
        //sc=this->GetLineAsStr(QLines, delimElem, useBrackets);
        sc=this->LineToString(QLines, delimElem, useBrackets);
        s+=sc;
        if(useBrackets)s+="]";
    }
    return s;
}
void Matrix_Prototype::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
    //QString qs=this->GetAllLinesAsStr(delimElem, delimRow, useBrackets);
    QString qs=this->ToString(delimElem, delimRow, useBrackets);
    std::string ss=qs.toStdString();
    std::cout<<ss.c_str();
}

void Matrix_Prototype::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
    int QLines=this->GetQLines(), QColumns=this->GetQColumns();
    QString qs;
    std::string ss;
    if(useBrackets)std::cout<<"[";
    if(this->GetQLines()>0 && this->GetQColumns()>0){
        //qs=this->GetLineAsStr(1, delimElem, useBrackets);
        qs=this->LineToString(1, delimElem, useBrackets);
        ss=qs.toStdString();
        std::cout<<ss.c_str()<<std::endl;
        for(int i=2; i<=QLines-1; i++){
            if(useBrackets)std::cout<<" ";
            //qs=this->GetLineAsStr(i, delimElem, useBrackets);
            qs=this->LineToString(i, delimElem, useBrackets);
            ss=qs.toStdString();
            std::cout<<ss.c_str()<<std::endl;
        }
        if(useBrackets)std::cout<<" ";
        //s=this->GetLineAsStr(QLines, delimElem, useBrackets);
        qs=this->LineToString(QLines, delimElem, useBrackets);
        ss=qs.toStdString();
        std::cout<<ss.c_str()<<std::endl;
    }
    if(useBrackets)std::cout<<"]";
}//eofn

//};

// class Matrix_P2S{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_P2S::Matrix_P2S(int QLines, int QColumns, double val){
std::cout<<"Matrix_P2S constr (dbl, QL, QC) works"<<std::endl;
this->construct();
//this->Set(x, QLines, QColumns);
this->SetSize(QLines, QColumns);
for(int i=1; i<=QLines; i++){
    for(int j=1; j<=QColumns; j++){
        this->SetComponent(val, i, j);
    }
}
}
//Matrix_P2S::Matrix_P2S(int QLins, int QCols){
//    std::cout<<"Matrix_P2S constr (QL, QC) works"<<std::endl;
//    this->construct();
//    this->SetSize(QLins, QCols);
//}
Matrix_P2S::Matrix_P2S(double**y, int QLins, int QCols){
std::cout<<"Matrix_P2S constr (**dbl, QL, QC) works"<<std::endl;
this->construct();
this->Set(y, QLins, QCols);
}
Matrix_P2S::Matrix_P2S(std::vector<std::vector<double>>y){
std::cout<<"Matrix_P2S constr (vector<<dbl>>, QL, QC) works"<<std::endl;
this->construct();
this->Set(y);
}
Matrix_P2S::Matrix_P2S(double*y, int QLines, int QColumns){
std::cout<<"Matrix_P2S constr (*dbl, QL, QC) works"<<std::endl;
this->construct();
this->Set(y, QLines, QColumns);
}
Matrix_P2S::Matrix_P2S(std::vector<double>y, int QColumns){
std::cout<<"Matrix_P2S constr (vector<dbl>,  bool) works"<<std::endl;
this->construct();
this->Set(y, QColumns);
}
Matrix_P2S::Matrix_P2S(double x, double y, double z){
std::cout<<"Matrix_P2S constr (x, y, z) works"<<std::endl;
this->construct();
this->Set(x, y, z);
}
//Matrix_P2S::Matrix_P2S(double x, int QLines, int QColumns){
//    std::cout<<"Matrix_P2S constr (dbl, QL, QC) works"<<std::endl;
//    this->construct();
//    this->Set(x, QLines, QColumns);
//}
//
Matrix_P2S::~Matrix_P2S(){
std::cout<<"Matrix_P2S Destructor works"<<std::endl;
this->SetNull();
}
//
void Matrix_P2S::SetNull(){
if(this->y!=NULL){
    for(int i=1; i<=this->QLins; i++){
        delete[] this->y[i-1];
    }
    delete[] this->y;
}
this->y=NULL;
this->QLins=0;
this->QCols=0;
}
void Matrix_P2S::construct(){
this->y=NULL;
this->QLins=0;
this->QCols=0;
//
SetOne(0);
}
Matrix_Prototype* Matrix_P2S::CreateMatrix(){
return new Matrix_P2S();
}
Matrix_Prototype* Matrix_P2S::clone(){
return this;
}
int Matrix_P2S::GetTypeN() const{
return 121;//P/V, 1/2, S/L/A
}

//
void Matrix_P2S::SetSize(int QLins, int QCols){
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
//
int Matrix_P2S::GetQLines() const { return this->QLins; }
int Matrix_P2S::GetQColumns() const { return this->QCols; }


void Matrix_P2S::Set(double**y, int QLins, int QCols){
Matrix_Prototype::Set(y, QLins, QCols);
this->QLins=QLins;
this->QCols=QCols;
}
void Matrix_P2S::Set(std::vector<std::vector<double>>y){
this->QLins=y.size(), this->QCols=y[1-1].size();
Matrix_Prototype::Set(y);
}
void Matrix_P2S::Set(double*y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLins, QCols);
this->QLins=QLins;
this->QCols=QCols;
}
void Matrix_P2S::Set(std::vector<double>y, int QColumns){
Matrix_Prototype::Set(y, QColumns);
this->QCols=QColumns;
this->QLins=y.size()/QColumns;
}
void Matrix_P2S::Set(double x, double y, double z){
Matrix_Prototype::Set(x, y, z);
this->QLins=3;
this->QCols=1;
}
void Matrix_P2S::Set(double y, int QLines, int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
this->QCols=QColumns;
this->QLins=QLines;
}


double Matrix_P2S::GetComponent(int LineN, int ColN) const{
double y=0;
if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
    y=this->y[LineN-1][ColN-1];
}
return y;
}
void Matrix_P2S::SetComponent(double val, int LineN, int ColN){
if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
    this->y[LineN-1][ColN-1]=val;
}
}
//
void Matrix_P2S::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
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
void  Matrix_P2S::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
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
void  Matrix_P2S::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
int QL=this->GetQLines(), QC=this->GetQColumns();
Array2DSize size(QL,  QC);
double*dflt=new double;
(*(dflt))=0;
//template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
Array2DSetIneRow(                    this->y,              size,           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
delete dflt;
}
void  Matrix_P2S::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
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
void Matrix_P2S::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2S::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2S::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2S::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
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

void Matrix_P2S::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
Array2DInsExtRow(                          this->y,              size,           N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
delete defaultVal;
}
void Matrix_P2S::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
 Array2DInsExtRow(                          this->y,              size,           N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
 delete defaultVal;
}
void Matrix_P2S::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
Array2DInsIneRow(                    this->y,              size,              N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
delete defaultVal;
}
void Matrix_P2S::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
Array2DInsIneRow(                     this->y,              size,              N,                      x,                                0,       whatFromN,       QDefaultValsBefore,             defaultVal);
}
void Matrix_P2S::DelLine(int N){
Array2DSize size(this->GetQLines(), this->GetQColumns());
//Array1DDelElementFromN(this->y, QLines, N);
Array2DDelExtRow(this->y, size, N);
}
void Matrix_P2S::DelColumn(int N){
Array2DSize size(this->GetQLines(), this->GetQColumns());
//template<typename T>void Array2DDelIneRow(T**&X, Array2DSize&size, int N)
Array2DDelIneRow(this->y, size, N);
}






// };


//-------------------------------------------------------------------------------------------------------------------------

// class Matrix_P2L{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_P2L::Matrix_P2L(int QLines, int QColumns, double val){
std::cout<<"Matrix_P2L constr (dbl, QL, QC) works"<<std::endl;
this->construct();
this->SetSize(QLines, QColumns);
for(int i=1; i<=QLines; i++){
    for(int j=1; j<=QColumns; j++){
        this->SetComponent(val, i, j);
    }
}
}
Matrix_P2L::Matrix_P2L(double**y, int QLins, int QCols){
std::cout<<"Matrix_P2L constr (**dbl, QL, QC) works"<<std::endl;
this->construct();
this->Set(y, QLins, QCols);
}
Matrix_P2L::Matrix_P2L(std::vector<std::vector<double>>y){
std::cout<<"Matrix_P2L constr (vector<<dbl>>, QL, QC) works"<<std::endl;
this->construct();
this->Set(y);
}
Matrix_P2L::Matrix_P2L(double*y, int QLines, int QColumns){
std::cout<<"Matrix_P2L constr (*dbl, QL, QC) works"<<std::endl;
this->construct();
this->Set(y, QLines, QColumns);
}
Matrix_P2L::Matrix_P2L(std::vector<double>y, int QColumns){
std::cout<<"Matrix_P2L constr (vector<dbl>,  bool) works"<<std::endl;
this->construct();
this->Set(y, QColumns);
}
Matrix_P2L::Matrix_P2L(double x, double y, double z){
std::cout<<"Matrix_P2L constr (x, y, z) works"<<std::endl;
this->construct();
this->Set(x, y, z);
}
//Matrix_P2L::Matrix_P2L(double x, int QLines, int QColumns){
//    std::cout<<"Matrix_P2L constr (dbl, QL, QC) works"<<std::endl;
//    this->construct();
//    this->Set(x, QLines, QColumns);
//
//}
//
Matrix_P2L::~Matrix_P2L(){
std::cout<<"Matrix_P2L Destructor works"<<std::endl;
this->SetNull();
}
//
void Matrix_P2L::SetNull(){
if(this->y!=NULL){
    for(int i=1; i<=this->QLins; i++){
        delete[] this->y[i-1];
    }
    delete[] this->y;
}
this->y=NULL;
this->QLins=0;
this->QCols=0;
}
void Matrix_P2L::construct(){
this->y=NULL;
this->QLins=0;
this->QCols=0;
//
this->SetOne(0);
}
Matrix_Prototype* Matrix_P2L::CreateMatrix(){
return new Matrix_P2L();
}
Matrix_Prototype* Matrix_P2L::clone(){
return this;
}
int Matrix_P2L::GetTypeN() const{
return 121;//P/V, 1/2, S/L/A
}
//
void Matrix_P2L::SetSize(int QLins, int QCols){
Array2DSize size1(this->GetQLines(), this->GetQColumns());
Array2DSize size2(QLins, QCols);
Array2DSetSize(this->y, size1, size2);// *TDflt, preserve=true
this->QLins=QLins;
this->QCols=QCols;
}
//
int Matrix_P2L::GetQLines() const { return this->QLins; }
int Matrix_P2L::GetQColumns() const { return this->QCols; }


void Matrix_P2L::Set(double**y, int QLins, int QCols){
Matrix_Prototype::Set(y, QLins, QCols);
this->QLins=QLins;
this->QCols=QCols;
}
void Matrix_P2L::Set(std::vector<std::vector<double>>y){
this->QLins=y.size(), this->QCols=y[1-1].size();
Matrix_Prototype::Set(y);
}
void Matrix_P2L::Set(double*y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLins, QCols);
this->QLins=QLins;
this->QCols=QCols;
}
void Matrix_P2L::Set(std::vector<double>y, int QColumns){
Matrix_Prototype::Set(y, QColumns);
this->QCols=QColumns;
this->QLins=y.size()/QColumns;
}
void Matrix_P2L::Set(double x, double y, double z){
Matrix_Prototype::Set(x, y, z);
this->QLins=3;
this->QCols=1;
}
void Matrix_P2L::Set(double y, int QLines, int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
this->QCols=QColumns;
this->QLins=QLines;
}

double Matrix_P2L::GetComponent(int LineN, int ColN) const{
double y=0;
if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
    y=this->y[LineN-1][ColN-1];
}
return y;
}
void Matrix_P2L::SetComponent(double val, int LineN, int ColN){
if(LineN>=1 && LineN<=this->QLins && ColN>=1 && ColN<=this->QCols){
    this->y[LineN-1][ColN-1]=val;
}
}
//
void Matrix_P2L::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
std::vector<double>row;
if(N>=1 && N<=QLins){
    if(DefaultValsAreZerosNotOwn){
        //
        row=Array1DGetSubArray_byLs_PreMark_v1(x, L, 0.0, QCols, FromN, QDefaultBefore);
    }else{
        row=Array1DGetSubArray_byLs_PreMark_v1(x, L, this->y[N-1], QCols, FromN, QDefaultBefore, QCols);
    }
    for(int i=1; i<=QCols; i++){
        this->y[N-1][i-1]=row[i-1];
    }
}
}
void  Matrix_P2L::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
////template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
////template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
////template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
//Array2DSize size(this->GetQLines(), this->GetQColumns());
//double*defaultVal=new double;
// *defaultVal=0;
////Array2DSetExtRowN(T**&X,  const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
//Array2DSetExtRowN(this->y,                    size,           N,                      x,             defaultVal,      FromN,           QDfltValsBefore, true);
//delete defaultVal;
SetLine(N, x.data(), x.size(), FromN, QDfltValsBefore, DefaultValsAreOwnNotZeros);
}
void  Matrix_P2L::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
std::vector<double>row;
if(N>=1 && N<=QCols){
    if(DefaultValsAreOwnNotZeros=false){
        row=Array1DGetSubArray_byLs_PreMark_v1(x, L, 0.0, QCols, FromN, QDefaultBefore);//vikts: if 0 alt 0.0, S int S ak numoz et di error no fn co tal params oq
    }else{
        row=Array1DGetSubArray_byLs_PreMark_v1(x, L, this->y[N-1], QLins, FromN, QDefaultBefore, QLins);
    }
    for(int i=1; i<=QCols; i++){
        this->y[i-1][N-1]=row[i-1];
    }
}
}
void  Matrix_P2L::SetColumn(int N, std::vector<double>x, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
////template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
////template<typename T> void Array2DSetIneRowN(T**&X, Array2DSize&size, int IneRowN, std::vector<T>rowParam, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
////template<typename T> void Array2DSetIneRowN(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int IneRowN, T*DefaultValExt=NULL, int FromN=1, int DefaultValuesBefore=0, int IfNGTLmin_Ignore0DoNil1Add2Srtetch3=1)
//Array2DSize size(this->GetQLines(), this->GetQColumns());
//double*defaultVal=new double;
// *defaultVal=0;
////template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
//Array2DSetIneRow(                    this->y,              size,           N,                      x, whatN1,                   QDfltValsBefore, defaultVal);
//delete defaultVal;
SetColumn(N, x.data(), x.size(), FromN, QDefaultBefore, DefaultValsAreOwnNotZeros);
}
//
void Matrix_P2L::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
Array2DSize size(QLins, QCols);
std::vector<double>row;
//double *line=NULL, *ptr=NULL, Qv=0;
bool isRect=true;
row=Array1DGetSubArray_byLs_PreMark_v1(x, L, 0.0, QCols, whatN1, QDefaultValsBefore);
Array2DAddExtRow(this->y, size, row.data(), row.size(), whatN1, QDefaultValsBefore, isRect);
this->QLins=size.GetQExtRows();
//this->QCols=remains
}
void Matrix_P2L::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2L::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2L::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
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

void Matrix_P2L::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
Array2DInsExtRow(                          this->y,              size,           N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
delete defaultVal;
}
void Matrix_P2L::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
 Array2DSize size(this->GetQLines(), this->GetQColumns());
 double*defaultVal=new double;
 *defaultVal=0;
 //template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
 Array2DInsExtRow(                          this->y,              size,           N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
 delete defaultVal;
}
void Matrix_P2L::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
Array2DInsIneRow(                    this->y,              size,              N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
delete defaultVal;
}
void Matrix_P2L::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
Array2DInsIneRow(                     this->y,              size,              N,                      x,                                0,       whatFromN,       QDefaultValsBefore,             defaultVal);
}
void Matrix_P2L::DelLine(int N){
Array2DSize size(this->GetQLines(), this->GetQColumns());
//Array1DDelElementFromN(this->y, QLines, N);
Array2DDelExtRow(this->y, size, N);
}
void Matrix_P2L::DelColumn(int N){
Array2DSize size(this->GetQLines(), this->GetQColumns());
//template<typename T>void Array2DDelIneRow(T**&X, Array2DSize&size, int N)
Array2DDelIneRow(this->y, size, N);
}



// }


//----------------------------------------------------------------------------
//class Matrix_V2S{
//    std::vector<std::vector<double>>y;
//    public:
Matrix_V2S::Matrix_V2S(int QLins, int QCols, double val){
std::cout<<"Matrix_V2S constr (QL, QC) works"<<std::endl;
this->construct();
//this->SetSize(QLins, QCols);
this->Set(val, QLins, QCols);
}
Matrix_V2S::Matrix_V2S(double**y, int QLins, int QCols){
std::cout<<"Matrix_V2S constr (**dbl, QL, QC) works"<<std::endl;
this->construct();
this->Set(y, QLins, QCols);
}
Matrix_V2S::Matrix_V2S(std::vector<std::vector<double>>y){
std::cout<<"Matrix_V2S constr (vector<<dbl>>, QL, QC) works"<<std::endl;
this->construct();
this->Set(y);
}
Matrix_V2S::Matrix_V2S(double*y, int QLines, int QColumns){
std::cout<<"Matrix_V2S constr (*dbl, QL, QC) works"<<std::endl;
this->construct();
this->Set(y, QLines, QColumns);
}
Matrix_V2S::Matrix_V2S(std::vector<double>y, int QColumns){
std::cout<<"Matrix_V2S constr (vector<dbl>,  bool) works"<<std::endl;
this->construct();
this->Set(y, QColumns);
}
Matrix_V2S::Matrix_V2S(double x, double y, double z){
std::cout<<"Matrix_V2S constr (x, y, z) works"<<std::endl;
this->construct();
this->Set(x, y, z);
}
//
Matrix_V2S::~Matrix_V2S(){
//this->SetNull();//possible but no need
}
//
void Matrix_V2S::SetNull(){
this->y.clear();
}
void ::Matrix_V2S::construct(){
this->y.clear();
//
this->SetOne(0);
}
Matrix_Prototype* Matrix_V2S::CreateMatrix(){
return new Matrix_V2S();
}

Matrix_Prototype* Matrix_V2S::clone(){
return this;
}
int Matrix_V2S::GetTypeN() const{
return 221;//P/V, 1/2, S/L/A
}


void Matrix_V2S::SetSize(int QLins, int QCols){
//Array2DSize oldSize, newSize;
//newSize.Set(QLins, QCols);
Array2DSetSize(this->y, QLins, QCols);
}

int Matrix_V2S::GetQLines() const { return this->y.size(); }
int Matrix_V2S::GetQColumns() const { return this->y[1-1].size(); }
//
void Matrix_V2S::Set(double**y, int QLins, int QCols){
Matrix_Prototype::Set(y, QLins, QCols);
//this->QLins=QLins;
//this->QCols=QCols;
}
void Matrix_V2S::Set(std::vector<std::vector<double>>y){
//this->QLins=y.size(), this->QCols=y[1-1].size();
Matrix_Prototype::Set(y);
}
void Matrix_V2S::Set(double*y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
//this->QLins=QLins;
//this->QCols=QCols;
}
void Matrix_V2S::Set(std::vector<double>y, int QColumns){
Matrix_Prototype::Set(y, QColumns);
//this->QCols=QColumns;
//this->QLins=y.size()/QColumns;
}
void Matrix_V2S::Set(double x, double y, double z){
Matrix_Prototype::Set(x, y, z);
//this->QLins=3;
//this->QCols=1;
}
void Matrix_V2S::Set(double y, int QLines, int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
//this->QCols=QColumns;
//this->QLins=QLines;
}

//
double Matrix_V2S::GetComponent(int LineN, int ColN) const{
double y=0;
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    y=this->y[LineN-1][ColN-1];
}
return y;
}
void Matrix_V2S::SetComponent(double val, int LineN, int ColN){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    this->y[LineN-1][ColN-1]=val;
}
}
//
void  Matrix_V2S::SetLine(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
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
void  Matrix_V2S::SetLine(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
this->SetLine(N, x.data(), x.size(), whatN1, QDfltValsBefore, DefaulsAreZerosNotOwnVals);
}
void  Matrix_V2S::SetColumn(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
std::vector<double> row1;
Array1DAssign(row1, x, Q);
std::vector<double> row2;// = DefaulsAreZerosNotOwnVals==true? GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, this->GetQLines()); : GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, this->GetQLines());
std::vector<double> ColumnN=this->GetArrayOfColN(N);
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
void  Matrix_V2S::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
this->SetColumn(N, x.data(), x.size(),  whatN1, QDfltValsBefore, DefaulsAreOwnValsNotZeros);
}
//
void Matrix_V2S::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
    this->SetNull();
}
std::vector<double>row0, row;
Array1DAssign(row0, x, L);
row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
Array2DAddExtRow(this->y, row);
}
void Matrix_V2S::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
    this->SetNull();
}
std::vector<double> row;
row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQColumns());
Array2DAddExtRow(this->y, row);
}
void Matrix_V2S::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
    this->SetNull();
}
std::vector<double>row0, row;
Array1DAssign(row0, x, L);
row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
Array2DAddIneRow(this->y, row);
}
void Matrix_V2S::AddColumn(std::vector<double>x, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
    this->SetNull();
}
std::vector<double>row;
row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQLines());
Array2DAddIneRow(this->y, row);
}

void Matrix_V2S::InsLine(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
std::vector<double> row, row0;
Array1DAssign(row0, x, Q);
row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
Array2DInsExtRow(this->y, N, row);
}
void Matrix_V2S::InsLine(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
std::vector<double> row;//, row0;
//Array1DAssign(row0, x, Q);
row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQColumns());
Array2DInsExtRow(this->y, N, row);
}
void Matrix_V2S::InsColumn(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
std::vector<double> row, row0;
Array1DAssign(row0, x, Q);
row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
Array2DInsIneRow(this->y, N, row);
}
void Matrix_V2S::InsColumn(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns(), L=x.size();
std::vector<double> row;
row=GetNumericSubarray_byLs(x, whatN1, QDefaultValsBefore, this->GetQLines());
Array2DInsIneRow(this->y, N, row);
}
void Matrix_V2S::DelLine(int N){
Array2DDelExtRow(this->y, N);
}
void Matrix_V2S::DelColumn(int N){
Array2DDelIneRow(this->y, N);
}

//


// };
//};
//};




//----------------------------------------------------------------------------
//class Matrix_VL{
//    std::vector<std::vector<double>>y;
//    public:
Matrix_V2L::Matrix_V2L(int QLins, int QCols, double val){
//this-construct();
//this->SetSize(QLins, QCols);
this->Set(val, QLins, QCols);
}
Matrix_V2L::Matrix_V2L(double**y, int QLins, int QCols){
//this->construct();
this->Set(y, QLins, QCols);
}
Matrix_V2L::Matrix_V2L(std::vector<std::vector<double>>y){
//this->construct();
this->Set(y);
}
Matrix_V2L::Matrix_V2L(double*y, int QLines, int QColumns){
//this->construct();
this->Set(y, QLines, QColumns);
}
Matrix_V2L::Matrix_V2L(std::vector<double>y, int QColumns){
//this->construct();
this->Set(y, QColumns);
}
Matrix_V2L::Matrix_V2L(double x, double y, double z){
//this->construct();
this->Set(x, y, z);
}
//
//Matrix_V2L::Matrix_V2L(const Matrix_V2L&obj){
//    //this->construct();
//    this->Assign(obj);
//}
//
Matrix_V2L::~Matrix_V2L(){
//this->SetNull();//possible but no need
}

void Matrix_V2L::SetNull(){
int QLines=this->GetQLines();
//for(int i=1; i<=QLines; i++){//possible but no need
//    this->y[i-1].clear();
// }
this->y.clear();
}
void Matrix_V2L::construct(){ this->SetOne(); }//NOp;
//void Matrix_VB::SetNullIni(){ this->y=NULL; this->QLins=0; this->QCols=0; }

Matrix_Prototype* Matrix_V2L::CreateMatrix(){
 return new Matrix_V2L();
}
Matrix_Prototype* Matrix_V2L::clone(){
return this;
}
int Matrix_V2L::GetTypeN() const{ return MatrixTypeN_V2L; }


void Matrix_V2L::SetSize(int QLins, int QCols){
Array2DSetSize(this->y, QLins, QCols);
}


int Matrix_V2L::GetQLines() const { return this->y.size(); }
int Matrix_V2L::GetQColumns() const { return this->y[1-1].size(); }
//
void Matrix_V2L::Set(double**y, int QLins, int QCols){
Matrix_Prototype::Set(y, QLins, QCols);
//this->QLins=QLins;
//this->QCols=QCols;
}
void Matrix_V2L::Set(std::vector<std::vector<double>>y){
//this->QLins=y.size(), this->QCols=y[1-1].size();
Matrix_Prototype::Set(y);
}
void Matrix_V2L::Set(double*y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
//this->QLins=QLins;
//this->QCols=QCols;
}
void Matrix_V2L::Set(std::vector<double>y, int QColumns){
Matrix_Prototype::Set(y, QColumns);
//this->QCols=QColumns;
//this->QLins=y.size()/QColumns;
}
void Matrix_V2L::Set(double x, double y, double z){
Matrix_Prototype::Set(x, y, z);
//this->QLins=3;
//this->QCols=1;
}
void Matrix_V2L::Set(double y, int QLines, int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
//this->QCols=QColumns;
//this->QLins=QLines;
}
//
double Matrix_V2L::GetComponent(int LineN, int ColN) const{
double y=0;
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    y=this->y[LineN-1][ColN-1];
}
return y;
}
void Matrix_V2L::SetComponent(double val, int LineN, int ColN){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    this->y[LineN-1][ColN-1]=val;
}
}




void Matrix_V2L::SetLine(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
double*defaultVal=NULL;  //defaultVal=new double; (*(defaultVal))=0; // no need let em be random, af D wi be 0
int QLines=this->GetQLines(), QColumns=this->GetQColumns();//, Ladded;
int LreqCalcd=0, preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, QDefaultValuesBefore=0;
//std::vector<double> row1;
//Array1DAssign(row1, x, Q);
//std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
std::vector<double> row2;
//std::vector<double>* VP=NULL;
if(N>=1 && N<=QLines){
    if(DefaulsAreZerosNotOwnVals){
        //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
        row2= Array1DGetSubArray_byLs_PreMark_v1(x, Q, 0.0, QColumns, whatN1, QDfltValsBefore);
    }else{
        //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold,        T*DefaultRow, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, int dfltRowL_ifNegativeThanETLold=-1){
        row2 = Array1DGetSubArray_byLs_PreMark_v1(                                 x,        Q, this->y[N-1].data(),   QColumns,        whatN1,          QDfltValsBefore);
    }
    Array2DSetExtRowN(this->y, N, row2);
}
}
void Matrix_V2L::SetLine(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreZerosNotOwnVals){
this->SetLine(N, x.data(), x.size(), whatN1, QDfltValsBefore, DefaulsAreZerosNotOwnVals);
}
void Matrix_V2L::SetColumn(int N, double*x, int Q, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
//std::vector<double> row1;
//Array1DAssign(row1, x, Q);
std::vector<double> row2;// = DefaulsAreZerosNotOwnVals==true? GetNumericSubarray_byLs(row1, whatN1, QDfltValsBefore, this->GetQLines()); : GetNumericSubarray_byLs(row1, this->y[N-1], whatN1, QDfltValsBefore, this->GetQLines());
std::vector<double> ColumnN=this->GetArrayOfColN(N);
int QColumns=this->GetQColumns();
if(N>=1 && N<=QColumns){
    if(DefaulsAreOwnValsNotZeros){
        //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold,   T*DefaultRow, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0, int dfltRowL_ifNegativeThanETLold=-1){
        row2 = Array1DGetSubArray_byLs_PreMark_v1(                                 x,        Q, ColumnN.data(),   QColumns,          whatN1,        QDfltValsBefore);
    }else{
        //template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
        row2= Array1DGetSubArray_byLs_PreMark_v1(                                  x,        Q,            0.0,   QColumns,          whatN1,          QDfltValsBefore);
    }
    //template<typename T>Array2DSetIneRow(std::vector<std::vector<T>>&X, int IneRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
    Array2DSetIneRow(this->y, N, row2);
}
}
void Matrix_V2L::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaulsAreOwnValsNotZeros){
this->SetColumn(N, x.data(), x.size(),  whatN1, QDfltValsBefore, DefaulsAreOwnValsNotZeros);
}
//
void Matrix_V2L::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
    this->SetNull();
}
std::vector<double>row0, row;
Array1DAssign(row0, x, L);
//row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
//template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
row= Array1DGetSubArray_byLs_PreMark_v1(                                   x,        L,             0.0,   QColumns,          whatN1,       QDefaultValsBefore);
Array2DAddExtRow(this->y, row);
}
void Matrix_V2L::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
this->AddLine(x.data(), x.size(), whatN1, QDefaultValsBefore);
}
void Matrix_V2L::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
if((QLines==1 && QColumns==1 && L>1) || ((QLines==0 || QColumns==0)&&L>0)){
    this->SetNull();
}
std::vector<double>row0, row;
Array1DAssign(row0, x, L);
row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
Array2DAddIneRow(this->y, row);
}
void Matrix_V2L::AddColumn(std::vector<double>x, int whatN1, int QDefaultValsBefore){
this->AddColumn(x.data(), x.size(), whatN1, QDefaultValsBefore);
}

void Matrix_V2L::InsLine(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
std::vector<double> row;//, row0;
//Array1DAssign(row0, x, Q);
//row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQColumns());
//template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
row= Array1DGetSubArray_byLs_PreMark_v1(                                   x,        Q,            0.0,   QColumns,          whatN1,       QDefaultValsBefore);
Array2DInsExtRow(this->y, N, row);
}
void Matrix_V2L::InsLine(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
this->InsLine(N, x.data(), x.size(), whatN1, QDefaultValsBefore);
}
void Matrix_V2L::InsColumn(int N, double*x, int Q, int whatN1, int QDefaultValsBefore){
int QLines=this->GetQLines(), QColumns=this->GetQColumns();
std::vector<double> row;//, row0;
//Array1DAssign(row0, x, Q);
//row=GetNumericSubarray_byLs(row0, whatN1, QDefaultValsBefore, this->GetQLines());
//template <typename T>std::vector<T> Array1DGetSubArray_byLs_PreMark_v1(T*x, int Lold, T DefaultValue, int Lreq=0, int whatFromN=1, int FirstDefaultValues=0){
row= Array1DGetSubArray_byLs_PreMark_v1(                                   x,        Q,            0.0,     QLines,          whatN1,       QDefaultValsBefore);
Array2DInsIneRow(this->y, N, row);
}
void Matrix_V2L::InsColumn(int N, std::vector<double>x, int whatN1, int QDefaultValsBefore){
this->InsColumn(N, x.data(), x.size(), whatN1,  QDefaultValsBefore);
}
void Matrix_V2L::DelLine(int N){
Array2DDelExtRow(this->y, N);
}
void Matrix_V2L::DelColumn(int N){
Array2DDelIneRow(this->y, N);
}


// };
//};
//};

// class Matrix_A2P{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_P2A::Matrix_P2A(int QLins, int QCols, double val){
this->construct();
this->SetSize(QLins, QCols);
for(int i=1; i<=QLins; i++){
    for(int j=1; j<=QCols; j++){
        this->SetComponent(val, i, j);
    }
}
}
Matrix_P2A::Matrix_P2A(double**y, int QLins, int QCols){
this->construct();
this->Set(y, QLins, QCols);
}
Matrix_P2A::Matrix_P2A(std::vector<std::vector<double>>y){
this->construct();
this->Set(y);
}

Matrix_P2A::Matrix_P2A(double*y, int QLins, int QCols){
this->construct();
this->Set(y, QLins, QCols);
}
Matrix_P2A::Matrix_P2A(std::vector<double>y, int QCols){
this->construct();
this->Set(y, QCols);
}
Matrix_P2A::Matrix_P2A(double x, double y, double z){
this->construct();
this->Set(x, y, z);
}
//Matrix_P2A::Matrix_P2A(const Matrix_P2A&obj){
//    this->construct();
//    this->Assign(obj);
//}
void Matrix_P2A::construct(){
this->data.SetNullIni();
this->SetOne(0);
}
void Matrix_P2A::SetNull(){
this->data.SetNull();
}
//void Matrix_P2A::SetNullIni(){
//    this->data.SetNull();
//}
Matrix_P2A::~Matrix_P2A(){
this->SetNull();
}
//void Matrix_P2A::Assign(const Matrix_P2A&obj){
//    this->data=obj.data;
//}
//Matrix_P2A& Matrix_P2A::operator = (const Matrix_P2A&obj){
//    this->Assign(obj);
//    return*this;
//}
void Matrix_P2A::SetSize(int QLins, int QCols){
double*dflt=new double;
(*(dflt))=0;
this->data.SetSize(QLins, QCols, true, dflt);
delete dflt;
}


int Matrix_P2A::GetQLines() const { return this->data.GetQExtRows(); }
int Matrix_P2A::GetQColumns() const { return this->data.GetMaxLength(); }
//
void Matrix_P2A::Set(double**y, int QLins, int QCols){
Matrix_Prototype::Set(y, QLins, QCols);
}

void Matrix_P2A::Set(std::vector<std::vector<double>>y){
Matrix_Prototype::Set(y);
}
void Matrix_P2A::Set(double*y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
}
void Matrix_P2A::Set(std::vector<double>y, int QColumns){
Matrix_Prototype::Set(y, QColumns);
}
void Matrix_P2A::Set(double x, double y, double z){
Matrix_Prototype::Set(x, y, z);
}
void Matrix_P2A::Set(double y, int QLines, int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
}
//
double Matrix_P2A::GetComponent(int LineN, int ColN) const{
double y=0;
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    y=this->data.GetElement_AsVal(LineN, ColN);
}
return y;
}
void Matrix_P2A::SetComponent(double val, int LineN, int ColN){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    this->data.SetElement(val, LineN, ColN);
}
}

Matrix_Prototype* Matrix_P2A::CreateMatrix(){
return new Matrix_P2A();
}

Matrix_Prototype* Matrix_P2A::clone(){
return this;
}
int Matrix_P2A::GetTypeN() const{
return MatrixTypeN_P2A;//P/V, 1/2, S/L/A
}



//
void Matrix_P2A::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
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
void  Matrix_P2A::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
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
void  Matrix_P2A::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
int QL=this->GetQLines(), QC=this->GetQColumns();
Array2DSize size(QL,  QC);
double*dflt=new double;
(*(dflt))=0;
//template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
this->data.SetIneRow(           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
delete dflt;
}
void  Matrix_P2A::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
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
void Matrix_P2A::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2A::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2A::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_P2A::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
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
void Matrix_P2A::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
this->data.InsExtRow(         N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
delete defaultVal;
}
void Matrix_P2A::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
this->data.InsExtRow(      N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
delete defaultVal;
}
void Matrix_P2A::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
this->data.InsIneRow(       N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
delete defaultVal;
}
void Matrix_P2A::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//void InsIneRow(int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL);
this->data.InsIneRow(         N,                       x,                                0,      whatFromN,        QDefaultValsBefore,   defaultVal);
delete defaultVal;

}

void  Matrix_P2A::DelLine(int N){
this->data.DelExtRowN(N);
}
void Matrix_P2A::DelColumn(int N){
this->data.DelIneRowN(N);
}







// }




// class Matrix_A2V{
//     double**y;
//     int QLins, QCols;
//     public:
Matrix_V2A::Matrix_V2A(int QLins, int QCols, double val){
//this->construct();
this->SetSize(QLins, QCols);
this->Set(val,QLins, QCols);
}
Matrix_V2A::Matrix_V2A(double**y, int QLins, int QCols){
 //this->construct();
 this->Set(y, QLins, QCols);
}
Matrix_V2A::Matrix_V2A(std::vector<std::vector<double>>y){
 //this->construct();
 this->Set(y);
}

Matrix_V2A::Matrix_V2A(double*y, int QLines, int QColumns){
//this->construct();
this->Set(y, QLines, QColumns);
}
Matrix_V2A::Matrix_V2A(std::vector<double>y, int QColumns){
//this->construct();
this->Set(y,  QColumns);
}
Matrix_V2A::Matrix_V2A(double x, double y, double z){
//this->construct();
this->Set(x, y, z);
}

//void Matrix_A2V::construct(){ this->SetNullIni(); }
void Matrix_V2A::SetNull(){
this->data.SetNull();
}
//void Matrix_A2V::SetNullIni(){ this->data.SetNull(); }
Matrix_V2A::~Matrix_V2A(){
this->SetNull();
}


void Matrix_V2A::SetSize(int QLins, int QCols){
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

//int GetQExtRows() const;
//template<typename T>int  Array2D_PS<T>::GetQExtRows() const
//int GetQLines() const;
int Matrix_V2A::GetQLines() const { return this->data.GetQExtRows(); }
int Matrix_V2A::GetQColumns() const { return this->data.GetMaxLength(); }

void Matrix_V2A::Set(double**y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLines,  QColumns);
}
void Matrix_V2A::Set(std::vector<std::vector<double>>y){
Matrix_Prototype::Set(y);
}
void Matrix_V2A::Set(double*y, int QLines,  int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
}
void Matrix_V2A::Set(std::vector<double>y, int QColumns){
Matrix_Prototype::Set(y, QColumns);
}
void Matrix_V2A::Set(double x, double y, double z){
Matrix_Prototype::Set(x, y, z);
}
void Matrix_V2A::Set(double y, int QLines, int QColumns){
Matrix_Prototype::Set(y, QLines, QColumns);
}

double Matrix_V2A::GetComponent(int LineN, int ColN) const{
double y=0;
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    y=this->data.GetElement_AsVal(LineN, ColN);
}
return y;
}
void Matrix_V2A::SetComponent(double val, int LineN, int ColN){
int QLins=this->GetQLines(), QCols=this->GetQColumns();
if(LineN>=1 && LineN<=QLins && ColN>=1 && ColN<=QCols){
    this->data.SetElement(val, LineN, ColN);
}
}
void Matrix_V2A::construct(){
//NOp;
}
Matrix_Prototype* Matrix_V2A::CreateMatrix(){
return new Matrix_V2A();
}

Matrix_Prototype* Matrix_V2A::clone(){
return this;
}
int Matrix_V2A::GetTypeN() const{
return MatrixTypeN_V2A;
}


//
void Matrix_V2A::SetLine(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreZerosNotOwn){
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
void  Matrix_V2A::SetLine(int N, std::vector<double>x, int FromN, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
//template<typename T> void Array2DSetExtRowN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
//template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
//template<typename T> void Array2DSetExtRowN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
Array2DSize size(this->GetQLines(), this->GetQColumns());
//std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
//std::vector<double> GetNumericSubarray_byLs(std::vector<double> x, std::vector<double> ArrOfDfltVals, int FromN=1, int QDefaultValuesBefore=0, int LreqGiven=0);
std::vector<double>row=GetNumericSubarray_byLs(x, FromN, QDfltValsBefore, this->GetQColumns());
//double*defaultVal=new double;
// *defaultVal=0;
//Array2DSetExtRowN(T**&X,  const Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
//void SetExtRow(int ExtRowN, std::vector<T>rowParam, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, T*DefaultValParam=NULL, bool DefaultIsSpecNotOwn=false);
this->data.SetExtRow(      N,                    row,         FromN,       QDfltValsBefore,                        true);
//if(x.siz)
//delete defaultVal;
}
void  Matrix_V2A::SetColumn(int N, double*x, int L, int FromN, int QDefaultBefore, bool DefaultValsAreOwnNotZeros){
int QL=this->GetQLines(), QC=this->GetQColumns();
Array2DSize size(QL,  QC);
double*dflt=new double;
(*(dflt))=0;
//template<typename T>Array2DSetIneRow(T**&X, Array2DSize& size, int IneRowN, T*rowParam=NULL, int wholeRowL=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL, bool ExistingInsteadOfDefault=true, bool ExistingOnlyForGTLminNotIgnore=false, bool LastPossIfNotRectAtPos0NotIgnore=false){
this->data.SetIneRow(           N,               x,               L,           FromN,       QDefaultBefore,             dflt,                    DefaultValsAreOwnNotZeros);//            ExistingOnlyForGTLminNotIgnore,      LastPossIfNotRectAtPos0NotIgnore);
delete dflt;
}
void  Matrix_V2A::SetColumn(int N, std::vector<double>x, int whatN1, int QDfltValsBefore, bool DefaultValsAreOwnNotZeros){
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
void Matrix_V2A::AddLine(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_V2A::AddLine(std::vector<double>x, int whatN1, int QDefaultValsBefore){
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
void Matrix_V2A::AddColumn(double*x, int L, int whatN1, int QDefaultValsBefore){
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
void Matrix_V2A::AddColumn(std::vector<double>x, int FromN, int QDefaultValsBefore){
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

void Matrix_V2A::InsLine(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true, TValsShowHide*vsh=NULL){
this->data.InsExtRow(         N,             L,                 x,             defaultVal,           FromN,             QDefaultBefore,                 true);
delete defaultVal;
}
void Matrix_V2A::InsLine(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T> void Array2DInsExtRow(T**&X,  Array2DSize&size, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int whatFromN=1, int QDefaultValuesBefore=0, bool KeepIfRect=true){
this->data.InsExtRow(      N,                      x,             defaultVal,       whatFromN,        QDefaultValsBefore,                  true);
delete defaultVal;
}
void Matrix_V2A::InsColumn(int N, double*x, int L, int FromN, int QDefaultBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
this->data.InsIneRow(       N,               x,               L,                                0,           FromN,          QDefaultBefore,     defaultVal);
delete defaultVal;
}
void Matrix_V2A::InsColumn(int N, std::vector<double>x, int whatFromN, int QDefaultValsBefore){
Array2DSize size(this->GetQLines(), this->GetQColumns());
double*defaultVal=new double;
*defaultVal=0;
//template<typename T>Array2DInsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL){
//void InsIneRow(int IneRowPosN, T*rowParam=NULL, int wholeRowL=0, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL);
//void InsIneRow(T**&X, Array2DSize& size, int IneRowPosN, std::vector<T>rowParam, int IfAfterLminIgnore0Stretch2=0, int whatFromN=1, int QDefaultValsBefore=0, T*DefaultValParam=NULL);
this->data.InsIneRow(      N,                      x,                                0,       whatFromN,       QDefaultValsBefore,             defaultVal);
}
void Matrix_V2A::DelLine(int N){
Array2DSize size(this->GetQLines(), this->GetQColumns());
//Array1DDelElementFromN(this->y, QLines, N);
//
this->data.DelExtRowN(N);
}
void Matrix_V2A::DelColumn(int N){
Array2DSize size(this->GetQLines(), this->GetQColumns());
//template<typename T>void Array2DDelIneRow(T**&X, Array2DSize&size, int N)
//
this->data.DelIneRowN(N);
}




//class Matrix{
//    Matrix_Prototype*data;
//public:
Matrix::Matrix(int QLines, int QColumns, double val, int TypeN){
    switch(TypeN){
        case MatrixTypeN_P2S:

        break;

    }
}
Matrix::Matrix(double**y, int QLines, int QColumns, int TypeN){
    this->construct(TypeN);
    this->data->Set(y, QLines, QColumns);
}
Matrix::Matrix(double*y, int QLines, int QColumns, int TypeN){
    this->construct(TypeN);
    this->data->Set(y, QLines, QColumns);
}
Matrix::Matrix(std::vector<std::vector<double>>y, int QLines, int QColumns, int TypeN){
    this->construct(TypeN);
    this->data->Set(y);
}
Matrix::Matrix(std::vector<double>y, int QColumns, int TypeN){
    this->construct(TypeN);
    this->data->Set(y, QColumns);
}
//
Matrix::Matrix(const Matrix&obj){
    this->construct(obj.GetTypeN());
    this->Assign(obj);
}
//
Matrix::~Matrix(){
    delete this->data;
}

//
void Matrix::construct(int TypeN){
    switch(TypeN){
        case MatrixTypeN_P2S:
            this->data=new Matrix_P2S();
        break;
        case MatrixTypeN_P2L:
            this->data=new Matrix_P2L();
        break;
        case MatrixTypeN_P2A:
            this->data=new Matrix_P2A();
        break;
        case MatrixTypeN_V2S:
            this->data=new Matrix_V2S();
        break;
        case MatrixTypeN_V2L:
            this->data=new Matrix_V2L();
        break;
        case MatrixTypeN_V2A:
            this->data=new Matrix_V2A();
        break;
        //rest not written yet
        //case MatrixTypeN_P1S:
        //    this->data=new Matrix_P1S();
        //break;
        //case MatrixTypeN_P1L:
        //    this->data=new Matrix_P1L();
        //break;
        //case MatrixTypeN_P1A:
        //    this->data=new Matrix_P1A();
        //break;
        //case MatrixTypeN_V1S:
        //    this->data=new Matrix_V1S();
        //break;
        //case MatrixTypeN_V1L:
        //    this->data=new Matrix_V1L();
        //break;
        //case MatrixTypeN_V1A:
        //    this->data=new Matrix_V1A();
        //break;
    }
}//construct

void Matrix::SetNull(){
    this->data->SetNull();
    delete this->data;
}

//void Matrix::SetNullIni();//no need
void  Matrix::SetOne(double val){
    this->data->SetOne(val);
}

//
void  Matrix::Assign(const Matrix&obj){
    std::vector<std::vector<double>>content2D=obj.GetContentAsVector2DByLines();
    std::vector<double>content1D=obj.GetContentAsVector1DByLines();
    int QLines1, QLines2, QColumns1, QColumns2, TypeN1, TypeN2;
    TypeN1=this->GetTypeN();
    TypeN2=obj.GetTypeN();
    QLines1=this->GetQLines();
    QLines2=obj.GetQLines();
    QColumns1=this->GetQColumns();
    QColumns2=obj.GetQColumns();
    if(QLines1==QLines2 && QColumns1==QColumns2 && TypeN1==TypeN2){
        //NOp;
    }else{
        delete this->data;
    }
    this->Set(content1D, QColumns2);
}

Matrix& Matrix::operator = (const Matrix&obj){
    this->Assign(obj);
    return *this;
}

//


void Matrix::Set(int QLines, int QColumns, double val, int TypeN){
    this->data->Set(val, QLines, QColumns);
    if(TypeN!=this->GetTypeN()){
        this->SetTypeN(TypeN);
    }
}

void Matrix::Set(double**y, int QLines, int QColumns, int TypeN){
    this->data->Set(y, QLines, QColumns);
    if(TypeN!=this->GetTypeN()){
        this->SetTypeN(TypeN);
    }
}

void Matrix::Set(double*y, int QLines, int QColumns, int TypeN){
    this->data->Set(y, QLines, QColumns);
    if(TypeN!=this->GetTypeN()){
        this->SetTypeN(TypeN);
    }
}

void Matrix::Set(std::vector<std::vector<double>>y, int TypeN){
    this->data->Set(y);
    if(TypeN!=this->GetTypeN()){
        this->SetTypeN(TypeN);
    }
}

void Matrix::Set(std::vector<double>y, int QColumns, int TypeN){
    this->data->Set(y, QColumns);
    if(TypeN!=this->GetTypeN()){
        this->SetTypeN(TypeN);
    }
}

//
int Matrix::GetQLines() const { return this->data->GetQLines(); }
int Matrix::GetQColumns() const { return this->data->GetQColumns(); }
//
void Matrix::SetComponent(double val, int LineN, int ColN){
    this->data->SetComponent(val, LineN, ColN);
}
double Matrix::GetComponent(int LineN, int ColN) const {
    return this->data->GetComponent(LineN, ColN);
}
//
void  Matrix::SetSize(int QLines, int QColumns){
    this->data->SetSize(QLines, QColumns);
}

void Matrix::SetLineN(int rowN, double*x, int QValues, int whatN1, int QDfltsBefore, bool DefaulsAreZerosNotOwnVals){
    this->data->SetLine(rowN, x, QValues, whatN1, QDfltsBefore, DefaulsAreZerosNotOwnVals);
}

void Matrix::SetLineN(int rowN, std::vector<double>x, int whatN1, int QDfltsBefore, bool DefaulsAreZerosNotOwnVals){
    this->data->SetLine(rowN, x, whatN1, QDfltsBefore, DefaulsAreZerosNotOwnVals);
}
void Matrix::SetColumnN(int rowN,double*x, int QValues, int whatN1, int QDfltsBefore, bool DefaulsAreZerosNotOwnVals){
    this->data->SetColumn(rowN, x, QValues, whatN1, QDfltsBefore, DefaulsAreZerosNotOwnVals);
}

void Matrix::SetColumnN(int rowN,std::vector<double>x, int whatN1, int QDfltsBefore, bool DefaulsAreZerosNotOwnVals){
    this->data->SetColumn(rowN, x, whatN1, QDfltsBefore, DefaulsAreZerosNotOwnVals);
}

void Matrix::AddLine(double*x, int QValues, int whatN1, int QDfltsBefore){
    this->data->AddLine(x, QValues, whatN1, QDfltsBefore);
}

void Matrix::AddLine(std::vector<double>x, int whatN1, int QDfltsBefore){
    this->data->AddLine(x, whatN1, QDfltsBefore);
}

void Matrix::AddColumn(double*x, int QValues, int whatN1, int QDfltsBefore){
    //virtual void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0)=0;
    this->data->AddColumn(x, QValues, whatN1, QDfltsBefore);
}

void Matrix::AddColumn(std::vector<double>x, int whatN1, int QDfltsBefore){
    this->data->AddColumn(x, whatN1, QDfltsBefore);
}
void Matrix::InsLineN(int rowN, double*x, int QValues, int whatN1, int QDfltsBefore){
    this->data->InsLine(rowN, x, QValues, whatN1, QDfltsBefore);
}

void Matrix::InsLineN(int rowN, std::vector<double>x, int whatN1, int QDfltsBefore){
    this->data->InsLine(rowN, x, whatN1, QDfltsBefore);
}

void Matrix::InsColumnN(int rowN, double*x, int QValues, int whatN1, int QDfltsBefore){
    this->data->InsColumn(rowN, x, QValues, whatN1, QDfltsBefore);
}

void Matrix::InsColumnN(int rowN, std::vector<double>x, int whatN1, int QDfltsBefore){
    this->data->InsColumn(rowN, x, whatN1, QDfltsBefore);
}

void Matrix::DelLineN(int rowN){
    this->data->DelLine(rowN);
}

void Matrix::DelColumnN(int rowN){
    this->data->DelColumn(rowN);
}
//
void Matrix::SetX(double val){
    this->data->SetX(val);
}
void Matrix::SetY(double val){
    this->data->SetY(val);
}
void Matrix::SetZ(double val){
    this->data->SetZ(val);
}
double Matrix::GetX(){
    return this->data->GetX();
}
double Matrix::GetY(){
   return this->data->GetY();
}
double Matrix::GetZ(){
   return this->data->GetZ();
}
//
void Matrix::SetTypeN(int TypeN){
        Matrix_Prototype*M;
        int QLines=this->GetQLines(), QColumns=this->GetQColumns();
        switch(TypeN){
            case MatrixTypeN_P2S:
                M=new Matrix_P2S();
                //this->data=new Matrix_P2S();
            break;
            case MatrixTypeN_P2L:
                M=new Matrix_P2L();
            break;
            case MatrixTypeN_P2A:
                M=new Matrix_P2A();
            break;
            case MatrixTypeN_V2S:
                M=new Matrix_V2S();
            break;
            case MatrixTypeN_V2L:
                M=new Matrix_V2L();
            break;
            case MatrixTypeN_V2A:
                M=new Matrix_V2A();
            break;
            //rest not written yet
            //case MatrixTypeN_P1S:
            //    M=new Matrix_P1S();
            //break;
            //case MatrixTypeN_P1L:
            //    M=new Matrix_P1L();
            //break;
            //case MatrixTypeN_P1A:
            //    M=new Matrix_P1A();
            //break;
            //case MatrixTypeN_V1S:
            //    M=new Matrix_V1S();
            //break;
            //case MatrixTypeN_V1L:
            //    M=new Matrix_V1L();
            //break;
            //case MatrixTypeN_V1A:
            //    M=new Matrix_V1A();
            //break;
        }
        //M->SetSize(this->GetQLines(), this->GetQColumns());
        M->Set(this->GetContentAsVector1DByLines(), this->GetQColumns());
        delete this->data;
        this->data=M;
    }

    int Matrix::GetTypeN() const{
        int TypeN=0;
        if(this->data!=NULL)TypeN=this->data->GetTypeN();
        return TypeN;
    }
    //
    std::vector<double> Matrix::GetLineNAsStdVector(int rowN) const{
        return this->data->GetArrayOfLineN(rowN);
    }
    std::vector<double> Matrix::GetColumnNAsStdVector(int rowN) const{
        return this->data->GetArrayOfColN(rowN);
    }
    std::vector<double> Matrix::GetContentAsVector1DByLines() const{
        return this->data->GetContentAsArray1DByLines();
    }

    std::vector<std::vector<double>> Matrix::GetContentAsVector2DByLines() const{
        return this->data->GetContentAsArray2DByLines();
    }
    Matrix Matrix::Get(int Line1N, int Col1N, int Line2N, int Col2N) const{//ne finished!
        Matrix R;
        std::vector<double>row;
        int QLinesIni=this->GetQLines(), QColumnsIni=this->GetQColumns(),
            QLinesFin, QColumnsFin;
        if(Line1N<0) Line1N+=QLinesIni+1;
        if(Line2N<0) Line2N+=QLinesIni+1;
        if(Col1N<0) Col1N+=QColumnsIni+1;
        if(Col2N<0) Col2N+=QColumnsIni+1;
        if(Line2N>=Line1N){
            QLinesFin=Line2N-Line1N;
            if(Col2N>=Col1N){
                QColumnsFin=Col2N-Col1N;
                R.SetSize(QLinesFin, QColumnsFin);
                for(int i=1; i<=QColumnsFin; i++){
                    row.push_back(0);
                }
                if(Line1N<0){
                    for(int i=Line1N; i<=0; i++){//works nur if Line1n<0
                        R.AddLine(row);
                    }
                    for(int i=1; i<=Line2N; i++){

                    }
                }
            }else{

            }
        }else{
            if(Col2N>=Col1N){

            }else{

            }
        }
    }
    Matrix Matrix::GetVectorOfColN(int ColN) const{
        std::vector<double>ColVct=this->GetColumnNAsStdVector(ColN);
        Matrix M(ColVct, 1, this->GetTypeN());
        return M;
    }
    Matrix Matrix::GetVectorOfLineN(int LineN) const{
        std::vector<double>LinVct=this->GetLineNAsStdVector(LineN);
        Matrix M(LinVct, 1, this->GetTypeN());
        return M;
    }

    Matrix Matrix::GetLineN_AsHorisontalMatrix(int LineN) const{
        std::vector<double>LinVct=this->GetLineNAsStdVector(LineN);
        Matrix M(LinVct, this->GetQColumns(), this->GetTypeN());
        return M;
    }
    //
    //void ConcatAdding(const Matrix&M, int QShiftedCols=0, int FromN=1, int QAdded=0);
    //void ConcatStretching(const Matrix&M, int QShiftedLines=0, int FromN=1, int QAdded=0);
    //
    void Matrix::ConcatAdding(const Matrix&M, int QShiftedCols, int FromN, int QAdded){
        //this->data->ConcatAdding(&M.data, QShiftedCols, FromN, QAdded); //so error: no match - qob?
        Matrix_Prototype*MP;
        MP=M.data->clone();
        this->data->ConcatAdding(MP, QShiftedCols, FromN, QAdded);
    }

    void Matrix::ConcatStretching(const Matrix&M, int QShiftedLines, int FromN, int QAdded){
        //this->data->ConcatStretching(&(M.data), QShiftedLines, FromN, QAdded); //so error: no match - qob?
        Matrix_Prototype*MP;
        MP=M.data;
        this->data->ConcatStretching(MP, QShiftedLines, FromN, QAdded);
    }

    //
    void Matrix::Transpose(){
        int QLines=this->GetQLines(), QColumns=this->GetQColumns();
        //Matrix_Prototype*M=new Matrix(QColumns, QLines, 0, this->GetTypeN());
        Matrix_Prototype*M1=new Matrix_V2L(QColumns, QLines);//vikts: 0.0, if 0 ecri no match!
        Matrix M2(QColumns, QLines, 0, this->GetTypeN());
        double val;
        for(int i=1; i<=QLines; i++){
            for(int j=1; j<=QColumns; j++){
                val=this->GetComponent(i, j);
                //M->SetComponent(val, j, i);
                M1->SetComponent(val, j, i);
                M2.SetComponent(val, j, i);
            }
        }
        delete this->data;
        this->data=M1;
    }

    Matrix Matrix::GetTransposed() const{
        int QLines=this->GetQLines(), QColumns=this->GetQColumns();
        Matrix M(QColumns, QLines, 0, this->GetTypeN());
        double val;
        for(int i=1; i<=QLines; i++){
            for(int j=1; j<=QColumns; j++){
                val=this->GetComponent(i, j);
                M.SetComponent(val, j, i);
            }
        }
        return M;
    }


    Matrix Matrix::GetMinor(int LineN, int ColN) const
    {
        Matrix M;
        M=*this;
        // M = this.DelLineTo(LineN);
        // M = M.DelColTo(ColN);
        M.DelLineN(LineN);
        M.DelColumnN(ColN);
        return M;
    }

    void Matrix::LeaveMinor(int LineN, int ColumnN)
    {
         this->DelColumnN(ColumnN);
         this->DelLineN(LineN);
    }

    double Matrix::determinant() const{
        double r=0, d, AlgSpl;
        int RowN;
        int QColumns=this->GetQColumns(), QLines=this->GetQLines();
        if(QColumns != QLines) return 666;
        else{
            if (QLines == 1){
                r = this->GetComponent(1, 1);
            }else if (QLines == 2){
                r = this->GetComponent(1, 1) * this->GetComponent(2, 2) - this->GetComponent(1, 2) * this->GetComponent(2, 1);
            }else if (QLines == 3){
                r = this->GetComponent(1, 1) * this->GetComponent(2, 2) * this->GetComponent(3, 3) + this->GetComponent(1, 3) * this->GetComponent(2, 1) * this->GetComponent(3, 2) + this->GetComponent(3, 1) * this->GetComponent(1, 2) * this->GetComponent(2, 3) -
                    this->GetComponent(1, 3) * this->GetComponent(2, 2) * this->GetComponent(3, 1) - this->GetComponent(1, 1) * this->GetComponent(2, 3) * this->GetComponent(3, 2) - this->GetComponent(3, 3) * this->GetComponent(1, 2) * this->GetComponent(2, 1);
            }else{
                RowN = 1;
                r = 0;
                for(int j = 1; j <= QColumns; j++){
                    r += GetComponent(RowN, j) * AlgSuppl(RowN, j);
                }
            }
        }
        return r;
    }
    double Matrix::AlgSuppl(int LineN, int ColumnN) const
    {
         double d, r;
         int QLines=this->GetQLines(), QColumns=this->GetQColumns();
         Matrix M;// in |C# wa M = new Matrix();
         if ((LineN < 1) || (LineN > QLines) || (ColumnN < 1) || (ColumnN > QColumns))
         {
             r = 666;
         }
         else
         {
             M = *this;
             M = GetMinor(LineN, ColumnN);
             d = M.determinant();
             r = d;
             if ((LineN + ColumnN)%2 != 0)
             {
                 r *= (-1);
             }
         }
         return r;
    }

    Matrix Matrix::GetInverted() const
    {
        Matrix MIR;
        double det = this->determinant();
        MIR = this->GetUnionMatrix();
        if (det != 0) MIR = MIR * (1 / det);
        return MIR;
    }
    void Matrix::Invert()
    {
        Matrix MIR;
        double det = this->determinant();
        MIR = this->GetUnionMatrix();
        if (det != 0) MIR = MIR * (1 / det);
        this->Assign(MIR);
    }

    Matrix Matrix::GetUnionMatrix() const
    {
         int QLines = this->GetQLines(), QColumns = this->GetQColumns();
         int TQLines = QColumns, TQColumns = QLines;
         //Matrix MT = new Matrix();
         //MT = this.TransposeTo();
         Matrix MUR;//in C# = new Matrix();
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

    void Matrix::ToUnion(){
        int QLines = this->GetQLines(), QColumns = this->GetQColumns();
        int TQLines = QColumns, TQColumns = QLines;
        //Matrix MT = new Matrix();
        //MT = this.TransposeTo();
        Matrix MUR;//in C# = new Matrix();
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
        this->Assign(MUR);
    }

    //
    QString Matrix::LineToString(int LineN, QString delim, bool useBrackets){
        QString R;
        R=this->data->LineToString(LineN, delim, useBrackets);
        return R;
    }

    QString Matrix::ColumnToString(int ColN, QString delim, bool useBrackets){
        QString R;
        R=this->data->ColumnToString(ColN, delim, useBrackets);
        return R;
    }

    QString Matrix::ToString(QString delimElem, QString delimRow, bool useBrackets){
        QString R;
        R=this->data->ToString(delimElem, delimRow, useBrackets);
        return R;
    }

    QString Matrix::GetLineAsStr(int LineN, QString delimElem, bool useBrackets){
        QString R;
        //R=this->data->GetLineAsStr(LineN, delimElem, useBrackets);
        R=this->data->LineToString(LineN, delimElem, useBrackets);
        return R;
    }
    QString Matrix::GetColumnAsStr(int ColN, QString delimElem, bool useBrackets){
        QString R;
        //=this->data->GetColumnAsStr(ColN, delimElem, useBrackets);
        R=this->data->ColumnToString(ColN, delimElem, useBrackets);
        return R;
    }

    QString Matrix::GetAllLinesAsStr(QString delimElem, QString delimLines, bool useBrackets){
        QString R;
        //R=this->data->GetAllLinesAsStr(delimElem, delimLines, useBrackets);
        R=this->data->ToString(delimElem, delimLines, useBrackets);
        return R;
    }

    void Matrix::StdCOut1D(QString delimElem, QString delimRow, bool useBrackets){
        this->data->StdCOut1D(delimElem, delimRow, useBrackets);
    }

    void Matrix::StdCOut2D(QString delimElem, QString delimRow, bool useBrackets){
        this->data->StdCOut2D(delimElem, delimRow, useBrackets);
    }

//};


    Matrix operator +(const Matrix& M1, const Matrix& M2){
        double x3, x1, x2;
        Matrix M3;
        int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
        if(QL1==0 || QC1==0 || QL1!=QL2 || QC1!=QC2){
            //NOP;
        }else{
            QL3=QL1;
            QC3=QC2;
            M3.SetSize(QL3, QC3);
            for(int i=1; i<=QL3; i++){
                for(int j=1; j<=QC3; j++){
                    x1=M1.GetComponent(i, j);
                    x2=M2.GetComponent(i, j);
                    x3=x1+x2;
                    M3.SetComponent(x3, i, j);
                }
            }
        }
        return M3;
    }


    Matrix operator -(const Matrix& M1, const Matrix& M2){
        double x3, x1, x2;
        Matrix M3;
        int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
        if(QL1==0 || QC1==0 || QL1!=QL2 || QC1!=QC2){
            //NOP;
        }else{
            QL3=QL1;
            QC3=QC2;
            M3.SetSize(QL3, QC3);
            for(int i=1; i<=QL3; i++){
                for(int j=1; j<=QC3; j++){
                    x1=M1.GetComponent(i, j);
                    x2=M2.GetComponent(i, j);
                    x3=x1-x2;
                    M3.SetComponent(x3, i, j);
                }
            }
        }
        return M3;
    }


Matrix operator *(const Matrix& M1, const Matrix& M2){
    double x;
    Matrix M3;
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


Matrix operator *(double k, const Matrix& M){
    Matrix R;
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
Matrix operator *(const Matrix& M, double k){
    Matrix R;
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

Matrix operator /(const Matrix& M1, const Matrix& M2){
    double x;
    Matrix M3, MR;
    int QL1=M1.GetQLines(), QL2=M2.GetQLines(), QC1=M1.GetQColumns(), QC2=M2.GetQColumns(), QL3, QC3, QM;
    if(QL1==QC1 && QL1==QL2){
        M3=M1.GetUnionMatrix();
        MR=M1*M2;
    }
    return MR;
}


Matrix fApproxSolveLinAlgEqsSysSeidel(const Matrix&M, const Matrix&V, Matrix X0, TItersPrecision Precision){
    int QLines=M.GetQLines(), QColumns=M.GetQColumns(), countIters=0;
    double delta,
           det=M.determinant(),
           val, valBef, valAft, val1, CoefErst, sum_bef_N, sum_aft_N, deltaSumQuadr;
    bool contin=true, cond_QIters, cond_delta;
    Matrix X(QLines, 1);
    if(X0.GetQColumns()!=1 || X0.GetQLines()!=M.GetQLines()){
        X0.SetSize(M.GetQLines(), 1);
    }
    //if(fApprNonZero(det, Precision.precision)){

    //}else{
        while(contin){
            countIters++;
            for(int i=1; i<=QLines; i++){
                CoefErst=1/M.GetComponent(i, i);// CoefErst was not declared in this scope - ob wa det=M.Determinant() - big li alt mic
                sum_bef_N=0; // sum_bef_N was not declared in this scope - big li alt mic
                sum_aft_N=0; // sum_aft_N was not declared in this scope - big li alt mic
                if(i==1){
                    for(int j=i+1; j<=i-1; j++){
                        valAft=M.GetComponent(i, j)*X0.GetComponent(i, 1); // valAft was not declared in this scope - big li alt mic
                        sum_aft_N+=valAft;
                    }
                }else if(i==QLines){
                    for(int j=1; j<=i-1; j++){
                        valBef=M.GetComponent(i, j)*X0.GetComponent(i, 1); // valBef was not declared in this scope - big li alt mic
                        sum_bef_N+=valBef;
                    }
                }else{
                    for(int j=i+1; j<=i-1; j++){
                        valAft=M.GetComponent(i, j)*X0.GetComponent(i, 1); // valAft was not declared in this scope - big li alt mic
                        sum_aft_N+=valAft; //no error shown
                    }
                    for(int j=1; j<=i-1; j++){
                        valBef=M.GetComponent(i, j)*X0.GetComponent(i, 1); // valBef was not declared in this scope - big li alt mic
                        sum_bef_N+=valBef; //no error shown
                    }
                }
                val1=V.GetComponent(i, 1); // val1 was not declared in this scope - big li alt mic
                val=CoefErst*(val1-(sum_bef_N+sum_aft_N)); // val was not declared in this scope - big li alt mic
                X.SetComponent(val, i, 1);
                deltaSumQuadr=sqrt(val*val-val1*val1); //deltaSumQuadr was not declared in this scope - big li alt mic
                X0.SetComponent(val, i, 1);//ors X0[i]=X[i]
            }//for
            //
            delta=sqrt(val*val-val1*val1); //delta, val, val1 was not declared in this scope - big li alt mic
            //cond_QIters=(countIters<Precision.MaxQIters);
            //cond_delta=(delta<=Precision.precision);
            contin=Precision.ContinieIterations(delta, countIters);
        }//while
    //}

    return X;
}









Matrix GivensRotationTransformMatrix(Matrix*M, int N1, int N2, Matrix*P, TValsShowHide*vsh){
    int QL;
    Matrix T(QL,QL);
    if(P==NULL)P=M;
    QL=P->GetQLines();
    double a11=P->GetComponent(N1, N1), a21=P->GetComponent(N2, N1), c12, s12, denom;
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
    writeln(vsh, " T=" +P->ToString());
    writeln(vsh, " a11=" +FloatToStr(a11) + " a21=" +FloatToStr(a21)+ " c12=" +FloatToStr(c12) + " s12=" + FloatToStr(s12));
    T.SetComponent(c12, N1, N1);
    T.SetComponent(c12, N2, N2);
    T.SetComponent(s12, N1, N2);
    T.SetComponent(-s12, N2, N1);
    return T;
}


Matrix CalcMatrixOfDirCossByEulersAngles (Matrix MEulerAngles){
    Matrix MR(3, 3);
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

Matrix CalcCoordsTransformFromOldCSToNew(Matrix*CoordsInOldCSParam, Matrix*EulerAnglesParam, Matrix*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix MCoordsInOldCS(3, 1), MEulerAngles (3, 1),MCSOriginOfNewCSInOld(3, 1);
    Matrix MDirCoss(3, 3), MCoordsInNewCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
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
    MDirCoss=CalcMatrixOfDirCossByEulersAngles(MEulerAngles);
    writeln(vsh, "MDirCoss");
    MDirCoss.StdCOut2D();
    M1=MDirCoss.GetInverted();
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
    //
    //    Matrix M6, M7 = null;
    //    M1.SetSize(3, 1, 1);
    //    M3.SetSize(3, 1, 1);
    //    M2.SetSize(3, 3, 1);
    ////  M7 = M2.TransposeTo();
    //    M7 = M2.InverseMatrix();
    //    M6 = M1 - M3;
    //    M4 = M7 * M6;
    //
}

Matrix CalcCoordsTransformFromNewCSToOld(Matrix*CoordsInNewCSParam, Matrix*EulerAnglesParam, Matrix*CSOriginOfNewCSInOldParam, TValsShowHide*vsh){
    Matrix MCoordsInNewCS(3, 1), MEulerAngles (3, 1), MCSOriginOfNewCSInOld(3, 1);
    Matrix MDirCoss(3, 3), MCoordsInOldCS(3, 1), M1(3, 3), M2(3, 3), M3(3, 3);//, M4(3, 3);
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
    MDirCoss=CalcMatrixOfDirCossByEulersAngles(       MEulerAngles);//qs'ver?
    M1=MDirCoss;
    M2=M1*MCoordsInNewCS;
    MCoordsInOldCS=M2+MCSOriginOfNewCSInOld;
    return MCoordsInOldCS;
    //
    //    Matrix M6 = null;
    //    M1.SetSize(3, 1, 1);
    //    M3.SetSize(3, 1, 1);
    //    M2.SetSize(3, 3, 1);
    //    M6 = M2 * M1;
    //    M4 = M6 + M3;
    //
}



Matrix ConcatAdding(const Matrix&M1, const Matrix&M2, int QShiftedCols, int FromN, int QAdded){
    Matrix MR;
    std::vector<double>row;
    double val;
    int QLines1=M1.GetQLines(),  QLines2=M2.GetQLines(),  QLinesRslt,
        QCols1=M1.GetQColumns(), QCols2=M2.GetQColumns(), QColsRslt;
    if(QAdded==0){
        QAdded=QLines2-FromN+1;
    }
    if(QShiftedCols>0){
        QColsRslt = QCols1 >= QShiftedCols+QCols2 ? QCols1 : QShiftedCols+QCols2;
    }else{
        QColsRslt = -QShiftedCols+QCols2 >= QCols1 ? -QShiftedCols+QCols2 :  QCols1;
    }
    QLinesRslt=QLines1+QAdded;
    if(FromN>=1 && FromN<=QLines2 && QAdded>0){
        MR.SetSize(QLinesRslt, QColsRslt);
        if(QShiftedCols>0){
            for(int i=1; i<=QLines1; i++){
                for(int j=1; j<=QCols1; j++){
                    val=M1.GetComponent(i, j);
                    MR.SetComponent(i, j);
                }
            }
            for(int i=FromN; i<=FromN-1+QAdded; i++){
                for(int j=1; j<=QCols2; j++){
                    val=M2.GetComponent(i, j);
                    MR.SetComponent(val, QLines1+i-FromN+1, QShiftedCols+j);
                }
            }
        }else{
            for(int i=1; i<=QLines1; i++){
                for(int j=1; j<=QCols1; j++){
                    val=M1.GetComponent(i, j);
                    MR.SetComponent(i, j+QShiftedCols);
                }
            }
            for(int i=FromN; i<=FromN-1+QAdded; i++){
                for(int j=1; j<=QCols2; j++){
                    val=M2.GetComponent(i, j);
                    MR.SetComponent(val, QLines1+i-FromN+1, j);
                }
            }
        }
    }
    return MR;
}
//
Matrix ConcatStretching(const Matrix&M1, const Matrix&M2, int QShiftedLines, int FromN, int QAdded){
    Matrix MR;
    std::vector<double>row;
    double val;
    int QLines1=M1.GetQLines(),  QLines2=M2.GetQLines(),  QLinesRslt,
        QCols1=M1.GetQColumns(), QCols2=M2.GetQColumns(), QColsRslt;
    if(QAdded==0){
        QAdded=QCols2-FromN+1;
    }
    if(QShiftedLines>0){
        QLinesRslt = QLines1 >= QShiftedLines+QLines2 ? QLines1 : QShiftedLines+QLines2;
    }else{
        QLinesRslt = -QShiftedLines+QLines1 >= QLines2 ? -QShiftedLines+QLines1 : QLines2;
    }
    QColsRslt=QCols1+QAdded;
    if(FromN>=1 && FromN<=QCols2 && QAdded>0){
        MR.SetSize(QLinesRslt, QColsRslt);
        if(QShiftedLines>0){
            for(int i=1; i<=QLines1; i++){
                for(int j=1; j<=QCols1; j++){
                    val=M1.GetComponent(i, j);
                    MR.SetComponent(i, j);
                }
            }
            for(int i=1; i<=QLines2; i++){
                for(int j=FromN; j<=FromN-1+QAdded; j++){
                    val=M2.GetComponent(i, j);
                    MR.SetComponent(val, QShiftedLines+i, QCols1+j);
                }
            }
        }else{
            for(int i=1; i<=QLines1; i++){
                for(int j=1; j<=QCols1; j++){
                    val=M1.GetComponent(i, j);
                    MR.SetComponent(-QShiftedLines+i, j);
                }
            }
            for(int i=1; i<=QLines2; i++){
                for(int j=FromN; j<=FromN-1+QAdded; j++){
                    val=M2.GetComponent(i, j);
                    MR.SetComponent(val, i, QCols1+j);
                }
            }
        }
    }
    return MR;
}






std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix& M){
    std::vector<double> C;
    int QRows=M.GetQLines(), QColumns=M.GetQColumns();
    Matrix vect(QRows, 1);
    vect.SetX(1);//rest wizeros by default
    for(int i=1; i<=QRows-1; i++){
        vect=M*vect;
    }
    return C;
}

