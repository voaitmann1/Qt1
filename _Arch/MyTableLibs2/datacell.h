#ifndef DATACELL_H
#define DATACELL_H

#include"mylib.h"

class TDBTableData{
public:
    QString FileFullName;
    QString DBNameInDBSys;
    QString DBTypeName;
    int DBTypeN;
    TDBTableData();
    QString ToString();
    std::vector<QString>ToStringArray();
    void SetFromString(QString str);
    void SetFromStringArray(std::vector<QString> arr, int FromN=1);
};

class TDBTableHeader{
public:
    QString TableNameInDB;
    TDBTableData*TableData;
    TDBTableHeader();
    ~TDBTableHeader();
    QString ToString();
    std::vector<QString>ToStringArray();
    void SetFromString(QString str);
    void SetFromStringArray(std::vector<QString> arr, int FromN=1);
    TDBTableData*GetTDBTableData();
    void SetDBTableData(const TDBTableData&data);
};

class TDBFieldData{
public:
    QString DataTypeName;
    int DataTypeN;
    int length;
    int DBFieldCharacteristics;
    bool isNecessary, isKeyField, isAutoIncrement, isCounter, isNotNull;
    TDBFieldData();
    QString ToString();
    std::vector<QString>ToStringArray();
    void SetFromString(QString str);
    void SetFromStringArray(std::vector<QString> arr, int FromN=1);
};

struct TConnectedDBItemsTableData{
    QString TableName;
    QString ContentFieldName;
    QString KeyFieldName;
    QString ToString();
    std::vector<QString>ToStringArray();
    void SetFromString(QString str);
    void SetFromStringArray(std::vector<QString> arr, int  FromN=1);
};

class TDBFieldHeader{
    TDBFieldData*DBFieldData;
    TConnectedDBItemsTableData*ConnectedDBItemsTableData;
    std::vector<QString>items;
    //
    TDBFieldHeader();
    ~TDBFieldHeader();
    QString ToString();
    std::vector<QString>ToStringArray();
    void SetFromString(QString str);
    void SetFromStringArray(std::vector<QString> arr, int  FromN=1);
    TDBFieldData*GetTDBFieldData();
    void SetDBFieldData(const TDBFieldData&data);
    TConnectedDBItemsTableData*GetConnectedDBItemsTableData();
    void SetConnectedDBItemsTableData(const TConnectedDBItemsTableData&data);
    std::vector<QString>GetItems();
    void SetItems(std::vector<QString>items);
};


class TDataCell{
    //
    public:
    //
    virtual void construct(int n=1)=0;
    virtual ~TDataCell()=0;
    //
            virtual int GetTypeN()=0;
            virtual int GetActiveN()=0;
            virtual void SetActiveN(int N)=0;
            virtual int GetLength() =0;
            virtual void SetLength(int L) =0;
            //
            virtual double GetDoubleVal() =0;
            virtual float GetFloatVal() =0;
            virtual int GetIntVal() =0;
            virtual bool GetBoolVal() =0;
            virtual  QStringToString() =0;
            //
            virtual double GetDoubleValN(int N) =0;
            virtual float GetFloatValN(int N) =0;
            virtual int GetIntValN(int N) =0;
            virtual bool GetBoolValN(int N) =0;
            virtual QString ToStringN(int N) =0;
            //
            virtual void SetByValDouble(double val) =0;
            virtual void SetByValFloat(float val) =0;
            virtual void SetByValInt(int val) =0;
            virtual void SetByValBool(bool val) =0;
            virtual void SetByValString(QString val) =0;
            //
            virtual void SetByValDoubleN(double val, int N) =0;
            virtual void SetByValFloatN(float val, int N) =0;
            virtual void SetByValIntN(int val, int N) =0;
            virtual void SetByValBoolN(bool val, int N) =0;
            virtual void SetByValStringN(QString val, int N) =0;
            //
            virtual void SetVal(double val) =0;
            virtual void SetVal(int val) =0;
            virtual void SetVal(bool val) =0;
            virtual void SetVal(QString val) =0;
            //
            virtual   void SetValN(double val, int N) =0;
            virtual   void SetValN(int val, int N) =0;
            virtual   void SetValN(bool val, int N) =0;
            virtual   void SetValN(QString val, int N) =0;
            //
            virtual   void SetByArrDouble(double* val, int Q) =0;
            virtual   void SetByArrFloat(float* val, int Q) =0;
            virtual   void SetByArrInt(int* val, int Q) =0;
            virtual   void SetByArrBool(bool* val, int Q) =0;
            virtual   void SetByArrString(QString* val, int Q) =0;
            //
            virtual   void SetByArr(double* val, int Q) =0;
            virtual   void SetByArr(int* val, int Q) =0;
            virtual   void SetByArr(bool* val, int Q) =0;
            virtual   void SetByArr(QString* val, int Q) =0;
            //
            virtual   void AddOrInsDoubleVal(double val, int N=0) =0;
            virtual   void AddOrInsFloatVal(float val, int N=0) =0;
            virtual   void AddOrInsIntVal(int val, int N=0) =0;
            virtual   void AddOrInsBoolVal(bool val, int N=0) =0;
            virtual   void AddOrInsStringVal(QString val, int N=0) =0;
            //
            //
            virtual void GetDoubleArr( double*&Arr,  int&QItems) =0;
            virtual void GetFloatArr( float*&Arr,  int&QItems) =0;
            virtual void GetIntArr( int*&Arr,  int&QItems) =0;
            virtual void GetBoolArr( bool*&Arr,  int&QItems) =0;
            virtual void ToStringArr( QString*&Arr,  int&QItems) =0;
            //
            //
            virtual void DelValN(int N) =0;
            //
            //
            virtual void SetName1(QString name) =0;
            virtual void SetName2(QString name) =0;
            virtual QString GetName1() =0;
            virtual QString GetName2() =0;
    //
    virtual void SetTableNameToDisplay(QString name);
    virtual void SetTableNameInDB(QString name);
    virtual void SetDBNameInDBSys(QString name);
    virtual void SetFullFileName(QString name);
    virtual void SetDBTableData(QString*data, int FullLength, int FromN);
    //
    virtual void SetColumnNameToDisplay(QString name);
    virtual void SetDBFieldName(QString name);
};

    class TCellDouble:TDataCell
    {
        double val;
        //
        public:
        TCellDouble();
        TCellDouble(double val);
        TCellDouble(float val);
        TCellDouble(int val);
        TCellDouble(bool val);
        TCellDouble(QString val);
        //
        TCellDouble(double* val, int Q) ;
        TCellDouble(float* val, int Q);
        TCellDouble(int* val, int Q);
        TCellDouble(bool* val, int Q);
        TCellDouble(QString* val, int Q);
        //
//        TCellDouble(TCellDouble&obj);
//        //
//        TCellDouble& operator =(TCellDouble&obj);
//        //
//        void Assign(TCellDouble&obj);

        //
        virtual int GetTypeN();
        virtual int GetActiveN();
        virtual void SetActiveN(int N);
        virtual int GetLength();
        virtual void SetLength(int L);
        //
        virtual double GetDoubleVal();
        virtual float GetFloatVal();
        virtual int GetIntVal();
        virtual bool GetBoolVal();
        virtual QString ToString();
        //
        virtual double GetDoubleValN(int N);
        virtual float GetFloatValN(int N);
        virtual int GetIntValN(int N);
        virtual bool GetBoolValN(int N);
        virtual QString ToStringN(int N);
        //
        virtual void SetByValDouble(double val);
        virtual void SetByValFloat(float val);
        virtual void SetByValInt(int val);
        virtual void SetByValBool(bool val);
        virtual void SetByValString(QString val);
        //
        virtual void SetByValDoubleN(double val, int N);
        virtual void SetByValFloatN(float val, int N);
        virtual void SetByValIntN(int val, int N);
        virtual void SetByValBoolN(bool val, int N);
        virtual void SetByValStringN(QString val, int N);
        //
        virtual void SetVal(double val);
        virtual void SetVal(int val);
        virtual void SetVal(bool val);
        virtual void SetVal(QString val);
        //
        virtual void SetValN(double val, int N);
        virtual void SetValN(int val, int N);
        virtual void SetValN(bool val, int N);
        virtual void SetValN(QString val, int N);
        //
        virtual void SetByArrDouble(double* val, int Q);
        virtual void SetByArrFloat(float*val, int Q);
        virtual void SetByArrInt(int* val, int Q);
        virtual void SetByArrBool(bool* val, int Q);
        virtual void SetByArrString(QString*val, int Q);
        //
        virtual void SetByArr(double* val, int Q);
        virtual void SetByArr(int* val, int Q);
        virtual void SetByArr(bool* val, int Q);
        virtual void SetByArr(QString* val, int Q);
        //
        virtual void AddOrInsDoubleVal(double val, int N);
        virtual void AddOrInsFloatVal(float val, int N);
        virtual void AddOrInsIntVal(int val, int N);
        virtual void AddOrInsBoolVal(bool val, int N);
        virtual void AddOrInsStringVal(QString val, int N);
        //
        virtual void DelValN(int N);
        //
        virtual void GetDoubleArr(double*&Arr,  int&QItems);
        virtual void GetFloatArr(float*&Arr, int&QItems);
        virtual void GetIntArr(int*&Arr, int&QItems);
        virtual void GetBoolArr(bool*&Arr, int&QItems);
        virtual void ToStringArr(QString*&Arr, int&QItems);
        //
        virtual void SetNameN(QString name, int N);
        virtual void SetName1(QString name);
        virtual void SetName2(QString name);
        //virtual void SetName3(QString name);
        virtual void SetNames(QString* Arr, int Q);
        virtual QString GetNameN(int N);
        virtual QString GetName1();
        virtual QString GetName2();
        //virtual QString GetName3();
        virtual void GetNames(QString*&Arr, int&QItems);
        virtual int GetLengthOfNamesList();
        //


    };//cl TCellDouble

#endif // DATACELL_H
