#ifndef MYMATHLIB_H
#define MYMATHLIB_H

#include<math.h>
#include<vector>
#include"mylib.h"
#include"array2dlib.h"
//#include"serviceclasses.h"

//class MyMathLib
//{
//public:
//    MyMathLib();
//};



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

class Matrix{
    double**y;
    int QLins, QCols;
    public:
    Matrix(int QLins=1, int QCols=1);
    Matrix(double**y, int QLins=1, int QCols=1);
    Matrix(std::vector<std::vector<double>>y);
    Matrix(double*y, int Q, bool LineNotColumn=true);
    Matrix(std::vector<double>y, bool LineNotColumn=true);
    Matrix(double x, double y, double z);
    Matrix(const Matrix&obj);
    ~Matrix();
    void Construct();
    void SetNull();
    void SetNullIni();
    void Assign(const Matrix&obj);
    Matrix operator = (const Matrix&obj);
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double*y, int Q, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns()  const;
    double GetElement(int LineN, int ColN) const;
    void SetElement(int LineN, int ColN, double val);
    Matrix VectorOfLineN(int LineN);
    Matrix MatrixLineN(int LineN);
    Matrix VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    Matrix operator +(const Matrix&obj);
    Matrix operator -(const Matrix&obj);
    Matrix operator *(const Matrix&obj);
    Matrix operator /(const Matrix&obj);
    Matrix operator +(double x);
    Matrix operator -(double x);
    Matrix operator *(double k);
    Matrix operator /(double k);
    void Transpose();
    Matrix TransposeTo();
    //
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
    Matrix SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix MinorTo(int LineN, int ColN);
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN);
    double Determinant();
    Matrix UnionMatrix();
    Matrix InverseMatrix();
    //
    QString ToString();
    std::string ToStdString();
};

class Matrix_VB{
    std::vector<std::vector<double>>y;
    public:
    Matrix_VB(int QLins=1, int QCols=1);
    Matrix_VB(double**y, int QLins=1, int QCols=1);
    Matrix_VB(std::vector<std::vector<double>>y);
    Matrix_VB(double*y, int Q, bool LineNotColumn=true);
    Matrix_VB(std::vector<double>y,  bool LineNotColumn=true);
    Matrix_VB(double x, double y, double z);
    Matrix_VB(const Matrix_VB&obj);
    ~Matrix_VB();
    void Assign(const Matrix_VB&obj);
    Matrix_VB operator = (const Matrix_VB&obj);
    void SetNull();
    void SetSize(int QLins=1, int QCols=1);
    void Set(double**y, int QLins=1, int QCols=1);
    void Set(std::vector<std::vector<double>>y);
    void Set(double*y, int Q,  bool ColOfVectorNotHorLine=true);
    void Set(std::vector<double>y, bool ColOfVectorNotHorLine=true);
    void Set(double x, double y, double z);
    int GetQLines() const;
    int GetQColumns() const;
    double GetElement(int LineN, int ColN) const;
    void SetElement(int LineN, int ColN, double val);
    Matrix_VB VectorOfLineN(int LineN);
    Matrix_VB MatrixLineN(int LineN);
    Matrix_VB VectorOfColN(int ColN);
    std::vector<double>GetLineN(int LineN);
    std::vector<double>GetColN(int ColN);
    Matrix_VB operator + (const Matrix_VB&obj);
    Matrix_VB operator - (const Matrix_VB&obj);
    Matrix_VB operator * (const Matrix_VB&obj);
    Matrix_VB operator / (const Matrix_VB&obj);
    Matrix_VB operator + (double x);
    Matrix_VB operator - (double x);
    Matrix_VB operator * (double k);
    Matrix_VB operator / (double k);
    void Transpose();
    Matrix_VB TransposeTo();
    Matrix_VB GetInverted();
    //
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
    Matrix_VB SubMatrix(int Line1N, int Col1N, int Line2N, int Col2N);
    //
    //
    Matrix_VB MinorTo(int LineN, int ColN);
    void Minor(int LineN, int ColumnN);
    double AlgSuppl(int LineN, int ColumnN);
    double Determinant();
    Matrix_VB UnionMatrix();
    Matrix_VB InverseMatrix();
    //
    QString ToString();
    std::string ToStdString();
};

#endif // MYMATHLIB_H
