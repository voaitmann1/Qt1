#include "tests.h"

/*tests::tests()
{

}*/

void Test1DLib(){
    TValsShowHide vsh;
    vsh.EnableWriting();
    vsh.ConsoleInterface=true;
    //vsh.
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18};
    int Q=8;
    int* X=line1;
    int val1=10;
    std::cout<<"Array bef add: "<<std::endl;
    for(int i=1; i<=Q; i++){ std::cout<<X[i-1]<<"; "; }
    std::cout<<std::endl;
    Array1DAddElement(X, Q, val1);
    std::cout<<"Array af add: "<<std::endl;
    for(int i=1; i<=Q; i++){
        std::cout<<X[i-1]<<"; ";
    }
    std::cout<<std::endl;
    std::cout<<"Going further... ";
    int * X2;//=line1;
    int FirstDefaultValues, FromN, Lnew;
    FirstDefaultValues=3;
    FromN=2;
    Lnew=12;
    X2=line1;
    std::vector<int>Y;
    std::cout<<"Sub-array"<<std::endl;
    std::cout<<"Ini array"<<std::endl;
    Q=Y.size();
    Q=8;
    //Array1DGetSubArray(T*x, int Lold, int Lnew=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL)
    Y= Array1DGetSubArray_byLs(X2, 8, Lnew, FromN, FirstDefaultValues);
    for(int i=1; i<=Q; i++){
        std::cout<<line1[i-1]<<"; ";
    }
    std::cout<<std::endl;
    std::cout<<"Sub-array: 3 default vals before, start with 2nd, L=12"<<std::endl;
    std::cout<<std::endl;
    for(int i=1; i<=Lnew; i++){
        std::cout<<Y[i-1]<<"; ";
    }
    std::cout<<std::endl;
    std::cout<<"Sub-array: 3 default vals before, start with 2nd, L=6"<<std::endl;
    FromN=2;
    Lnew=6;
    X2=line1;
    //Array1DGetSubArray(T*x, int Lold, int Lnew=0, int FromN=1, int FirstDefaultValues=0, T*DfltValParam=NULL)
    Y= Array1DGetSubArray_byLs(X2, 8, Lnew, FromN, FirstDefaultValues);
    Q=Y.size();
    for(int i=1; i<=Lnew; i++){
        std::cout<<Y[i-1]<<"; ";
    }
    std::cout<<std::endl;
    std::cout<<std::endl;
    std::cout<"Sub array to seek"<<std::endl;
    std::cout<"Ini array:"<<std::endl;
    int line2[]={11, 12, 10, 20, 30, 16, 17, 10, 20, 30, 111, 10, 20, 114, 20, 30, 117};
    int lineToSeekIn2[]={10, 20, 30};
    std::vector<int>Ns=Array1DSeek(line2, lineToSeekIn2, 17, 3);
    std::cout<<"Found: "<<Ns.size()<<" positions"<<endl;
    std::cout<<std::endl;
}//Test1DLib()

void Test2DLib(){
    TValsShowHide vsh;
    vsh.EnableWriting();
    vsh.ConsoleInterface=true;
    //
    std::vector<std::vector<int>>vect2D1;
    Array2DSize size, size2;
    //int line1[]={11, 12, 13, 14, 15, 16, 17, 18};
    //int line2[]={21, 22, 23, 24, 25, 26, 27, 28};
    //int line3[]={31, 32, 33, 34, 35, 36, 37, 38};
    //int line4[]={41, 42, 43, 44, 45, 46, 47, 48};
    //int line5[]={51, 52, 53, 54, 55, 56, 57, 58};
    //int line6[]={61, 62, 63, 64, 65, 66, 67, 68};
    //int line7[]={71, 72, 73, 74, 75, 76, 77, 78};
    //int line8[]={81, 82, 83, 84, 85, 86, 87, 88};
    // ab S M can fy arrs of ne egal len
    int Q=7, Lcur;
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18};
    int line2[]={21, 10, 23, 24, 25, 26 };
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38};
    int line4[]={41, 42, 43, 20, 50};
    int line5[]={51, 52, 40, 30, 60, 10, 20, 30};
    int line6[]={61, 10, 40, 60, 65, 66, 67 };
    int line7[]={71, 20, 73, 60, 75, 50, 60};
    int line8[]={81, 30, 83, 84, 85, 86, 87, 88};
    int line9[]={91, 92, 93, 94, 95, 96};
    //
    int col1[]={ 10,  20,  30,  40,  50,  60,  70};
    int col2[]={100, 200, 300, 400, 500, 600, 700};
    int col3[]=
    { 10,  20,  30,  40,  50,  60,  70, 80};
    std::vector<int> v_col3=
    { 10,  20,  30,  40,  50,  60,  70, 80};
    //
    int sline1[]={10, 20, 30};
    int sline2[]={40};
    int sline3[]={50, 60};
    int aline1[]={100, 200, 300, 400, 500, 600};
    //
    int** plines, **plines2=NULL;
    //
    int*DefaultParam=new int;
    *DefaultParam=-1;
    //
    plines=new int*[Q];
    plines[1-1]=line1;
    size.AddExt(8);
    plines[2-1]=line2;
    size.AddExt(6);
    plines[3-1]=line3;
    size.AddExt(8);
    plines[4-1]=line4;
    size.AddExt(5);
    plines[5-1]=line5;
    size.AddExt(8);
    plines[6-1]=line6;
    size.AddExt(6);
    plines[7-1]=line7;
    size.AddExt(7);
    //plines[8-1]=line8;
    //
    std::cout<<"arr[7,4]=="<<IntToStr(plines[7-1][4-1]).toStdString()<<std::endl;
    std::cout<<"Arr has "<<size.GetQExtRows()<<" ext rows, maxL="<<size.GetMaxLength()<<" minL="<<size.GetMinLength()<<std::endl;
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    //Array2DAddExtRow(plines, size, line8, -2, true, &vsh);
    Array2DAddExtRow(plines, size, line8, 8);
    std::cout<<"Arr has "<<size.GetQExtRows()<<" ext rows, maxL="<<size.GetMaxLength()<<" minL="<<size.GetMinLength()<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"arr[7,7]="<<plines[7-1][4-1]<<std::endl;
    std::cout<<"arr[8,3]="<<plines[8-1][3-1]<<std::endl;
    std::cout<<"arr[7,7]="<<IntToStr(plines[7-1][4-1]).toStdString()<<std::endl;
    std::cout<<"arr[8,3]="<<IntToStr(plines[8-1][3-1]).toStdString()<<std::endl;
    //
    std::cout<<"Del Ext Row 6"<<std::endl;
    //
    Array2DDelExtRow(plines, size, 6);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Ins Ext Row 6"<<std::endl;
    //
    //template<typename T> void Array2DInsExtRowToN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false){//, int ifDiff_ByArr0ByNew1Min2Max3=0)
    Array2DInsExtRowToN(plines, size, 6, 7, line6);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add Ine Col (simple, to each)"<<std::endl;
    //
    //template<typename T>void Array2DAddIneRow(T**&X, Array2DSize&size, T*rowParam, int wholeRowL, T*DfltValParam=NULL, bool AddToEachNotStretchToMax=true, int whatFromN=1, int whereFromN=1)
    Array2DAddIneRow(plines, size, col1);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add Ine Col (simple, stretch)"<<std::endl;
    //
    Array2DAddIneRow(plines, size, col2, 0, DefaultParam, false);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Ins Ine Col to N 4"<<std::endl;
    Array2DInsIneRow(plines, size, 4, v_col3 /*,8*/);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<std::endl;
    //
    std::cout<<"Del Ine Col  N 4"<<std::endl;
    Array2DDelIneRow(plines, size, 4);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Transpose 1st"<<std::endl;
    vect2D1=Array2DTransposeTo(plines, size);
    Array2DTranspose(plines, size);
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Transpose 2nd back"<<std::endl;
    //vect2D1=Array2DTransposeTo(plines, size);
    Array2DTranspose(plines, size);
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add to ext row N 4"<<std::endl;
    Array2DAddToExtRowN(plines, size, 4, aline1, 6, 2, 3);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Ins to ext row N 6 pos N 5"<<std::endl;
    Array2DInsToExtRowN(plines, size, 12345, 6, 5);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Del from ext row N 6 pos N 5"<<std::endl;
    Array2DDelInExtRowN(plines, size, 6, 5);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add ext row"<<std::endl;
    Array2DAddExtRow(plines, size, line9, 6);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    /*
    std::cout<<"SetSize: 8, 7, 7, 5, 5, 4, 3, 3, 2"<<std::endl;
    int lengthes[]={8, 7, 7, 5, 5, 4, 3, 3, 2};
    Array2DSetSize(plines, size, 9, lengthes);
    size.Set(9, lengthes);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    */
    //
    //---------------------------
    if(DefaultParam!=NULL){
        delete DefaultParam;
    }
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        delete[]plines[i-1];
    }
    delete[]plines;
    //
    std::cout<<std::endl<<"Test2DLib finishes working"<<std::endl<<std::endl;
}//Test2DLib()

void Test2DLib2(){
    TValsShowHide vsh;
    vsh.EnableWriting();
    vsh.ConsoleInterface=true;
    //
    std::vector<std::vector<int>>vect2D1;
    Array2DSize size, size2;
    //int line1[]={11, 12, 13, 14, 15, 16, 17, 18};
    //int line2[]={21, 22, 23, 24, 25, 26, 27, 28};
    //int line3[]={31, 32, 33, 34, 35, 36, 37, 38};
    //int line4[]={41, 42, 43, 44, 45, 46, 47, 48};
    //int line5[]={51, 52, 53, 54, 55, 56, 57, 58};
    //int line6[]={61, 62, 63, 64, 65, 66, 67, 68};
    //int line7[]={71, 72, 73, 74, 75, 76, 77, 78};
    //int line8[]={81, 82, 83, 84, 85, 86, 87, 88};
    // ab S M can fy arrs of ne egal len
    int Q=7, Lcur;
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18};
    int line2[]={21, 10, 23, 24, 25, 26 };
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38};
    int line4[]={41, 42, 43, 20, 50};
    int line5[]={51, 52, 40, 30, 60, 10, 20, 30};
    int line6[]={61, 10, 40, 60, 65, 66, 67 };
    int line7[]={71, 20, 73, 60, 75, 50, 60};
    int line8[]={81, 30, 83, 84, 85, 86, 87, 88};
    int line9[]={91, 92, 93, 94, 95, 96};
    //
    int col1[]={ 10,  20,  30,  40,  50,  60,  70};
    int col2[]={100, 200, 300, 400, 500, 600, 700};
    int col3[]={ 10,  20,  30,  40,  50,  60,  70, 80};
    std::vector<int> v_col3={ 10,  20,  30,  40,  50,  60,  70, 80};
    //
    int sline1[]={10, 20, 30};
    int sline2[]={40};
    int sline3[]={50, 60};
    int aline1[]={100, 200, 300, 400, 500, 600};
    //
    int** plines, **plines2=NULL;
    //
    int*DefaultParam=new int;
    *DefaultParam=-1;
    //
    plines=new int*[Q];
    plines[1-1]=line1;
    size.AddExt(8);
    plines[2-1]=line2;
    size.AddExt(6);
    plines[3-1]=line3;
    size.AddExt(8);
    plines[4-1]=line4;
    size.AddExt(5);
    plines[5-1]=line5;
    size.AddExt(8);
    plines[6-1]=line6;
    size.AddExt(6);
    plines[7-1]=line7;
    size.AddExt(7);
    //plines[8-1]=line8;
    //
    std::cout<<"arr[7,4]=="<<IntToStr(plines[7-1][4-1]).toStdString()<<std::endl;
    std::cout<<"Arr has "<<size.GetQExtRows()<<" ext rows, maxL="<<size.GetMaxLength()<<" minL="<<size.GetMinLength()<<std::endl;
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    //Array2DAddExtRow(plines, size, line8, -2, true, &vsh);
    Array2DAddExtRow(plines, size, line8, 8);
    std::cout<<"Arr has "<<size.GetQExtRows()<<" ext rows, maxL="<<size.GetMaxLength()<<" minL="<<size.GetMinLength()<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
       }
       std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"arr[7,7]="<<plines[7-1][4-1]<<std::endl;
    std::cout<<"arr[8,3]="<<plines[8-1][3-1]<<std::endl;
    std::cout<<"arr[7,7]="<<IntToStr(plines[7-1][4-1]).toStdString()<<std::endl;
    std::cout<<"arr[8,3]="<<IntToStr(plines[8-1][3-1]).toStdString()<<std::endl;
    //
    std::cout<<"Del Ext Row 6"<<std::endl;
    //
    Array2DDelExtRow(plines, size, 6);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Ins Ext Row 6"<<std::endl;
    //
    //template<typename T> void Array2DInsExtRowToN(T**&X, const Array2DSize&size, int ExtRowN, int wholeRowL=0, T*rowParam=NULL, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false){//, int ifDiff_ByArr0ByNew1Min2Max3=0)
    Array2DInsExtRowToN(plines, size,6, 7,  line6);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add Ine Col (simple, to each)"<<std::endl;
    //
    Array2DAddIneRow(plines, size, col1);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add Ine Col (simple, stretch)"<<std::endl;
    // Array2DAddIneRow(T**&X,  Array2DSize&size, T*Row, int wholeRowL=0, T*DfltValParam=NULL,  bool AddToEachNotStretchToMax=true, int WhatFromN=1, int WhereFromN=1)
    Array2DAddIneRow(plines, size, col2, 0, DefaultParam, false);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Ins Ine Col to N 4"<<std::endl;
    Array2DInsIneRow(plines, size, 4, v_col3 /*,8*/);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<std::endl;
    //
    std::cout<<"Del Ine Col  N 4"<<std::endl;
    Array2DDelIneRow(plines, size, 4);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Transpose 1st"<<std::endl;
    vect2D1=Array2DTransposeTo(plines, size);
    Array2DTranspose(plines, size);
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Transpose 2nd back"<<std::endl;
    //vect2D1=Array2DTransposeTo(plines, size);
    Array2DTranspose(plines, size);
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add to ext row N 4"<<std::endl;
    Array2DAddToExtRowN(plines, size, 4, aline1, 6, 2, 3);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Ins to ext row N 6 pos N 5"<<std::endl;
    Array2DInsToExtRowN(plines, size, 12345, 6, 5);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Del from ext row N 6 pos N 5"<<std::endl;
    Array2DDelInExtRowN(plines, size, 6, 5);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Add ext row"<<std::endl;
    Array2DAddExtRow(plines, size, line9, 6);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    /*
    std::cout<<"SetSize: 8, 7, 7, 5, 5, 4, 3, 3, 2"<<std::endl;
    int lengthes[]={8, 7, 7, 5, 5, 4, 3, 3, 2};
    Array2DSetSize(plines, size, 9, lengthes);
    size.Set(9, lengthes);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    */
    //
    //---------------------------
    if(DefaultParam!=NULL){
        delete DefaultParam;
    }
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        delete[]plines[i-1];
    }
    delete[]plines;
    //
    std::cout<<std::endl<<"Test2DLib finishes working"<<std::endl<<std::endl;
}// Test2DLib2();


void Test2DVectLib2(){
    TValsShowHide vsh, *vsh_empty=NULL;
    vsh.EnableWriting();
    vsh.ConsoleInterface=true;
    //
    std::vector<std::vector<int>>vect2D1;
    Array2DSize size, size2;
    //
    std::vector<std::vector<int>> vlines, vlines2;
    std::vector<int>row;
    //
    int Q=7, Lcur;
    //
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18}; //8
    int line2[]={21, 10, 23, 24, 25, 26};         //6
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38}; //8
    int line4[]={41, 42, 43, 20, 50};             //5
    int line5[]={51, 52, 40, 30, 60, 10, 20, 30}; //8
    int line6[]={61, 10, 40, 60, 65, 66, 67};     //7
    int line7[]={71, 20, 73, 60, 75, 50, 60};     //7
    int line8[]={81, 30, 83, 84, 85, 86, 87, 88}; //8
    int line9[]={91, 92, 93, 94, 95, 96};         //6
    //
    int col1[]={ 10,  20,  30,  40,  50,  60,  70};
    int col2[]={100, 200, 300, 400, 500, 600, 700};
    int col3[]={ 10,  20,  30,  40,  50,  60,  70, 80};
    std::vector<int> v_col3={ 10,  20,  30,  40,  50,  60,  70, 80};
    //
    int sline1[]={10, 20, 30};
    int sline2[]={40};
    int sline3[]={50, 60};
    int aline1[]={100, 200, 300, 400, 500, 600};
    //
    std::cout<<std::endl<<"Test2DVectLib2 starts"
                          " working"<<std::endl<<std::endl;
    //
    int*DefaultParam=new int;
    *DefaultParam=-1;
    //
    row.clear();
    Array1DAssign(row, line1, 8);
    size.AddExt(8);
    //
    vlines.push_back(row);
    //size.AddExt(8);
    Array1DAssign(row, line2, 6);
    Array1DAddElement(vlines, row);
    //size.AddExt(6);
    Array1DAssign(row, line3, 8);
    Array1DAddElement(vlines, row);
    //size.AddExt(8);
    Array1DAssign(row, line4, 5);
    Array1DAddElement(vlines, row);
    //size.AddExt(5);
    Array1DAssign(row, line5, 8);
    Array1DAddElement(vlines, row);
    //size.AddExt(8);
    Array1DAssign(row, line6, 7);
    Array1DAddElement(vlines, row);
    //size.AddExt(6);
    Array1DAssign(row, line7, 7);
    Array1DAddElement(vlines, row);
    //size.AddExt(7);
    //
    std::cout<<"arr[7,4]=="<<IntToStr(vlines[7-1][4-1]).toStdString()<<std::endl;
    std::cout<<"Arr has "<<size.GetQExtRows()<<" ext rows, maxL="<<size.GetMaxLength()<<" minL="<<size.GetMinLength()<<std::endl;
    Array2DShowConsole(vlines);
    //

    //Array2DAddExtRow(plines, size, line8, -2, true, &vsh);
    Array1DAssign(row, line8, 8);
    //Array2DAddExtRow(vlines, line);
    vlines.push_back(row);
    std::cout<<"Arr has "<<vlines.size()<<" ext rows, maxL="<<GetMaxLengthOfVector2DExtRows(vlines)<<" minL="<<GetMinLengthOfVector2DExtRows(vlines)<<std::endl;
    //
    Array2DShowConsole(vlines);
    //

    std::cout<<"arr[7,7]="<<vlines[7-1][4-1]<<std::endl;
    std::cout<<"arr[8,3]="<<vlines[8-1][3-1]<<std::endl;
    std::cout<<"arr[7,7]="<<IntToStr(vlines[7-1][4-1]).toStdString()<<std::endl;
    std::cout<<"arr[8,3]="<<IntToStr(vlines[8-1][3-1]).toStdString()<<std::endl;
    //
    std::cout<<"Del Ext Row 6"<<std::endl;
    //
    Array2DDelExtRow(vlines, 6);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(vlines);
    //
    std::cout<<"Ins Ext Row 6"<<std::endl;
    //
    Array1DAssign(row, line6, 7);
    //
    //
    Array2DInsExtRowToN(vlines, 6, row);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(vlines);
    //
    std::cout<<"Add Ine Col (simple, to each)"<<std::endl;
    //
    Array1DAssign(row, col1, 7);
    Array2DAddIneRow(vlines, row);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    //
    std::cout<<"Add Ine Col (simple, stretch)"<<std::endl;
    // Array2DAddIneRow(T**&X,  Array2DSize&size, T*Row, int wholeRowL=0, T*DfltValParam=NULL,  bool AddToEachNotStretchToMax=true, int WhatFromN=1, int WhereFromN=1)
    Array1DAssign(row, col1, 7);
    //
    //template<typename T>void Array2DAddIneRow(std::vector<std::vector<T>>&X, std::vector<T>rowParam, bool AddToEachNotStretchToMax=true, T*DfltValParam=NULL, int whatFromN=1, int whereFromN=1)
    Array2DAddIneRow(vlines,  row, false, DefaultParam);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(vlines);
    //
    std::cout<<"Ins Ine Col to N 4"<<std::endl;
    //
    //template<typename T>void Array2DInsIneRow(std::vector<std::vector<T>>&X, std::vector<T>rowParam, int N, T*DfltValParam=NULL, int whatFromN=1, int whereFromN=1)
    Array2DInsIneRow(vlines,  v_col3, 4 );
    std::cout<<"Now array is:"<<std::endl;
    //
    //Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    std::cout<<std::endl;
    //
    std::cout<<"X[1][10]=90"<<std::endl;
    vlines[1-1][10-1]=90;
    std::cout<<"Now array is:"<<std::endl;
    Array2DShowConsole(vlines);
    //

    std::cout<<"Del Ine Col  N 4"<<std::endl;
    Array2DDelIneRow(vlines, 4);
    std::cout<<"Now array is:"<<std::endl;
    //
    //Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    std::cout<<std::endl;

    //
    std::cout<<"Transpose 1st"<<std::endl;
    vect2D1=Array2DTransposeTo(vlines);
    Array2DTranspose(vlines);
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    std::cout<<"Transpose 2nd back"<<std::endl;
    //vect2D1=Array2DTransposeTo(plines, size);
    Array2DTranspose(vlines);
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    //
    std::cout<<"Add to ext row N 4"<<std::endl;
    //
    Array1DAssign(row, aline1);
    //template<typename T>void Array2DAddToExtRowN(std::vector<std::vector<T>>X, int rowN, std::vector<T>rowParam, int whatFromN=1, int InsDefaultValsBefore=0, T*DfltValParam=NULL)
    Array2DAddToExtRowN(vlines, 4, row, 2, 3);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    //
    std::cout<<"Ins to ext row N 6 pos N 5"<<std::endl;
    //
    //template<typename T> void Array2DInsExtRowToN(std::vector<std::vector<T>>X, int ExtRowN, std::vector<T>rowParam, T*DefaultValParam=NULL, int FromN=1, int DefaultValuesBefore=0, bool KeepIfRect=false)
    //template<typename T>void Array2DInsToExtRowN(std::vector<T>&X,const T&val, int rowN, int ElementN)
    Array2DInsToExtRowN(vlines, 12345, 6, 5);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    //
    std::cout<<"Del from ext row N 6 pos N 5"<<std::endl;
    Array2DDelInExtRowN(vlines, 6, 5);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    //
    std::cout<<"Add ext row"<<std::endl;
    Array1DAssign(row, line9, 6);//, sizeof(line9)/sizeof(line9[0]);
    Array2DAddExtRow(vlines, row, 6);
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);

    //
    //
    //---------------------------
    if(DefaultParam!=NULL){
        delete DefaultParam;
    }

    std::cout<<std::endl<<"Test2DVectLib2 finishes working"<<std::endl<<std::endl;
}// Test2DVectLib2();

void TestArr2DResizeAndTransposeV1(){
    std::cout<<"TestArr2DResizeAndTransposeV1 starts working"<<std::endl<<std::endl;
    int Q1=8, Q2=9, Q, Lcur;
    int lengthes1[]={10, 10, 10, 10, 10, 10, 10, 6};
    int lengthes2[]{  8,  7,  7,  5,   5, 4,  3, 3, 2};//no = sign!! Ma work't!
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18, 10, 100};
    int line2[]={21, 10, 23, 24, 25, 26, 20, -1, -1, 200};
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38, 30, 300};
    int line4[]={41, 42, 43, 20, 50, 40, -1, -1, -1, 400};
    int line5[]={51, 52, 40, 50, 60, 10, 20, 30, 50, 500};
    int line6[]={61, 10, 40, 60, 65, 66, 67, 60, -1, 600};
    int line7[]={71, 20, 73, 60, 75, 50, 60, 60, -1, 700};
    int line8[]={91, 92, 93, 94, 95, 96};
    int **plines;
    Array2DSize size, size2;
    size.Set(Q1, lengthes1 );
    plines=new int*[Q1];
    plines[1-1]=line1;
    //size.AddExt(8);
    plines[2-1]=line2;
    //size.AddExt(6);
    plines[3-1]=line3;
    //size.AddExt(8);
    plines[4-1]=line4;
    //size.AddExt(5);
    plines[5-1]=line5;
    //size.AddExt(8);
    plines[6-1]=line6;
    //size.AddExt(6);
    plines[7-1]=line7;
    //size.AddExt(7);
    plines[8-1]=line8;
    //size.AddExt(6);
    //
    std::cout<<"First array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Resize:"<<std::endl;
    //
    Q=9;
    size2.Set(Q, lengthes2);
    Array2DSetSize(plines, size, size2);
    //
    std::cout<<"Now array is:"<<std::endl;
    size.Assign(size2);
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Transpose:"<<std::endl;
    //
    Q=9;
    size.Set(Q, lengthes2);
    Array2DTranspose(plines, size);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    //---------------------------
    //if(DefaultParam!=NULL){
    //    delete DefaultParam;
    //}
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        delete[]plines[i-1];
    }
    delete[]plines;
    std::cout<<std::endl<<"TestArr2DResizeAndTransposeV1 finishes working"<<std::endl<<std::endl;
}//TestArr2DResizeAndTransposeV1
void TestArr2DResizeAndTransposeV1_1(){
    std::cout<<"TestArr2DResizeAndTransposeV1 starts working"<<std::endl<<std::endl;
    int Q1=8, Q2=9, Q, Lcur;
    int lengthes1[]={10, 10, 10, 10, 10, 10, 10, 6};
    int lengthes2[]{  8,  7,  7,  5,   5, 4,  3, 3, 2};//no = sign!! Ma work't!
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18, 10, 100};
    int line2[]={21, 10, 23, 24, 25, 26, 20, -1, -1, 200};
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38, 30, 300};
    int line4[]={41, 42, 43, 20, 50, 40, -1, -1, -1, 400};
    int line5[]={51, 52, 40, 50, 60, 10, 20, 30, 50, 500};
    int line6[]={61, 10, 40, 60, 65, 66, 67, 60, -1, 600};
    int line7[]={71, 20, 73, 60, 75, 50, 60, 60, -1, 700};
    int line8[]={91, 92, 93, 94, 95, 96};
    int **plines;
    Array2DSize size, size2;
    size.Set(Q1, lengthes1 );
    plines=new int*[Q1];
    for(int i=1; i<=Q1; i++){
        plines[i-1]=NULL;
    }
    //plines[1-1]=line1;
    Array1DAssign(plines[1-1], 0, line1, 8);
    //size.AddExt(8);
    //plines[2-1]=line2;
    Array1DAssign(plines[2-1], 0, line2, 6);
    //size.AddExt(6);
    //plines[3-1]=line3;
    Array1DAssign(plines[3-1], 0, line3, 8);
    //size.AddExt(8);
    //plines[4-1]=line4;
    Array1DAssign(plines[4-1], 0, line4, 5);
    //size.AddExt(5);
    //plines[5-1]=line5;
    Array1DAssign(plines[5-1], 0, line5, 8);
    //size.AddExt(8);
    //plines[6-1]=line6;
    Array1DAssign(plines[6-1], 0, line6, 6);
    //size.AddExt(6);
    //plines[7-1]=line7;
    Array1DAssign(plines[7-1], 0, line7, 7);
    //size.AddExt(7);
    //plines[8-1]=line8;
    Array1DAssign(plines[8-1], 0, line8, 6);
    //size.AddExt(6);
    //
    std::cout<<"First array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Resize:"<<std::endl;
    //
    Q=9;
    size2.Set(Q, lengthes2);
    Array2DSetSize(plines, size, size2);
    //
    std::cout<<"Now array is:"<<std::endl;
    size.Assign(size2);
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"Transpose:"<<std::endl;
    //
    Q=9;
    size.Set(Q, lengthes2);
    Array2DTranspose(plines, size);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        Lcur=size.GetLength(i);
        std::cout<<" N "<<i<<" L= "<<Lcur<<" : ";
        for(int j=1; j<=Lcur; j++){
            std::cout<<plines[i-1][j-1]<<"; ";
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    //---------------------------
    //if(DefaultParam!=NULL){
    //    delete DefaultParam;
    //}
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        delete[]plines[i-1];
    }
    delete[]plines;
    std::cout<<std::endl<<"TestArr2DResizeAndTransposeV1 finishes working"<<std::endl<<std::endl;
}//TestArr2DResizeAndTransposeV1_1
void TestArr2DResizeAndTransposeV2(){
    TValsShowHide vsh;
    vsh.ConsoleInterface=true;
    vsh.EnableWriting();
    std::vector<Int2DVectorOfSizeOrCoords>NsInArr2D;
    std::cout<<"TestArr2DResizeAndTransposeV2 starts working"<<std::endl<<std::endl;
    bool b;
    int extRowN, ineRowN, Lcur1, Lcur2, extRowN1, ineRowN1, extRowN2, ineRowN2;
    int Q1=8, Q2=9, Q, Lcur;
    int lengthes1[]={10, 10, 10, 10, 10, 10, 10, 6};
    int lengthes2[]{  8,  7,  7,  5,   5, 4,  3, 3, 2};//no = sign!! Ma work't!
    int lengthes3[]{3, 1, 2};
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18, 10, 100};
    int line2[]={21, 10, 23, 24, 25, 26, 20, -1, -1, 200};
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38, 30, 300};
    int line4[]={41, 42, 43, 20, 50, 40, -1, -1, -1, 400};
    int line5[]={51, 52, 40, 50, 60, 10, 20, 30, 50, 500};
    int line6[]={61, 10, 40, 60, 65, 66, 67, 60, -1, 600};
    int line7[]={71, 20, 73, 60, 75, 50, 60, 60, -1, 700};
    int line8[]={91, 92, 93, 94, 95, 96};
    int ar1[]{10, 20, 30};
    int ar2[]{40};
    int ar3[]{50, 60};
    int **plines, **arr2;
    Array2DSize size, size2;
    size.Set(Q1, lengthes1 );
    plines=new int*[Q1];
    for(int i=1; i<=Q1; i++){
        Lcur=size.GetLength(i);
        plines[i-1]=new int[Lcur];
    }
    for(int i=1; i<=Q1; i++){
        Lcur=size.GetLength(i);
        switch(i){
            case 1:
                for(int j=1; j<=Lcur; j++){
                    plines[i-1][j-1]=line1[j-1];
                }
            break;
            case 2:
                for(int j=1; j<=Lcur; j++){
                    plines[i-1][j-1]=line2[j-1];
                }
            break;
            case 3:
                for(int j=1; j<=Lcur; j++){
                    plines[i-1][j-1]=line3[j-1];
                }
            break;
            case 4:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line4[j-1];
            }
            break;
            case 5:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line5[j-1];
            }
            break;
            case 6:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line6[j-1];
            }
            break;
            case 7:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line7[j-1];
            }
            break;
            case 8:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line8[j-1];
            }
            break;
        }
    }
    //
    std::cout<<"First array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(plines, size);
    std::cout<<std::endl;
    //
    std::cout<<"Resize:"<<std::endl;
    //
    Q=9;
    size2.Set(Q, lengthes2);
    Array2DSetSize(plines, size, size2);
    //
    size.Assign(size2);
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(plines, size);
    std::cout<<std::endl;
    //
    //
    std::cout<<"Transpose:"<<std::endl;
    //
    Q=9;
    size.Set(Q, lengthes2);
    Array2DTranspose(plines, size);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(plines, size);
    //
    std::cout<<"vals[4, 4]="<<plines[4-1][4-1]<<std::endl;
    std::cout<<"vals[5, 3]="<<plines[5-1][3-1]<<std::endl;
    std::cout<<"Swap vals (4, 4) -> (5, 3):"<<std::endl;
    //
    Array2DSwapVals(plines, size, 4, 4, 5, 3);
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(plines, size);
    //
    size2.Set(3, lengthes3);
    arr2=new int*[3];
    for(int i=1; i<=3; i++){
        arr2[i-1]=NULL;
    }
    Array1DAssign(arr2[1-1], 0, ar1, 3);
    Array1DAssign(arr2[2-1], 0, ar2, 1);
    Array1DAssign(arr2[3-1], 0, ar3, 2);
    Q2=size2.GetQExtRows();
    //
    extRowN=4;
    ineRowN=3;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2, size2);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(plines, size, arr2, size2, extRowN, ineRowN, true, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    for(extRowN2=1; extRowN2<=Q2; extRowN2++){
        Lcur2=size2.GetLength(extRowN2);
        for(ineRowN2=1; ineRowN2<=Lcur2; ineRowN2++){
            extRowN1=extRowN+ineRowN2-1;
            Lcur1= size.GetLength(extRowN1);
            ineRowN1=ineRowN+extRowN2-1;
            std::cout<<" extRowN1="<<extRowN1<<" ineRowN1="<<ineRowN1<<" extRowN2="<<extRowN2<<" ineRowN2="<<ineRowN2<<std::endl;
            if(ineRowN1<=Lcur1 && extRowN1<=Q1){
                std::cout<<"val["<<extRowN1<<"]["<<ineRowN1<<"]="<<plines[extRowN1-1][ineRowN1-1]<<std::endl;
            }else{
                std::cout<<"No such member"<<std::endl;
            }
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    extRowN=2;
    ineRowN=1;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2, size2);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(plines, size, arr2, size2, extRowN, ineRowN, true, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    for(extRowN2=1; extRowN2<=Q2; extRowN2++){
        Lcur2=size2.GetLength(extRowN2);
        for(ineRowN2=1; ineRowN2<=Lcur2; ineRowN2++){
            extRowN1=extRowN+ineRowN2-1;
            Lcur1= size.GetLength(extRowN1);
            ineRowN1=ineRowN+extRowN2-1;
            std::cout<<" extRowN1="<<extRowN1<<" ineRowN1="<<ineRowN1<<" extRowN2="<<extRowN2<<" ineRowN2="<<ineRowN2<<std::endl;
            if(ineRowN1<=Lcur1 && extRowN1<=Q1){
                std::cout<<"val["<<extRowN1<<"]["<<ineRowN1<<"]="<<plines[extRowN1-1][ineRowN1-1]<<std::endl;
            }else{
                std::cout<<"No such member"<<std::endl;
            }
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    std::cout<<"OR:"<<std::endl;
    Array2DShowConsole(plines, size, "; ", &size2, extRowN, ineRowN, true);
    std::cout<<std::endl;
    //
    Array2DPositions poss;
    int countFound;
   // Array2DPositions Array2DSeekSubArr2D_v1(T**where, const Array2DSize&sizeWhere, T**what, const Array2DSize&sizeWhat, bool TransposedAndRFeversedExtRowsSucc=false, TValsShowHide*vsh=NULL)
    //poss=Array2DSeekSubArr2D_v1(plines, size, arr2, size2, true, &vsh);
    poss=Array2DSeekSubArr2D_v1(plines, size, arr2, size2, true);
    countFound=poss.GetQuantity();
    if(countFound==0){
        std::cout<<"Not found"<<std::endl;
    }else{
        std::cout<<"Found: "<<countFound<<" found:"<<std::endl;
        for(int i=1; i<=countFound; i++){
            std::cout<<i<<") "<<" ExtRown="<<poss.GetExtRowN(i)<<" InePosN="<<poss.GetIneRowN(i)<<std::endl;
        }
    }
    //
    //---------------------------
    //if(DefaultParam!=NULL){
    //    delete DefaultParam;
    //}
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        delete[]plines[i-1];
    }
    delete[]plines;
    std::cout<<std::endl<<"TestArr2DResizeAndTransposeV2 finishes working"<<std::endl<<std::endl;
}//TestArr2DResizeAndTransposeV2()

void TestArr2DResizeAndTransposeV2AndSeek(){
    TValsShowHide vsh;
    vsh.ConsoleInterface=true;
    vsh.EnableWriting();
    std::vector<Int2DVectorOfSizeOrCoords>NsInArr2D;
    std::cout<<"TestArr2DResizeAndTransposeV2AndSeek starts working"<<std::endl<<std::endl;
    bool b;
    int extRowN, ineRowN, Lcur1, Lcur2, extRowN1, ineRowN1, extRowN2, ineRowN2;
    int Q1=8, Q2=9, Q, Lcur;
    int lengthes1[]={10, 10, 10, 10, 10, 10, 10, 6};
    int lengthes2[]{  8,  7,  7,  5,   5, 4,  3, 3, 2};//no = sign!! Ma work't!
    int lengthes3[]{3, 1, 2};
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18, 10, 100};
    int line2[]={21, 10, 23, 24, 25, 26, 20, -1, -1, 200};
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38, 30, 300};
    int line4[]={41, 42, 43, 20, 50, 40, -1, -1, -1, 400};
    int line5[]={51, 52, 40, 50, 60, 10, 20, 30, 50, 500};
    int line6[]={61, 10, 40, 60, 65, 66, 67, 60, -1, 600};
    int line7[]={71, 20, 73, 60, 75, 50, 60, 60, -1, 700};
    int line8[]={91, 92, 93, 94, 95, 96};
    int ar1[]{10, 20, 30};
    int ar2[]{40};
    int ar3[]{50, 60};
    int **plines, **arr2;
    Array2DSize size, size2, sizeSA;
    Array2DPositions poss;
    int countFound;
    //
    sizeSA.Set(3, lengthes3);
    arr2=new int*[3];
    for(int i=1; i<=3; i++){
        arr2[i-1]=NULL;
    }
    Array1DAssign(arr2[1-1], 0, ar1, 3);
    Array1DAssign(arr2[2-1], 0, ar2, 1);
    Array1DAssign(arr2[3-1], 0, ar3, 2);
    Q2=sizeSA.GetQExtRows();

    //
    size.Set(Q1, lengthes1 );
    plines=new int*[Q1];
    for(int i=1; i<=Q1; i++){
        Lcur=size.GetLength(i);
        plines[i-1]=new int[Lcur];
    }
    for(int i=1; i<=Q1; i++){
        Lcur=size.GetLength(i);
        switch(i){
            case 1:
                for(int j=1; j<=Lcur; j++){
                    plines[i-1][j-1]=line1[j-1];
                }
            break;
            case 2:
                for(int j=1; j<=Lcur; j++){
                    plines[i-1][j-1]=line2[j-1];
                }
            break;
            case 3:
                for(int j=1; j<=Lcur; j++){
                    plines[i-1][j-1]=line3[j-1];
                }
            break;
            case 4:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line4[j-1];
            }
            break;
            case 5:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line5[j-1];
            }
            break;
            case 6:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line6[j-1];
            }
            break;
            case 7:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line7[j-1];
            }
            break;
            case 8:
            for(int j=1; j<=Lcur; j++){
                plines[i-1][j-1]=line8[j-1];
            }
            break;
        }
    }
    //
    std::cout<<"First array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(plines, size);
    std::cout<<std::endl;
    //
    std::cout<<"Resize:"<<std::endl;
    //
    Q=9;
    size2.Set(Q, lengthes2);
    Array2DSetSize(plines, size, size2);
    //
    size.Assign(size2);
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(plines, size);
    std::cout<<std::endl;
    //
    //
    std::cout<<"vals[4, 4]="<<plines[4-1][4-1]<<std::endl;
    std::cout<<"vals[3, 5]="<<plines[3-1][5-1]<<std::endl;
    std::cout<<"Swap vals (4, 4) -> (3, 5):"<<std::endl;
    //
    Array2DSwapVals(plines, size, 4, 4, 3, 5);
    //
    Q=size.GetQExtRows();
    std::cout<<"Now array is:"<<std::endl;
    Array2DShowConsole(plines, size);
    //
    //
    extRowN=3;
    ineRowN=4;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2, sizeSA);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(plines, size, arr2, sizeSA, extRowN, ineRowN, true, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    for(extRowN2=1; extRowN2<=Q2; extRowN2++){
        Lcur2=size2.GetLength(extRowN2);
        for(ineRowN2=1; ineRowN2<=Lcur2; ineRowN2++){
            extRowN1=extRowN+ineRowN2-1;
            Lcur1= size.GetLength(extRowN1);
            ineRowN1=ineRowN+extRowN2-1;
            std::cout<<" extRowN1="<<extRowN1<<" ineRowN1="<<ineRowN1<<" extRowN2="<<extRowN2<<" ineRowN2="<<ineRowN2<<std::endl;
            if(ineRowN1<=Lcur1 && extRowN1<=Q1){
                std::cout<<"val["<<extRowN1<<"]["<<ineRowN1<<"]="<<plines[extRowN1-1][ineRowN1-1]<<std::endl;
            }else{
                std::cout<<"No such member"<<std::endl;
            }
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    extRowN=1;
    ineRowN=2;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2, sizeSA);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(plines, size, arr2, sizeSA, extRowN, ineRowN, false, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    Array2DShowConsole(plines, size, "; ", &sizeSA, extRowN, ineRowN, true);
    std::cout<<std::endl;
    //

    //Array2DPositions Array2DSeekSubArr2D_v1(T**where, const Array2DSize&sizeWhere, T**what, const Array2DSize&sizeWhat, bool TransposedAndRFeversedExtRowsSucc=false, TValsShowHide*vsh=NULL)
    //poss=Array2DSeekSubArr2D_v1(plines, size, arr2, sizeSA, true, &vsh);
    poss=Array2DSeekSubArr2D_v1(plines, size, arr2, sizeSA, false);
    countFound=poss.GetQuantity();
    if(countFound==0){
        std::cout<<"Not found"<<std::endl;
    }else{
        std::cout<<"Found: "<<countFound<<" found:"<<std::endl;
        for(int i=1; i<=countFound; i++){
            std::cout<<i<<") "<<" ExtRown="<<poss.GetExtRowN(i)<<" InePosN="<<poss.GetIneRowN(i)<<std::endl;
        }
    }
    //
    //--------------------------------------------------------------
    std::cout<<"---------------------------------------------"<<std::endl;
    std::cout<<"Transpose:"<<std::endl;
    Q=9;
    size.Set(Q, lengthes2);
    Array2DTranspose(plines, size);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(plines, size);
    std::cout<<"---------------------------------------------"<<std::endl;
    //----------------------------------------------------------------
    //std::cout<<"vals[4, 4]="<<plines[4-1][4-1]<<std::endl;
    //std::cout<<"vals[5, 3]="<<plines[5-1][3-1]<<std::endl;
    //std::cout<<"Swap vals (4, 4) -> (5, 3):"<<std::endl;
    //Array2DSwapVals(plines, size, 4, 4, 5, 3);
    //Q=size.GetQExtRows();
    //Array2DShowConsole(plines, size);
    //
    /*
    size2.Set(3, lengthes3);
    arr2=new int*[3];
    for(int i=1; i<=3; i++){
        arr2[i-1]=NULL;
    }
    Array1DAssign(arr2[1-1], 0, ar1, 3);
    Array1DAssign(arr2[2-1], 0, ar2, 1);
    Array1DAssign(arr2[3-1], 0, ar3, 2);
    Q2=size2.GetQExtRows();
    */
    //
    extRowN=4;
    ineRowN=3;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2, sizeSA);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(plines, size, arr2, sizeSA, extRowN, ineRowN, true, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    for(extRowN2=1; extRowN2<=Q2; extRowN2++){
        Lcur2=size2.GetLength(extRowN2);
        for(ineRowN2=1; ineRowN2<=Lcur2; ineRowN2++){
            extRowN1=extRowN+ineRowN2-1;
            Lcur1= size.GetLength(extRowN1);
            ineRowN1=ineRowN+extRowN2-1;
            std::cout<<" extRowN1="<<extRowN1<<" ineRowN1="<<ineRowN1<<" extRowN2="<<extRowN2<<" ineRowN2="<<ineRowN2<<std::endl;
            if(ineRowN1<=Lcur1 && extRowN1<=Q1){
                std::cout<<"val["<<extRowN1<<"]["<<ineRowN1<<"]="<<plines[extRowN1-1][ineRowN1-1]<<std::endl;
            }else{
                std::cout<<"No such member"<<std::endl;
            }
        }
        std::cout<<std::endl;
    }
    std::cout<<std::endl;
    //
    extRowN=2;
    ineRowN=1;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2, sizeSA);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(plines, size, arr2, sizeSA, extRowN, ineRowN, true, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    Array2DShowConsole(plines, size, "; ", &sizeSA, extRowN, ineRowN, true);
    std::cout<<std::endl;
    //

    //Array2DPositions Array2DSeekSubArr2D_v1(T**where, const Array2DSize&sizeWhere, T**what, const Array2DSize&sizeWhat, bool TransposedAndRFeversedExtRowsSucc=false, TValsShowHide*vsh=NULL)
    //poss=Array2DSeekSubArr2D_v1(plines, size, arr2, sizeSA, true, &vsh);
    poss=Array2DSeekSubArr2D_v1(plines, size, arr2, sizeSA, true);
    countFound=poss.GetQuantity();
    if(countFound==0){
        std::cout<<"Not found"<<std::endl;
    }else{
        std::cout<<"Found: "<<countFound<<" found:"<<std::endl;
        for(int i=1; i<=countFound; i++){
            std::cout<<i<<") "<<" ExtRown="<<poss.GetExtRowN(i)<<" InePosN="<<poss.GetIneRowN(i)<<std::endl;
        }
    }
    //
    //---------------------------
    //if(DefaultParam!=NULL){
    //    delete DefaultParam;
    //}
    Q=size.GetQExtRows();
    for(int i=1; i<=Q; i++){
        delete[]plines[i-1];
    }
    delete[]plines;
    //
    Q2=sizeSA.GetQExtRows();
    for(int i=1; i<=Q2; i++){
        delete[]arr2[i-1];
    }
    delete[]arr2;
    //
    std::cout<<std::endl<<"TestArr2DResizeAndTransposeV2AndSeek finishes working"<<std::endl<<std::endl;
}//TestArr2DResizeAndTransposeV2AndSeek()

void TestVec2DResizeAndTransposeV2AndSeek(){
    TValsShowHide vsh;
    vsh.ConsoleInterface=true;
    vsh.EnableWriting();
    std::vector<Int2DVectorOfSizeOrCoords>NsInArr2D;
    std::cout<<"TestVec2DResizeAndTransposeV2AndSeek starts working"<<std::endl<<std::endl;
    bool b;
    int extRowN, ineRowN, Lcur1, Lcur2, extRowN1, ineRowN1, extRowN2, ineRowN2;
    int Q1=8, Q2=9, Q, Lcur;
    int lengthes1[]={10, 10, 10, 10, 10, 10, 10, 6};
    int lengthes2[]{  8,  7,  7,  5,   5, 4,  3, 3, 2};//no = sign!! Ma work't!
    int lengthes3[]{3, 1, 2};
    int line1[]={11, 10, 20, 30, 15, 16, 17, 18, 10, 100};
    int line2[]={21, 10, 23, 24, 25, 26, 20, -1, -1, 200};
    int line3[]={31, 50, 60, 10, 40, 30, 37, 38, 30, 300};
    int line4[]={41, 42, 43, 20, 50, 40, -1, -1, -1, 400};
    int line5[]={51, 52, 40, 50, 60, 10, 20, 30, 50, 500};
    int line6[]={61, 10, 40, 60, 65, 66, 67, 60, -1, 600};
    int line7[]={71, 20, 73, 60, 75, 50, 60, 60, -1, 700};
    int line8[]={91, 92, 93, 94, 95, 96};
    int ar1[]{10, 20, 30};
    int ar2[]{40};
    int ar3[]{50, 60};
    std::vector<std::vector<int>>vlines, arr2;
    std::vector<int>row;
    Array2DSize size, size2, sizeSA;
    Array2DPositions poss;
    int countFound;
    //
    sizeSA.Set(3, lengthes3);
    //arr2=new int*[3];
    for(int i=1; i<=3; i++){
        //arr2[i-1]=NULL;
        row.clear();
        Lcur=sizeSA.GetLength(i);
        if(i==1){
           for(int j=1; j<=Lcur; j++){
               row.push_back(ar1[j-1]);
           }
        }else if(i==2){
           for(int j=1; j<=Lcur; j++){
               row.push_back(ar2[j-1]);
           }
        }else if(i==3){
           for(int j=1; j<=Lcur; j++){
               row.push_back(ar3[j-1]);
           }
        }
        arr2.push_back(row);
    }
    ///Array1DAssign(arr2[1-1], 0, ar1, 3);
    //Array1DAssign(arr2[2-1], 0, ar2, 1);
    //Array1DAssign(arr2[3-1], 0, ar3, 2);
    Q2=sizeSA.GetQExtRows();
    //
    size.Set(Q1, lengthes1 );
    //plines=new int*[Q1];
    //for(int i=1; i<=Q1; i++){
    //    Lcur=size.GetLength(i);
    //    plines[i-1]=new int[Lcur];
    //}
    for(int i=1; i<=Q1; i++){
        row.clear();
        Lcur=size.GetLength(i);
        switch(i){
            case 1:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line1[j-1];
                    row.push_back(line1[j-1]);
                }
                vlines.push_back(row);
            break;
            case 2:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line2[j-1];
                    row.push_back(line2[j-1]);
                }
                vlines.push_back(row);
            break;
            case 3:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line3[j-1];
                    row.push_back(line3[j-1]);
                }
                vlines.push_back(row);
            break;
            case 4:
            for(int j=1; j<=Lcur; j++){
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line4[j-1];
                    row.push_back(line4[j-1]);
                }
                vlines.push_back(row);
            }
            break;
            case 5:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line5[j-1];
                    row.push_back(line5[j-1]);
                }
                vlines.push_back(row);
            break;
            case 6:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line6[j-1];
                    row.push_back(line6[j-1]);
                }
                vlines.push_back(row);
            break;
            case 7:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line7[j-1];
                    row.push_back(line7[j-1]);
                }
                vlines.push_back(row);
            break;
            case 8:
                for(int j=1; j<=Lcur; j++){
                    //plines[i-1][j-1]=line8[j-1];
                    row.push_back(line8[j-1]);
                }
                vlines.push_back(row);
            break;
        }
    }
    //
    std::cout<<"First array is:"<<std::endl;
    //
    Q=size.GetQExtRows();
    Array2DShowConsole(vlines);
    std::cout<<std::endl;
    //
    std::cout<<"Resize:"<<std::endl;
    //
    Q=9;
    size2.Set(Q, lengthes2);
    Array2DSetSize(vlines, size2);
    //
    size.Assign(size2);
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(vlines);
    std::cout<<std::endl;
    //
    //
    std::cout<<"vals[4, 4]="<<vlines[4-1][4-1]<<std::endl;
    std::cout<<"vals[3, 5]="<<vlines[3-1][5-1]<<std::endl;
    std::cout<<"Swap vals (4, 4) -> (3, 5):"<<std::endl;
    //
    Array2DSwapVals(vlines, 4, 4, 3, 5);
    //
    Q=size.GetQExtRows();
    std::cout<<"Now array is:"<<std::endl;
    Array2DShowConsole(vlines);
    //
    //
    extRowN=3;
    ineRowN=4;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    //
    b=Array2DArr2DIsAtPos(vlines, arr2, extRowN, ineRowN, true);//, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    //
    Array2DShowConsole(vlines, "; ", &sizeSA, extRowN, ineRowN);
    //
    extRowN=1;
    ineRowN=2;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;

    b=Array2DArr2DIsAtPos(vlines, arr2, extRowN, ineRowN, false, NULL);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    Array2DShowConsole(vlines,"; ", &sizeSA, extRowN, ineRowN, true);
    std::cout<<std::endl;
    //

    //Array2DPositions Array2DSeekSubArr2D_v1(T**where, const Array2DSize&sizeWhere, T**what, const Array2DSize&sizeWhat, bool TransposedAndRFeversedExtRowsSucc=false, TValsShowHide*vsh=NULL)
    //poss=Array2DSeekSubArr2D_v1(plines, size, arr2, sizeSA, true, &vsh);
    poss=Array2DSeekSubArr2D_v1(vlines, arr2, false);
    countFound=poss.GetQuantity();
    if(countFound==0){
        std::cout<<"Not found"<<std::endl;
    }else{
        std::cout<<"Found: "<<countFound<<" found:"<<std::endl;
        for(int i=1; i<=countFound; i++){
            std::cout<<i<<") "<<" ExtRown="<<poss.GetExtRowN(i)<<" InePosN="<<poss.GetIneRowN(i)<<std::endl;
        }
    }
    //
    //--------------------------------------------------------------
    std::cout<<"---------------------------------------------"<<std::endl;
    std::cout<<"Transpose:"<<std::endl;
    Q=9;
    size.Set(Q, lengthes2);
    Array2DTranspose(vlines);
    //
    std::cout<<"Now array is:"<<std::endl;
    //
    Array2DShowConsole(vlines);
    std::cout<<"---------------------------------------------"<<std::endl;
    //----------------------------------------------------------------
    //std::cout<<"vals[4, 4]="<<plines[4-1][4-1]<<std::endl;
    //std::cout<<"vals[5, 3]="<<plines[5-1][3-1]<<std::endl;
    //std::cout<<"Swap vals (4, 4) -> (5, 3):"<<std::endl;
    //Array2DSwapVals(plines, size, 4, 4, 5, 3);
    //Q=size.GetQExtRows();
    //Array2DShowConsole(plines, size);
    //
    extRowN=4;
    ineRowN=3;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(vlines, arr2, extRowN, ineRowN, true);//, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    //for(extRowN2=1; extRowN2<=Q2; extRowN2++){
    //    Lcur2=size2.GetLength(extRowN2);
    //    for(ineRowN2=1; ineRowN2<=Lcur2; ineRowN2++){
    //        extRowN1=extRowN+ineRowN2-1;
    //        Lcur1= size.GetLength(extRowN1);
    //        ineRowN1=ineRowN+extRowN2-1;
    //        std::cout<<" extRowN1="<<extRowN1<<" ineRowN1="<<ineRowN1<<" extRowN2="<<extRowN2<<" ineRowN2="<<ineRowN2<<std::endl;
    //        if(ineRowN1<=Lcur1 && extRowN1<=Q1){
    //            std::cout<<"val["<<extRowN1<<"]["<<ineRowN1<<"]="<<vlines[extRowN1-1][ineRowN1-1]<<std::endl;
    //        }else{
    //            std::cout<<"No such member"<<std::endl;
    //        }
    //    }
    //    std::cout<<std::endl;
    //}
    //std::cout<<std::endl;
    Array2DShowConsole(vlines, "; ", &sizeSA, extRowN, ineRowN, true);
    //
    extRowN=2;
    ineRowN=1;
    std::cout<<"Search or sub-array:"<<std::endl;
    Array2DShowConsole(arr2);
    std::cout<<std::endl;
    std::cout<<" at pos: extRowN= "<<extRowN<<" ineRowN= "<<ineRowN<<" : "<<std::endl;
    b=Array2DArr2DIsAtPos(vlines,  arr2,  extRowN, ineRowN, true);//, &vsh);
    std::cout<<"Result: "<<std::endl;
    if(b){
        std::cout<<"yes"<<std::endl;
    }else{
         std::cout<<"no"<<std::endl;
    }
    std::cout<<std::endl;
    std::cout<<"Now let us see what is found at the pos: ExtRowN="<<extRowN<<" InePosN="<<ineRowN<<std::endl;
    Array2DShowConsole(vlines, "; ", &sizeSA, extRowN, ineRowN, true);
    std::cout<<std::endl;
    //

    //Array2DPositions Array2DSeekSubArr2D_v1(T**where, const Array2DSize&sizeWhere, T**what, const Array2DSize&sizeWhat, bool TransposedAndRFeversedExtRowsSucc=false, TValsShowHide*vsh=NULL)
    //poss=Array2DSeekSubArr2D_v1(plines, size, arr2, sizeSA, true, &vsh);
    poss=Array2DSeekSubArr2D_v1(vlines, arr2, true);
    countFound=poss.GetQuantity();
    if(countFound==0){
        std::cout<<"Not found"<<std::endl;
    }else{
        std::cout<<"Found: "<<countFound<<" found:"<<std::endl;
        for(int i=1; i<=countFound; i++){
            std::cout<<i<<") "<<" ExtRown="<<poss.GetExtRowN(i)<<" InePosN="<<poss.GetIneRowN(i)<<std::endl;
        }
    }
    //
    //---------------------------
    //if(DefaultParam!=NULL){
    //    delete DefaultParam;
    //}
    //Q=size.GetQExtRows();
    //for(int i=1; i<=Q; i++){
    //    delete[]plines[i-1];
    //}
    //delete[]plines;
    //
    //Q2=sizeSA.GetQExtRows();
    //for(int i=1; i<=Q2; i++){
    //    delete[]arr2[i-1];
    //}
    //delete[]arr2;
    //
    std::cout<<std::endl<<"TestVec2DResizeAndTransposeV2AndSeek finishes working"<<std::endl<<std::endl;
}//TestVec2DResizeAndTransposeV2AndSeek()

void TestKynemParams(){
    QString str;
    int DoFs[]={0,1,1,0,0,0};
    //int DoFs[]={1,1,0,0,0,0};
    double val;
    std::cout<<"TestKynemParams starts working"<<std::endl;
    //KynematicParams_vb kyn(NULL);//gut
    //KynematicParams_vb kyn();//so S ne int ze kyn s'member o'KynematicParams_vb
    KynematicParams_vb kyn;//gut
    //kyn.Set(1,1,0,0,0,0, 2,1);
    val=111;
    std::cout<<"x[1]="<<val<<std::endl;
    kyn.set_x(val);
    val=kyn.get_x(1);
    std::cout<<"x[1]="<<val<<std::endl;
    val=121;
    std::cout<<"vx[1]="<<val<<std::endl;
    kyn.set_vx(val);
    val=kyn.get_vx();
    std::cout<<"vx[1]="<<val<<std::endl;
    val=131;
    std::cout<<"ax[1]="<<val<<std::endl;
    kyn.set_ax(val);
    val=kyn.get_ax();
    std::cout<<"ax[1]="<<val<<std::endl;
    //
    std::cout<<"Kynematic params: after Vals of all derivs of X DoF of 1st point is given (ma sha nur 0th deriv)"<<std::endl;
    kyn.ShowConsole();
    //
    std::cout<<"Kynematic params: DoFs are given: x - no (but was), y - yes (and was), z - yes (but was not)"<<std::endl;
    std::cout<<"Kynematic params: "<<std::endl;
    kyn.SetParams(DoFs, 2);
    std::cout<<"Kynematic params: "<<std::endl;
    kyn.ShowConsole();
    //
    val=121;
    std::cout<<"y[1]="<<val<<std::endl;
    kyn.set_y(val);
    val=kyn.get_y(1);
    std::cout<<"y[1]="<<val<<std::endl;
    val=151;
    std::cout<<"vy[1]="<<val<<std::endl;
    kyn.set_vy(val);
    val=kyn.get_vy();
    std::cout<<"vy[1]="<<val<<std::endl;
    val=181;
    std::cout<<"ay[1]="<<val<<std::endl;
    kyn.set_ay(val);
    val=kyn.get_ay();
    std::cout<<"ay[1]="<<val<<std::endl;
    std::cout<<"Kynematic params: "<<std::endl;
    kyn.ShowConsole();
    //
    val=131;
    std::cout<<"z[1]="<<val<<std::endl;
    kyn.set_z(val);
    val=kyn.get_z(1);
    std::cout<<"z[1]="<<val<<std::endl;
    val=161;
    std::cout<<"vz[1]="<<val<<std::endl;
    kyn.set_vz(val);
    val=kyn.get_vz();
    std::cout<<"vz[1]="<<val<<std::endl;
    val=191;
    std::cout<<"az[1]="<<val<<std::endl;
    kyn.set_az(val);
    val=kyn.get_az();
    std::cout<<"az[1]="<<val<<std::endl;
    std::cout<<"Kynematic params: "<<std::endl;
    kyn.ShowConsole();
    //
    std::vector<double>row;
    row=kyn.GetPointN(1);
    std::cout<<"Point 1:"<<std::endl;
    Array1DShowConsole(row);
    row=kyn.Get_all_ax();
    std::cout<<"all ax:"<<std::endl;
    Array1DShowConsole(row);
    std::cout<<"or all ax:"<<std::endl;
    str=kyn.get_all_x_as_String();
    std::cout<<"or all ax:"<<std::endl;
    std::cout<<str.toStdString()<<std::endl;
    //
    std::cout<<"Point 1:"<<std::endl;
    Array1DShowConsole(row);
    row=kyn.Get_all_ay();
    std::cout<<"all ay:"<<std::endl;
    Array1DShowConsole(row);
    std::cout<<"or all ay:"<<std::endl;
    str=kyn.get_all_ay_as_String();
    std::cout<<str.toStdString()<<std::endl;
    //
    std::cout<<"Kynematic params: (excluded X, added y and z, no more else):"<<std::endl;
    kyn.ShowConsole();
    std::cout<<"Adding DoF FiX"<<std::endl;
    kyn.AddDoFFiX();
    kyn.set_fix(122);
    kyn.set_wx(152);;
    kyn.set_ex(162);
    std::cout<<"Kynematic params: "<<std::endl;
    kyn.ShowConsole();
    std::cout<<"Excluding DoF Y"<<std::endl;
    kyn.ExcludeDoFY();
    std::cout<<"Kynematic params: "<<std::endl;
    kyn.ShowConsole();
    //
    KynematicCharacteristics1 kynChars1;
    kynChars1.Set(1,0,1,1,0,0,2,1);
    KynematicParams_vb kyn1;
    kyn1=kyn.GetSubStr(1,&kynChars1);
    std::cout<<"Kynematic params of deriv -  with X, and No Y:"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"TestKynemParams finishes working"<<std::endl;
    double point1[]={131, 231, 331, 431, 531, 631, 731, 831, 931},
           point2[]={132, 232, 332, 432, 532, 632, 732, 832, 932},
           point3[]={133, 233, 333, 433, 533, 633, 733, 833, 933},
           point4[]={134, 234, 334, 434, 534, 634, 734, 834, 934};
    std::cout<<"Trying to add point:"<<std::endl;
    kyn1.AddPoint(point1);
    std::cout<<"Kynematic params af adding point:"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"Trying to ins point 2:"<<std::endl;
    kyn1.InsPoint(2, point2);
    std::cout<<"Kynematic params af ins point to N2:"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"Trying to add point:"<<std::endl;
    kyn1.AddPoint(point3);
    std::cout<<"Kynematic params af adding point:"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"Trying to ins point to 1:"<<std::endl;
    kyn1.InsPoint(1, point4);
    std::cout<<"Kynematic params af ins point to 1:"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"Trying to del point 4 (ne last):"<<std::endl;
    kyn1.DelPoint(4);
    std::cout<<"Kynematic params af del  point 4 (ne last):"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"Trying to del point 4 (last):"<<std::endl;
    kyn1.DelPoint(4);
    std::cout<<"Kynematic params af del  point 4  last):"<<std::endl;
    kyn1.ShowConsole();
    std::cout<<"Trying to del point 1:"<<std::endl;
    kyn1.DelPoint(1);
    std::cout<<"Kynematic params af del  point 1:"<<std::endl;
    kyn1.ShowConsole();
}

void TestMath(){
    PolyEq eq;
    double roots4[]={1, 2, 3, 4};
    std::string equation, solution;
    std::vector<double>vroots;
    for(int i=1; i<=4; i++){
        vroots.push_back(roots4[i-1]);
    }
    eq.StartGenerator(vroots);
    equation=eq.EquationToStdString();
    solution=eq.SolutionToToStdString();
    printf("Equation: %s\n",equation.c_str());
    printf("Solution: %s\n",solution.c_str());
    std::cout<<"Equation: "<<equation<<std::endl;
    std::cout<<"Solution: "<<solution<<std::endl;

}
void TestMiscel(){
    QString s0="12345";
    QString ss=MySubString_L1(s0, 3);
    std::cout<<"was: "<<s0.toStdString()<<" 3th char is: "<<ss.toStdString()<<std::endl;
    QString qsarr[]={"Chapter One", "Chapter Two", "Chapter Three", "Chapter Four", "Chapter Five", "Chapter Six", "Chapter Seven", "Chapter Eight", "Chapter Nine"};

}

void testSomeArrayFns(){


}
