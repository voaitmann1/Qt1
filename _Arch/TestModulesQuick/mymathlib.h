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

const double _PI=3.1415927;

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
};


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
    void SetComponent(int LineN, int ColN, double val);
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

    Matrix_PS CalcCoordsTransformFromOldCSToNew(Matrix_PS*CoordsInOldCSParam, Matrix_PS*EulerAnglesParam, Matrix_PS*CSOriginOfNewCSInOldParam=NULL);
    Matrix_PS CalcCoordsTransformFromNewCSToOld(Matrix_PS*CoordsInNewCSParam, Matrix_PS*EulerAnglesParam, Matrix_PS*CSOriginOfNewCSInOldParam=NULL);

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
    void SetComponent(int LineN, int ColN, double val);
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

    Matrix_PL CalcCoordsTransformFromOldCSToNew(Matrix_PL*CoordsInOldCSParam, Matrix_PL*EulerAnglesParam, Matrix_PL*CSOriginOfNewCSInOldParam=NULL);
    Matrix_PL CalcCoordsTransformFromNewCSToOld(Matrix_PL*CoordsInNewCSParam, Matrix_PL*EulerAnglesParam, Matrix_PL*CSOriginOfNewCSInOldParam=NULL);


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
    void SetComponent(int LineN, int ColN, double val);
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

    Matrix_VS CalcCoordsTransformFromOldCSToNew(Matrix_VS*CoordsInOldCSParam, Matrix_VS*EulerAnglesParam, Matrix_VS*CSOriginOfNewCSInOldParam=NULL);
    Matrix_VS CalcCoordsTransformFromNewCSToOld(Matrix_VS*CoordsInNewCSParam, Matrix_VS*EulerAnglesParam, Matrix_VS*CSOriginOfNewCSInOldParam=NULL);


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
    void SetComponent(int LineN, int ColN, double val);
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

    Matrix_VL CalcCoordsTransformFromOldCSToNew(Matrix_VL*CoordsInOldCSParam, Matrix_VL*EulerAnglesParam, Matrix_VL*CSOriginOfNewCSInOldParam=NULL);
    Matrix_VL CalcCoordsTransformFromNewCSToOld(Matrix_VL*CoordsInNewCSParam, Matrix_VL*EulerAnglesParam, Matrix_VL*CSOriginOfNewCSInOldParam=NULL);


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
    void SetComponent(int LineN, int ColN, double val);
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

    Matrix_A2P CalcCoordsTransformFromOldCSToNew(Matrix_A2P*CoordsInOldCSParam, Matrix_A2P*EulerAnglesParam, Matrix_A2P*CSOriginOfNewCSInOldParam=NULL);
    Matrix_A2P CalcCoordsTransformFromNewCSToOld(Matrix_A2P*CoordsInNewCSParam, Matrix_A2P*EulerAnglesParam, Matrix_A2P*CSOriginOfNewCSInOldParam=NULL);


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
    void SetComponent(int LineN, int ColN, double val);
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

    Matrix_A2V CalcCoordsTransformFromOldCSToNew(Matrix_A2V*CoordsInOldCSParam, Matrix_A2V*EulerAnglesParam, Matrix_A2V*CSOriginOfNewCSInOldParam=NULL);
    Matrix_A2V CalcCoordsTransformFromNewCSToOld(Matrix_A2V*CoordsInNewCSParam, Matrix_A2V*EulerAnglesParam, Matrix_A2V*CSOriginOfNewCSInOldParam=NULL);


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
    void SetComponent(int LineN, int ColN, double val);
    //
    Matrix_PS1 operator *(double k);

    QString LineToString(int LineN, QString delim=", ", bool useBrackets=true);
    void StdCOut2D(QString delimElem=", ", QString delimRow="; ", bool useBrackets=true);

};


Matrix_PS& operator *(const Matrix_PS& M1, const Matrix_PS& M2);

#endif // MYMATHLIB_H
