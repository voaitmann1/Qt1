#ifndef MYMATHLIB_H
#define MYMATHLIB_H

#include<math.h>
#include<vector>
#include"mylib.h"
#include"myarraylib.h"
//#include"array2dlib.h"
//#include"serviceclasses.h"

//class MyMathLib
//{
//public:
//    MyMathLib();
//};

//const double _PI=3.1415927;

class TItersPrecision{
public:
    double precision;
    int MaxQIters;
    int Priority_1QI2Eps3And4Or;
    TItersPrecision(double precision=1E-6, int MaxQIters=10, int Priority_1QI2Eps3And4Or=4);
    bool ContinieIterations(double precision, int QIters);
};

class MathApprox{
public:
    double precision;//=1E-9;
    MathApprox(double precision=0);
    bool ET(double x1, double x2);

    bool GT(double x1, double x2);
    bool LT(double x1, double x2);
    bool NE(double x1, double x2);
    bool GE(double x1, double x2);
    bool LE(double x1, double x2);
    bool isPositive(double x);
    bool isNegative(double x);
    bool isZero(double x);
    bool isNonZero(double x);
};

bool fApprET(double x1, double x2, double precision);
bool fApprGT(double x1, double x2, double precision);
bool fApprLT(double x1, double x2, double precision);
bool fApprNE(double x1, double x2, double precision);
bool fApprGE(double x1, double x2, double precision);
bool fApprLE(double x1, double x2, double precision);
bool fApprPositive(double x, double precision);
bool fApprNegative(double x, double precision);
bool fApprZero(double x, double precision);
bool fApprNonZero(double x, double precision);


struct TPosInSucc{
     bool isLess, isWithin, isGreater;
     int EqualN, lessN;
};

TPosInSucc PosInSucc1(double*X, int Q, double x, double eps=0);
TPosInSucc PosInSucc(std::vector<double>X, double x, double eps=0);

double LinInterp(double*X, double*Y, int Q, double x, double eps=0);
double LinInterp(std::vector<double>X, std::vector<double>Y, double x, double eps=0);
double LinInterp2D(std::vector<std::vector<double>>Y, std::vector<double>Xext, std::vector<double>Xine, double xe, double xi,  double eps=0);

double Integr_Trapez_SimpleByElementsArray(std::vector<double>X, std::vector<double>Y);
double Integr_Trapez_SimpleByElementsArray(double*X, double*Y, int Q);

std::vector<double>GetSectionsBounds(double LB, double HB, int Q, double SectL=0, int SectL1Q2And3Or4=2, bool QOfSectsNotSectsBounds=true);

//void CalcDigits(int num, int digits[], /*int&order=0,*/ int SysBase=10, bool AsInNum=false);
void CalcDigits(int num, int digits[], int&order, int SysBase=10, TValsShowHide*vsh=NULL);//, bool AsInNum=false);

double IntPower(double a, int b);
int NaturalPower(int a, int b);

QString ComplexNumberToString(double ReX, double ImX);

double MyArctan(double x, double y, double eps = 0);
//
void EquationQuadratic(std::vector<double>C, std::vector<double>&ReX, std::vector<double>&ImX);
void EquationQuadratic(double a, double b, double c, std::vector<double>&ReX, std::vector<double>&ImX);
void EquationQuadratic(double C[], std::vector<double>&ReX, std::vector<double>&ImX);
void EquationQuadratic(double BToA, double CToA, std::vector<double>&ReX, std::vector<double>&ImX);

void EquationCubic(std::vector<double>C, std::vector<double>&ReX, std::vector<double>&ImX);
void EquationCubic(double C[], std::vector<double>&ReX, std::vector<double>&ImX);
void EquationCubic(double c3, double c2, double c1, double c0, std::vector<double>&ReX, std::vector<double>&ImX);
void EquationCubic(double C2ToC3, double C1ToC3, double C0ToC3, std::vector<double>&ReX, std::vector<double>&ImX);

int EquationOf4thPower(std::vector<double>C, std::vector<double>&ReX, std::vector<double>&ImX);
int EquationOf4thPower(double C[], std::vector<double>&ReX, std::vector<double>&ImX);
int EquationOf4thPower(double C3To4, double C2To4, double C1To4, double C0To4, std::vector<double>&ReX, std::vector<double>&ImX);
int EquationOf4thPower(double c4, double c3, double c2, double c1, double c0, std::vector<double>&ReX, std::vector<double>&ReY);

class PolyEq{
    //std::vector<double> C, ReX, ImX;
public:
    std::vector<double> C, ReX, ImX;
    //
    PolyEq();
    PolyEq(std::vector<double>C);
    PolyEq(const PolyEq&obj);
    ~PolyEq();
    //
    void Assign(const PolyEq&obj);
    PolyEq operator =(const PolyEq&obj);
    //
    void SetEquationAndCalcSolution(std::vector<double>C);
    void StartGenerator(std::vector<double>ReX);
    //void StartSolution()
    std::vector<double> GetReX();
    std::vector<double> GetImX();
    std::vector<double> GetCoefs();
    void SetOrderAndClear(int order);
    int GetOrder();
    QString EquationToString();
    std::string EquationToStdString();
    QString SolutionToString();
    std::string SolutionToToStdString();
};

void LinearApproximation(double*X, double*Y, int Q, double&a, double&b);
void LinearApproximation(const std::vector<double>&X, const std::vector<double>&Y, double&a, double&b);

double arctg2(double x, double y);

//------------------------------------------------------------------------------------------------------

class ComplexNum{
    double re, im;
public:
    ComplexNum(double re=0, double im=0);
    ComplexNum(const ComplexNum&obj);
    void Assign(const ComplexNum&obj);
    ~ComplexNum();
    ComplexNum& operator = (const ComplexNum&obj);
    double SetDecart(double re=0, double im=0);
    double SetPolar(double fi=0, double r=0);
    double GetRe();
    double GetIm();
    double GetFi();
    double GetR();
    ComplexNum GetConjugated();
    void GetPolar(double&r, double&fi);
    void ChangeRe(double val);
    void ChangeIm(double val);
    void ChangeFi(double val);
    void ChangeR(double val);
    ComplexNum& operator + (const ComplexNum&obj);
    ComplexNum& operator - (const ComplexNum&obj);
    ComplexNum& operator * (const ComplexNum&obj);
    ComplexNum& operator / (const ComplexNum&obj);
    ComplexNum& operator * (double val);
    bool operator ==(const ComplexNum&obj);
    bool operator !=(const ComplexNum&obj);
    bool IsConjugated(const ComplexNum&obj);
};

//====================================================================================================================
// Matrices classes: 6 types: _PS, _PL, _A2P; _VS, _VL, _A2V
// P - opinter, V - std::vector
// S - simple - doesn't use my array library
// L - uses my library array functions, but not library array classes
// A2 - based on my template classes _A2P or _A2V
// S or L are not strictly provided, was no time, this may be corrected, especcially SetRow, AddRow, InsRow, DelRow
//====================================================================================================================


class Matrix_Prototype{
    public:
    //Matrix_Prototype(int QLins=1, int QCols=1)=0;
    //Matrix_Prototype(double**y, int QLins=1, int QCols=1)=0;
    //Matrix_Prototype(std::vector<std::vector<double>>y)=0;
    //Matrix_Prototype(double*y, int Q, bool LineNotColumn=true)=0;
    //Matrix_Prototype(std::vector<double>y,  bool LineNotColumn=true)=0;
    //Matrix_Prototype(double x, double y, double z)=0;
    //Matrix_Prototype(const Matrix_Prototype&obj)=0;
    virtual ~Matrix_Prototype()=default;
    //void Assign(const Matrix_Prototype&obj)=0;
    //Matrix_Prototype& operator = (const Matrix_Prototype&obj)=0;
    virtual void SetNull()=0;
    virtual void SetSize(int QLins=1, int QCols=1)=0;
    virtual void Set(double**y, int QLins=1, int QCols=1)=0;
    virtual void Set(std::vector<std::vector<double>>y)=0;
    virtual void Set(double*y, int Q,  bool ColOfVectorNotHorLine=true)=0;
    virtual void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true)=0;
    virtual void Set(double x, double y, double z)=0;
    virtual int GetQLines() const=0;
    virtual int GetQColumns() const=0;
    virtual double GetComponent(int LineN, int ColN) const=0;
    virtual void SetComponent(double val, int LineN, int ColN)=0;
    //virtual Matrix_Prototype VectorOfLineN(int LineN)=0;
    //virtual Matrix_Prototype MatrixLineN(int LineN)=0;
    //virtual Matrix_Prototype VectorOfColN(int ColN)=0;
    virtual std::vector<double>GetLineN(int LineN)=0;
    virtual std::vector<double>GetColN(int ColN)=0;
    //virtual Matrix_Prototype operator + (const Matrix_Prototype&obj)=0;
    //virtual Matrix_Prototype operator - (const Matrix_Prototype&obj)=0;
    //virtual Matrix_Prototype operator * (const Matrix_Prototype&obj)=0;
    //virtual Matrix_Prototype operator / (const Matrix_Prototype&obj)=0;
    //virtual Matrix_Prototype operator + (double x)=0;
    //virtual Matrix_Prototype operator - (double x)=0;
    //virtual Matrix_Prototype operator * (double k)=0;
    //Matrix_Prototype operator / (double k)=0;
    virtual void Transpose()=0;
    //virtual Matrix_Prototype TransposeTo()=0;
    //virtual Matrix_Prototype GetInverted()=0;
    //
    virtual void SetX(double val)=0;
    virtual void SetY(double val)=0;
    virtual void SetZ(double val)=0;
    virtual double GetX()=0;
    virtual double GetY()=0;
    virtual double GetZ()=0;
    //
    virtual void SetLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true)=0;
    virtual void SetColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true)=0;
    virtual void SetLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true)=0;
    virtual void SetColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true)=0;
    //
    virtual void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0)=0;
    virtual void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0)=0;
    virtual void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0)=0;
    virtual void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0)=0;
    //
    virtual void InsLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0)=0;
    virtual void InsColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0)=0;
    virtual void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0)=0;
    virtual void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0)=0;
    //
    virtual void DelLine(int N)=0;
    virtual void DelColumn(int N)=0;
    //
    //virtual Matrix_Prototype SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N)=0;
    //
    //
    //virtual Matrix_Prototype MinorTo(int LineN, int ColN) const=0;
    virtual void Minor(int LineN, int ColumnN)=0;
    virtual double AlgSuppl(int LineN, int ColumnN) const=0;
    virtual double Determinant() const=0;
    //virtual Matrix_Prototype UnionMatrix() const=0;
    //virtual Matrix_Prototype InverseMatrix() const=0;
    //
    //QString ToString()=0;
    //std::string ToStdString()=0;
    //
    //virtual Matrix_Prototype GivensRotationTransformMatrix(int N1, int N2, Matrix_Prototype*M=NULL, TValsShowHide*vsh=NULL)=0;
    virtual void QRDecomposition(Matrix_Prototype&Q, Matrix_Prototype&R,  Matrix_Prototype*M=NULL, TValsShowHide* vsh = NULL)=0;

    //Matrix_Prototype CalcMatrixOfDirCossByEulersAngles(const Matrix_Prototype& MEulerAngles)=0;

    //virtual Matrix_Prototype CalcMatrixOfDirCossByEulersAngles(Matrix_Prototype MEulerAngles)=0;

    //virtual Matrix_Prototype CalcCoordsTransformFromOldCSToNew(Matrix_Prototype*CoordsInOldCSParam, Matrix_Prototype*EulerAnglesParam, Matrix_Prototype*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL)=0;
    //virtual Matrix_Prototype CalcCoordsTransformFromNewCSToOld(Matrix_Prototype*CoordsInNewCSParam, Matrix_Prototype*EulerAnglesParam, Matrix_Prototype*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL)=0;

    //virtual Matrix_Prototype MatrixOfOneVal(int QLines, double val=0, int QColumns=1)=0;

    virtual QString LineToString(int LineN, QString delim=", ", bool useBrackets=true)=0;
    virtual QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true)=0;
    virtual QString ToString(QString delimElem=", ", QString delimRow="=0; ", bool useBrackets=true)=0;
    virtual void StdCOut2D(QString delimElem=", ", QString delimRow="=0; ", bool useBrackets=true)=0;
    virtual void StdCOut1D(QString delimElem=", ", QString delimRow="=0; ", bool useBrackets=true)=0;
};

class Matrix_PS{
    double**y;
    int QLins, QCols;
    public:
    Matrix_PS(int QLins=1, int QCols=1);
    Matrix_PS(double**y, int QLins=1, int QCols=1);
    Matrix_PS(std::vector<std::vector<double>>y);
    Matrix_PS(double*y, int Q, bool LineNotColumn=true);
    Matrix_PS(std::vector<double>y, bool LineNotColumn=true);
    Matrix_PS(double x, double y, double z);
    Matrix_PS(const Matrix_PS&obj);
    ~Matrix_PS();
    void Construct();
    void SetNull();
    void SetNullIni();
    void Assign(const Matrix_PS&obj);
    Matrix_PS& operator = (const Matrix_PS&obj);
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double*y, int Q, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns()  const;
    double GetComponent(int LineN, int ColN) const;
    void SetComponent(double val, int LineN, int ColN);
    Matrix_PS VectorOfLineN(int LineN);
    Matrix_PS MatrixLineN(int LineN);
    Matrix_PS VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    //Matrix_PS& operator +(const Matrix_PS&obj);
    //Matrix_PS& operator -(const Matrix_PS&obj);
    //Matrix_PS& operator *(const Matrix_PS&obj);
    //Matrix_PS& operator /(const Matrix_PS&obj);
    Matrix_PS operator +(const Matrix_PS&obj);
    Matrix_PS operator -(const Matrix_PS&obj);
    Matrix_PS operator *(const Matrix_PS&obj);
    Matrix_PS operator /(const Matrix_PS&obj);
    //Matrix operator +(double x);
    //Matrix operator -(double x);
    Matrix_PS operator *(double k);
    //Matrix_PS& operator *(double k);
    //Matrix_PS operator /(double k);
    void Transpose();
    Matrix_PS TransposeTo();
    //Matrix_PS& TransposeTo();
    //
    void SetX(double val);
    void SetY(double val);
    void SetZ(double val);
    double GetX();
    double GetY();
    double GetZ();
    //
    void SetLine(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreZerosNotOwn=true);
    void SetColumn(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreOwnNotZeros=false);
    void SetLine(int N, std::vector<double>x, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreZerosNotOwn=true);
    void SetColumn(int N, std::vector<double>x, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreOwnNotZeros=false);
    //
    void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void InsLine(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0);
    void InsColumn(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0);
    void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void DelLine(int N);
    void DelColumn(int N);
    //
    Matrix_PS SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_PS MinorTo(int LineN, int ColN) const;
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN) const;
    double Determinant() const;
    Matrix_PS UnionMatrix() const;
    Matrix_PS InverseMatrix() const;
    //
    //QString ToString();
    //std::string ToStdString();
    //
    Matrix_PS GivensRotationTransformMatrix(int N1, int N2, Matrix_PS*M=NULL, TValsShowHide*vsh=NULL);
    void QRDecomposition(Matrix_PS&Q, Matrix_PS&R,  Matrix_PS*M=NULL, TValsShowHide* vsh = NULL);

    Matrix_PS CalcMatrixOfDirCossByEulersAngles(Matrix_PS MEulerAngles);

    Matrix_PS CalcCoordsTransformFromOldCSToNew(Matrix_PS*CoordsInOldCSParam, Matrix_PS*EulerAnglesParam, Matrix_PS*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);
    Matrix_PS CalcCoordsTransformFromNewCSToOld(Matrix_PS*CoordsInNewCSParam, Matrix_PS*EulerAnglesParam, Matrix_PS*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);

    Matrix_PS MatrixOfOneVal(int QLines, double val=0, int QColumns=1);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true);
    QString ToString(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut1D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
};


class Matrix_PL{
    double**y;
    int QLins, QCols;
    public:
    Matrix_PL(int QLins=1, int QCols=1);
    Matrix_PL(double**y, int QLins=1, int QCols=1);
    Matrix_PL(std::vector<std::vector<double>>y);
    Matrix_PL(double*y, int Q, bool LineNotColumn=true);
    Matrix_PL(std::vector<double>y, bool LineNotColumn=true);
    Matrix_PL(double x, double y, double z);
    Matrix_PL(const Matrix_PL&obj);
    ~Matrix_PL();
    void Construct();
    void SetNull();
    void SetNullIni();
    void Assign(const Matrix_PL&obj);
    Matrix_PL operator = (const Matrix_PL&obj);
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double*y, int Q, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns()  const;
    double GetComponent(int LineN, int ColN) const;
    void SetComponent(double val, int LineN, int ColN);
    Matrix_PL VectorOfLineN(int LineN);
    Matrix_PL Matrix_PLLineN(int LineN);
    Matrix_PL VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    //
    Matrix_PL operator +(const Matrix_PL&obj);
    Matrix_PL operator -(const Matrix_PL&obj);
    Matrix_PL operator *(const Matrix_PL&obj);
    Matrix_PL operator /(const Matrix_PL&obj);
    //
    //Matrix_PL operator +(double x);
    //Matrix_PL operator -(double x);
    Matrix_PL& operator *(double k);
    //Matrix_PL operator /(double k);
    void Transpose();
    Matrix_PL TransposeTo();
    //
    void SetX(double val);
    void SetY(double val);
    void SetZ(double val);
    double GetX();
    double GetY();
    double GetZ();
    //
    void SetLine(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreZerosNotOwn=true);
    void SetColumn(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreOwnNotZeros=false);
    void SetLine(int N, std::vector<double>x, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreZerosNotOwn=true);
    void SetColumn(int N, std::vector<double>x, int FromN=1, int QDefaultBefore=0, bool DefaultValsAreOwnNotZeros=false);
    //
    void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void InsLine(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0);
    void InsColumn(int N, double*x, int L=0, int FromN=1, int QDefaultBefore=0);
    void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void DelLine(int N);
    void DelColumn(int N);
    //
    Matrix_PL SubMatrix_PL(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_PL MinorTo(int LineN, int ColN) const;
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN) const;
    double Determinant() const;
    Matrix_PL UnionMatrix() const;
    Matrix_PL InverseMatrix() const;
    //

    //
    //QString ToString();
    //std::string ToStdString();
    //
    Matrix_PL GivensRotationTransformMatrix_PL(int N1, int N2, Matrix_PL*M=NULL, TValsShowHide*vsh=NULL);
    void QRDecomposition(Matrix_PL&Q, Matrix_PL&R,  Matrix_PL*M=NULL, TValsShowHide* vsh = NULL);

    Matrix_PL CalcMatrixOfDirCossByEulersAngles(Matrix_PL MEulerAngles);

    Matrix_PL CalcCoordsTransformFromOldCSToNew(Matrix_PL*CoordsInOldCSParam, Matrix_PL*EulerAnglesParam, Matrix_PL*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);
    Matrix_PL CalcCoordsTransformFromNewCSToOld(Matrix_PL*CoordsInNewCSParam, Matrix_PL*EulerAnglesParam, Matrix_PL*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);

    Matrix_PL MatrixOfOneVal(int QLines, double val=0, int QColumns=1);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true);
    QString ToString(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut1D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
};

class Matrix_VS{
    std::vector<std::vector<double>>y;
    public:
    Matrix_VS(int QLins=1, int QCols=1);
    Matrix_VS(double**y, int QLins=1, int QCols=1);
    Matrix_VS(std::vector<std::vector<double>>y);
    Matrix_VS(double*y, int Q, bool LineNotColumn=true);
    Matrix_VS(std::vector<double>y,  bool LineNotColumn=true);
    Matrix_VS(double x, double y, double z);
    Matrix_VS(const Matrix_VS&obj);
    ~Matrix_VS();
    void Assign(const Matrix_VS&obj);
    Matrix_VS operator = (const Matrix_VS&obj);
    void SetNull();
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(double*y, int Q,  bool ColOfVectorNotHorLine=true);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns() const;
    double GetComponent(int LineN, int ColN) const;
    void SetComponent(double val, int LineN, int ColN);
    Matrix_VS VectorOfLineN(int LineN);
    Matrix_VS MatrixLineN(int LineN);
    Matrix_VS VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    Matrix_VS operator + (const Matrix_VS&obj);
    Matrix_VS operator - (const Matrix_VS&obj);
    Matrix_VS operator * (const Matrix_VS&obj);
    Matrix_VS operator / (const Matrix_VS&obj);
    //Matrix_V operator + (double x);
    //Matrix_V operator - (double x);
    Matrix_VS operator * (double k);
    //Matrix_V operator / (double k);
    void Transpose();
    Matrix_VS TransposeTo();
    Matrix_VS GetInverted();
    //
    void SetX(double val);
    void SetY(double val);
    void SetZ(double val);
    double GetX();
    double GetY();
    double GetZ();
    //
    void SetLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true);
    void SetColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    void SetLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true);
    void SetColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    //
    void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void InsLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void DelLine(int N);
    void DelColumn(int N);
    //
    Matrix_VS SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_VS MinorTo(int LineN, int ColN) const;
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN) const;
    double Determinant() const;
    Matrix_VS UnionMatrix() const;
    Matrix_VS InverseMatrix() const;
    //
    //QString ToString();
    //std::string ToStdString();
    //
    Matrix_VS GivensRotationTransformMatrix(int N1, int N2, Matrix_VS*M=NULL, TValsShowHide*vsh=NULL);
    void QRDecomposition(Matrix_VS&Q, Matrix_VS&R,  Matrix_VS*M=NULL, TValsShowHide* vsh = NULL);

    Matrix_VS CalcMatrixOfDirCossByEulersAngles(Matrix_VS MEulerAngles);

    Matrix_VS CalcCoordsTransformFromOldCSToNew(Matrix_VS*CoordsInOldCSParam, Matrix_VS*EulerAnglesParam, Matrix_VS*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);
    Matrix_VS CalcCoordsTransformFromNewCSToOld(Matrix_VS*CoordsInNewCSParam, Matrix_VS*EulerAnglesParam, Matrix_VS*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);

    Matrix_VS MatrixOfOneVal(int QLines, double val=0, int QColumns=1);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true);
    QString ToString(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut1D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
};

class Matrix_VL{
    std::vector<std::vector<double>>y;
    public:
    Matrix_VL(int QLins=1, int QCols=1);
    Matrix_VL(double**y, int QLins=1, int QCols=1);
    Matrix_VL(std::vector<std::vector<double>>y);
    Matrix_VL(double*y, int Q, bool LineNotColumn=true);
    Matrix_VL(std::vector<double>y,  bool LineNotColumn=true);
    Matrix_VL(double x, double y, double z);
    Matrix_VL(const Matrix_VL&obj);
    ~Matrix_VL();
    void Assign(const Matrix_VL&obj);
    Matrix_VL operator = (const Matrix_VL&obj);
    void SetNull();
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(double*y, int Q,  bool ColOfVectorNotHorLine=true);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns() const;
    double GetComponent(int LineN, int ColN) const;
    void SetComponent(double val, int LineN, int ColN);
    Matrix_VL VectorOfLineN(int LineN);
    Matrix_VL MatrixLineN(int LineN);
    Matrix_VL VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    Matrix_VL operator + (const Matrix_VL&obj);
    Matrix_VL operator - (const Matrix_VL&obj);
    Matrix_VL operator * (const Matrix_VL&obj);
    Matrix_VL operator / (const Matrix_VL&obj);
    //Matrix_VL operator + (double x);
    //Matrix_VL operator - (double x);
    Matrix_VL operator * (double k);
    //Matrix_VL operator / (double k);
    void Transpose();
    Matrix_VL TransposeTo();
    Matrix_VL GetInverted();
    //
    void SetX(double val);
    void SetY(double val);
    void SetZ(double val);
    double GetX();
    double GetY();
    double GetZ();
    //
    void SetLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true);
    void SetColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    void SetLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true);
    void SetColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    //
    void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void InsLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void DelLine(int N);
    void DelColumn(int N);
    //
    Matrix_VL SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_VL MinorTo(int LineN, int ColN) const;
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN) const;
    double Determinant() const;
    Matrix_VL UnionMatrix() const;
    Matrix_VL InverseMatrix() const;
    //
    //QString ToString();
    //std::string ToStdString();
    //
    Matrix_VL GivensRotationTransformMatrix(int N1, int N2, Matrix_VL*M=NULL, TValsShowHide*vsh=NULL);
    void QRDecomposition(Matrix_VL&Q, Matrix_VL&R,  Matrix_VL*M=NULL, TValsShowHide* vsh = NULL);

    Matrix_VL CalcMatrixOfDirCossByEulersAngles(Matrix_VL MEulerAngles);

    Matrix_VL CalcCoordsTransformFromOldCSToNew(Matrix_VL*CoordsInOldCSParam, Matrix_VL*EulerAnglesParam, Matrix_VL*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);
    Matrix_VL CalcCoordsTransformFromNewCSToOld(Matrix_VL*CoordsInNewCSParam, Matrix_VL*EulerAnglesParam, Matrix_VL*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);

    Matrix_VL MatrixOfOneVal(int QLines, double val=0, int QColumns=1);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true);
    QString ToString(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut1D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
};

class Matrix_A2P{
    Array2D_PS<double> data;
    public:
    Matrix_A2P(int QLins=1, int QCols=1);
    Matrix_A2P(double**y, int QLins=1, int QCols=1);
    Matrix_A2P(std::vector<std::vector<double>>y);
    Matrix_A2P(double*y, int Q, bool LineNotColumn=true);
    Matrix_A2P(std::vector<double>y, bool LineNotColumn=true);
    Matrix_A2P(double x, double y, double z);
    Matrix_A2P(const Matrix_A2P&obj);
    ~Matrix_A2P();
    void Construct();
    void SetNull();
    void SetNullIni();
    void Assign(const Matrix_A2P&obj);
    Matrix_A2P& operator = (const Matrix_A2P&obj);
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double*y, int Q, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns()  const;
    double GetComponent(int LineN, int ColN=1) const;
    void SetComponent(double val, int LineN, int ColN);
    Matrix_A2P VectorOfLineN(int LineN);
    Matrix_A2P MatrixLineN(int LineN);
    Matrix_A2P VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    Matrix_A2P operator +(const Matrix_A2P&obj);
    Matrix_A2P operator -(const Matrix_A2P&obj);
    Matrix_A2P operator *(const Matrix_A2P&obj);
    Matrix_A2P operator /(const Matrix_A2P&obj);
    //Matrix_A2P operator +(double x);
    //Matrix_A2P operator -(double x);
    Matrix_A2P operator *(double k);
    //Matrix_A2P operator /(double k);
    void Transpose();
    Matrix_A2P TransposeTo();
    //
    void SetX(double val);
    void SetY(double val);
    void SetZ(double val);
    double GetX();
    double GetY();
    double GetZ();
    //
    void SetLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    void SetColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    void SetLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    void SetColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    //
    void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void InsLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void DelLine(int N);
    void DelColumn(int N);
    //
    Matrix_A2P SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_A2P MinorTo(int LineN, int ColN) const;
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN) const;
    double Determinant() const;
    Matrix_A2P UnionMatrix() const;
    Matrix_A2P InverseMatrix() const;
    //
    //QString ToString();
    //std::string ToStdString();
    //
    Matrix_A2P GivensRotationTransformMatrix(int N1, int N2, Matrix_A2P*M=NULL, TValsShowHide*vsh=NULL);
    void QRDecomposition(Matrix_A2P&Q, Matrix_A2P&R,  Matrix_A2P*M=NULL, TValsShowHide* vsh = NULL);

    //Matrix_A2P CalcMatrixOfDirCossByEulersAngles(const Matrix_A2P& MEulerAngles);

    Matrix_A2P CalcMatrixOfDirCossByEulersAngles(Matrix_A2P MEulerAngles);

    Matrix_A2P CalcCoordsTransformFromOldCSToNew(Matrix_A2P*CoordsInOldCSParam, Matrix_A2P*EulerAnglesParam, Matrix_A2P*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);
    Matrix_A2P CalcCoordsTransformFromNewCSToOld(Matrix_A2P*CoordsInNewCSParam, Matrix_A2P*EulerAnglesParam, Matrix_A2P*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);

    Matrix_A2P MatrixOfOneVal(int QLines, double val=0, int QColumns=1);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true);
    QString ToString(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut1D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
};

class Matrix_A2V{
    Array2D_V<double> data;
    public:
    Matrix_A2V(int QLins=1, int QCols=1);
    Matrix_A2V(double**y, int QLins=1, int QCols=1);
    Matrix_A2V(std::vector<std::vector<double>>y);
    Matrix_A2V(double*y, int Q, bool LineNotColumn=true);
    Matrix_A2V(std::vector<double>y,  bool LineNotColumn=true);
    Matrix_A2V(double x, double y, double z);
    Matrix_A2V(const Matrix_A2V&obj);
    ~Matrix_A2V();
    void Assign(const Matrix_A2V&obj);
    Matrix_A2V& operator = (const Matrix_A2V&obj);
    void SetNull();
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(double*y, int Q,  bool ColOfVectorNotHorLine=true);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns() const;
    double GetComponent(int LineN, int ColN) const;
    void SetComponent(double val, int LineN, int ColN);
    Matrix_A2V VectorOfLineN(int LineN);
    Matrix_A2V MatrixLineN(int LineN);
    Matrix_A2V VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    Matrix_A2V operator + (const Matrix_A2V&obj);
    Matrix_A2V operator - (const Matrix_A2V&obj);
    Matrix_A2V operator * (const Matrix_A2V&obj);
    Matrix_A2V operator / (const Matrix_A2V&obj);
    //Matrix_A2V operator + (double x);
    //Matrix_A2V operator - (double x);
    Matrix_A2V operator * (double k);
    //Matrix_A2V operator / (double k);
    void Transpose();
    Matrix_A2V TransposeTo();
    Matrix_A2V GetInverted();
    //
    void SetX(double val);
    void SetY(double val);
    void SetZ(double val);
    double GetX();
    double GetY();
    double GetZ();
    //
    void SetLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true);
    void SetColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    void SetLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreZerosNotOwnVals=true);
    void SetColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0, bool DefaulsAreOwnValsNotZeros=true);
    //
    void AddLine(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void AddLine(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void AddColumn(std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void InsLine(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, double*x, int Q, int whatN1=1, int QDfltValsBefore=0);
    void InsLine(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    void InsColumn(int N, std::vector<double>x, int whatN1=1, int QDfltValsBefore=0);
    //
    void DelLine(int N);
    void DelColumn(int N);
    //
    Matrix_A2V SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_A2V MinorTo(int LineN, int ColN) const;
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN) const;
    double Determinant() const;
    Matrix_A2V UnionMatrix() const;
    Matrix_A2V InverseMatrix() const;
    //
    //QString ToString();
    //std::string ToStdString();
    //
    Matrix_A2V GivensRotationTransformMatrix(int N1, int N2, Matrix_A2V*M=NULL, TValsShowHide*vsh=NULL);
    void QRDecomposition(Matrix_A2V&Q, Matrix_A2V&R,  Matrix_A2V*M=NULL, TValsShowHide* vsh = NULL);

    //Matrix_A2V CalcMatrixOfDirCossByEulersAngles(const Matrix_A2V& MEulerAngles);

    Matrix_A2V CalcMatrixOfDirCossByEulersAngles(Matrix_A2V MEulerAngles);

    Matrix_A2V CalcCoordsTransformFromOldCSToNew(Matrix_A2V*CoordsInOldCSParam, Matrix_A2V*EulerAnglesParam, Matrix_A2V*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);
    Matrix_A2V CalcCoordsTransformFromNewCSToOld(Matrix_A2V*CoordsInNewCSParam, Matrix_A2V*EulerAnglesParam, Matrix_A2V*CSOriginOfNewCSInOldParam=NULL, TValsShowHide*vsh=NULL);

    Matrix_A2V MatrixOfOneVal(int QLines, double val=0, int QColumns=1);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    QString ColumnToString(int ColN, QString delim=", ", bool useBrackets=true);
    QString ToString(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
    void StdCOut1D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);
};

class Matrix_PS1{
    double**y;
    int QLins, QCols;
    public:
    Matrix_PS1(int QLins=1, int QCols=1);
    Matrix_PS1(double**y, int QLins=1, int QCols=1);
    Matrix_PS1(std::vector<std::vector<double>>y);
    Matrix_PS1(double*y, int Q, bool LineNotColumn=true);
    Matrix_PS1(std::vector<double>y, bool LineNotColumn=true);
    Matrix_PS1(double x, double y, double z);
    Matrix_PS1(const Matrix_PS1&obj);
    ~Matrix_PS1();
    void Construct();
    void SetNull();
    void SetNullIni();
    void Assign(const Matrix_PS1&obj);
    Matrix_PS1& operator = (const Matrix_PS1&obj);
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double*y, int Q, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns()  const;
    double GetComponent(int LineN, int ColN) const;
    void SetComponent(double val, int LineN, int ColN);
    //
    Matrix_PS1 operator *(double k);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);

};

Matrix_PS operator +(const Matrix_PS& M1, const Matrix_PS& M2);
Matrix_PL operator +(const Matrix_PL& M1, const Matrix_PL& M2);
Matrix_A2P operator +(const Matrix_A2P& M1, const Matrix_A2P& M2);
Matrix_VS operator +(const Matrix_VS& M1, const Matrix_VS& M2);
Matrix_VL operator +(const Matrix_VL& M1, const Matrix_VL& M2);
Matrix_A2V operator +(const Matrix_A2V& M1, const Matrix_A2V& M2);

Matrix_PS operator -(const Matrix_PS& M1, const Matrix_PS& M2);
Matrix_PL operator -(const Matrix_PL& M1, const Matrix_PL& M2);
Matrix_A2P operator -(const Matrix_A2P& M1, const Matrix_A2P& M2);
Matrix_VS operator -(const Matrix_VS& M1, const Matrix_VS& M2);
Matrix_VL operator -(const Matrix_VL& M1, const Matrix_VL& M2);
Matrix_A2V operator -(const Matrix_A2V& M1, const Matrix_A2V& M2);


Matrix_PS operator *(const Matrix_PS& M1, const Matrix_PS& M2);
Matrix_PL operator *(const Matrix_PL& M1, const Matrix_PL& M2);
Matrix_A2P operator *(const Matrix_A2P& M1, const Matrix_A2P& M2);
Matrix_VS operator *(const Matrix_VS& M1, const Matrix_VS& M2);
Matrix_VL operator *(const Matrix_VL& M1, const Matrix_VL& M2);
Matrix_A2V operator *(const Matrix_A2V& M1, const Matrix_A2V& M2);

Matrix_PS operator *(const Matrix_PS& M1, double k);
Matrix_PL operator *(const Matrix_PL& M1, double k);
Matrix_A2P operator *(const Matrix_A2P& M1, double k);
Matrix_VS operator *(const Matrix_VS& M1, double k);
Matrix_VL operator *(const Matrix_VL& M1, double k);
Matrix_A2V operator *(const Matrix_A2V& M1, double k);

Matrix_PS operator *(double k, const Matrix_PS& M1);
Matrix_PL operator *(double k, const Matrix_PL& M1);
Matrix_A2P operator *(double k, const Matrix_A2P& M1);
Matrix_VS operator *(double k, const Matrix_VS& M1);
Matrix_VL operator *(double k, const Matrix_VL& M1k);
Matrix_A2V operator *(double k, const Matrix_A2V& M1);

std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_PS& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_PL& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_VS& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_VL& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_A2P& M);
std::vector<double> CharEqCoefsCoefsByKrylov(const Matrix_A2V& M);

Matrix_VL fApproxSolveLinAlgEqsSysSeidel(const Matrix_VL&M, const Matrix_VL&V, Matrix_VL X0, TItersPrecision Precision);

#endif // MYMATHLIB_H
