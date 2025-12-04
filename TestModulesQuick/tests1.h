#ifndef TESTS1_H
#define TESTS1_H

#include"mylib.h"
#include"mymathlib.h"
#include"fluttermodels.h"

//class tests1
//{
//public:
//    tests1();
//};



double fRungeTest1RPE1(int n, double t, const double*y);
double fRungeTest1RPE2(int n, double t, const double*y);
double fRungeTest1RPE3(int n, double t, const double*y);
double fRungeTest1RPE4(int n, double t, const double*y);


void TestRungeSimple();
void TestRungeClass();
void TestRungeClass_vVoid();
void TestPolynomialEqsPowerFrom2To4();
void TestPolynomialEqsPowerFrom2To4_AsClass();
void TestPolynomialEqsPowerFrom2To4_AsClass_complex();
void TestComplexNum();
////void TestFlutterModel_SingleIsolatedBladeNoFriction_v1();
//void TestFlutterModel_SingleIsolatedBladeNoFriction_v2();
void TestReadCSVLine();
void TestReadingTextFileLineByLine();
void TestReadingTextFileByKeyWordsSearch();

#endif // TESTS1_H
