#include "mylib.h"

void writeln(TValsShowHide*w, /*const*/ char*pch){
    //QString *s=new QString(pch);
    QString s=pch;
    QString qs=QString(pch);
    if(w!=NULL){
        if(w->Show1Hide0!=0){
            if(w->ConsoleInterface)printf("%s\n",pch);
            if(w->f!=NULL)fprintf(w->f,"%s\n",pch);
            //if(w->TxtFld!=NULL)w->TxtFld->append(s);
            //if(w->TxtFld!=NULL)w->TxtFld->append(qs);
        }
    }
    //delete s;
}
void writeln(TValsShowHide*w, std::string s){
    const char*pch=s.c_str();
    QString qs=QString(pch);
    if(w!=NULL){
        if(w->Show1Hide0!=0){
            if(w->ConsoleInterface)printf("%s\n",pch);
            if(w->f!=NULL)fprintf(w->f,"%s\n",pch);
            //if(w->TxtFld!=NULL)w->TxtFld->append(s);
            //if(w->TxtFld!=NULL)w->TxtFld->append(qs);
        }
    }
}
void writeln(TValsShowHide*w, QString s){
   // const char*pch=(s.toStdString()).c_str();
    //std::string ss=s.toStdString();
    //char charr1[400], charr2[400];
    //ss=s.toStdString();
    ////charr1=s.toStdString().c_str();//incomp types
    ////charr2=ss.c_str();//incomp types
    //const char*pch1=ss.c_str();
    std::string ss=s.toStdString();
    const char*pch=ss.c_str();
    if(w!=NULL){
        if(w->Show1Hide0!=0){
            if(w->ConsoleInterface)printf("%s\n",pch);
            if(w->f!=NULL)fprintf(w->f,"%s\n",pch);
            //if(w->TxtFld!=NULL)w->TxtFld->append(s);
        }
    }
}

int BoolToInt(bool x){
    int y;
    bool b=BoolValByDefault;
    if(b){
        if(!x) y=0;
        else y=1;
    }else{
        if(x) y=1;
        else y=0;
    }
    return y;
}

int IntOfBool(bool x){return BoolToInt(x);}

bool IntToBool(int x){
    int y;
    bool b=BoolValByDefault;
    if(b){
        y=true;
        if(x==0) y=false;
    }else{
        y=false;
        if(x==1) y=true;
    }
    return y;
}

bool BoolOfInt(int x){return IntToBool(x);}

QString FloatToStr(float x){
    QString str;
    str.setNum(x);
    return str;
}
QString FloatToStr(double x){
    QString str;
    str.setNum(x);
    return str;
}
QString IntToStr(int x){
    QString str;
    str.setNum(x);
    return str;
}


void Calc_Array1DSubArray_byLs_MarkupNs_vFmls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lini, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
    int LownMax, Lreq=LreqGiven;
    if(whatFromN<0){
        whatFromN=Lini+whatFromN+1;
    }
    //DefaultValuesBefore
    if(QDefaultValuesBefore>0){
        preN1_=1;
        if(Lreq<=1 || Lreq>=QDefaultValuesBefore){
            preN2_=QDefaultValuesBefore;
        }else{
            preN2_=Lreq;
        }
    }else{
        preN1_=0;
        preN2_=0;
    }
    //Own values
    if(whatFromN<=Lini && (Lreq<=1 || (Lreq>=1 && Lreq>=QDefaultValuesBefore))) {
        ownN1_=whatFromN;
        ForOwnN1_=preN2_+ownN1_;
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
        if(Lreq<=1 || Lreq>=QDefaultValuesBefore+LownMax){//unlimited
            ownN2=Lini;
            ForOwnN2=ownN1_+LownMax-1;
        }else{//limited
            ForOwnN2=Lreq;
            ownN2=ownN1_+(ForOwnN2-ForOwnN1_)-1;
        }
    }else{
        LownMax=0;
    }
    //Lreq
    if(Lreq<=0){
        Lreq=QDefaultValuesBefore+LownMax;//LownMax==0 if whatFromN>Lini
        LreqCalcd=Lreq;
    }
    //post
    if(ForOwnN2<Lreq){
        postN1=ForOwnN2+1;
        postN2_=Lreq;
    }else{
        postN1=0;
        postN2_=0;
    }
}
int CalcLreq_Array1DSubArray_byLs_MarkupNs_vFmls(int Lini, int whatFromN, int QDefaultValuesBefore, int LreqGiven){
    int LreqCalcd;
    int preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_;
    Calc_Array1DSubArray_byLs_MarkupNs_v3(LreqCalcd, preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lini, whatFromN, QDefaultValuesBefore, LreqGiven);
    return LreqCalcd;
}

void Calc_Array1DSubArray_byLs_MarkupNs_vCycls(int&LreqCalcd, int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lold, int LreqGiven, int whatFromN, int QDefaultValuesBefore){
    bool contin;
    int whereCurN, whatCurN, whereQ, whatQ;
    int Lmin, LownFact;
    int Lreq=LreqGiven;
    bool contin;
    if(Lreq<1){
        //pre
        if(QDefaultValuesBefore>0){
            preN1_=1;
            preN2_=QDefaultValuesBefore;//ob Ns s'nat'l, so Nlast=Q/L
        }else{
            preN1_=0;
            preN2_=0;
        }
        whereCurN=preN2_;
        //own
        if(whatFromN<=Lold){
            ownN1_=whatFromN;
            LownMax=Lold-whatFromN+1;
            ownN2=LownMax;//ob Ns s'nat'l, so Nlast=Q/L
            ForOwnN1_=whereCurN+1;
            ForOwnN2=Lold;
            LownFact=ownN2-ownN1_+1;
        }else{
            ownN1_=0;
            ownN2=0;
            ForOwnN1_==0;
            ForOwnN2=0;
            LownFact=0;
        }
        //post
        postN1=0;
        postN2_=0;
        //Lreq
        LreqCalcd=QDefaultValuesBefore+LownFact;
    }else{//Lreq fixed, known prerviously = Lreq s'ved ef
        //pre
        whereCurN=0;
        whatCurN=0;
        whereQ=Lreq;
        whatQ=Lold;
        contin=(whereCurN<whereQ && whatCurN<whatQ);
        //pre
        whereQ=Lreq;
        whatQ=QDefaultValuesBefore;
        contin=(whereCurN<whereQ && whatCurN<whatQ);
        if(contin){
            preN1_=whereCurN+1;
        }else{
           preN1_=0;
        }
        preN2_=preN1_;
        while(contin){
            whereCurN++;
            whatCurN++;
            contin=(whereCurN<whereQ && whatCurN<whatQ);
        }
        preN2_=whereCurN;
        //own
        whatCurN=0;
        whatQ=Lold;//whereQ=Lreq;remains
        contin=(whereCurN<whereQ && whatCurN<whatQ);
        if(contin){
           ownN1_=1;
        }else{
           ownN1_=0;
           ownN2=0;
        }
        ownN2=ownN1_;
        while(contin){
            whereCurN++;
            whatCurN++;
            contin=(whereCurN<whereQ && whatCurN<whatQ);
        }
        ownN2=whatCurN;
        if(ownN1_==0){
            LownFact=0;
        }else{
            LownFact=ownN2-ownN1_+1;
        }
        //own global
        if(LownFact==0){
            ForOwnN1_=0;
            ForOwnN2=0;
        }else{
            ForOwnN1_=preN2_+1;
            ForOwnN2=ForOwnN2+LownFact-1;
        }
        //post
        if(whereCurN<Lreqe){
            postN1=whereCurN+1;
            postN2_=Lreq;
        }else{
            postN1=0;
            postN2_=0;
        }
        //Lreq ns'mut'd
        LreqCalcd=Lreq;
    }
}

int CalcLreq_Array1DSubArray_byLs_MarkupNs_vCycls(int&preN1_, int&preN2_, int&ownN1_, int&ownN2, int&ForOwnN1_, int&ForOwnN2, int&postN1, int&postN2_, int Lold, int LreqGiven, int FromN, int QEdgeDefaultValues){
    int LrerqCalcd;//, LreqGiven;
    //LreqGiven=Lnew;
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0;
    Calc_Array1DSubArray_byLs_MarkupNs_vCycls(LrerqCalcd, preN1_,preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lnew, FromN, QEdgeDefaultValues);
    return LrerqCalcd;
}


QString MySubString_byLs_Formatting_PreMark(QString Sini, int Lreq=0, int FromN=1, int QDefaultBefore=0, QString Default=" "){
    QString R="", Scur;
    int Lold=Sini.length();
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lnew=0;
    Calc_Array1DSubArray_byLs_MarkupNs(preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lold, Lnew, FromN, QDefaultBefore);
    if(preN2_>0){
        for(int i=preN1_; i<=preN2_; i++){
            R=R+Default;
       }
    }
    if(ownN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            Scur=MySubString_L1(Sini, i);
            R=R+Scur;
       }
    }
    if(postN2_>0){
        for(int i=postN1; i<=postN2_; i++){
             R=R+Default;
        }
    }
    return R;
    //std::string ss, ss1;
    //ss1=ss.substr(ss.begin()+1,)
}



std::vector<double>NumbersSubRowSafe(std::vector<double> x,int Lreq=0, int FromN=1, int QDefaultBefore=0, double DefaultVal=0){
    std::vector<double> R;
    double CurVal;
    int Lold=x.size();
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lnew=0;
    Calc_Array1DSubArray_byLs_MarkupNs(preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lreq, Lnew, FromN, QDefaultBefore);
    if(preN2_>0){
        for(int i=preN1_; i<=preN2_; i++){
            R.push_back(DefaultVal);
       }
    }
    if(ownN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurVal=x[i-1];
            R.push_back(CurVal);
       }
    }
    if(postN2_>0){
        for(int i=postN1; i<=postN2_; i++){
              R.push_back(DefaultVal);
        }
    }
    return R;
}

std::vector<int>NumbersSubRowSafe(std::vector<int> x,int Lreq=0, int FromN=1, int QDefaultBefore=0, int DefaultVal=0){
    std::vector<int> R;
    int  CurVal;
    int Lold=x.size();
    int preN1_=0, preN2_=0, ownN1_=0, ownN2=0, ForOwnN1_=0, ForOwnN2=0, postN1=0, postN2_=0, Lnew=0;
    Calc_Array1DSubArray_byLs_MarkupNs(preN1_, preN2_, ownN1_, ownN2, ForOwnN1_, ForOwnN2, postN1, postN2_, Lreq, Lnew, FromN, QDefaultBefore);
    if(preN2_>0){
        for(int i=preN1_; i<=preN2_; i++){
            R.push_back(DefaultVal);
       }
    }
    if(ownN1_>0){
        for(int i=ownN1_; i<=ownN2; i++){
            CurVal=x[i-1];
            R.push_back(CurVal);
       }
    }
    if(postN2_>0){
        for(int i=postN1; i<=postN2_; i++){
              R.push_back(DefaultVal);
        }
    }
    return R;
}


QString MySubString_byNs(QString where, int N1, int N2){
    int L=where.length();
    int ownN1, ownN2, ForOwnN1, ForOwnN2, PreN1, PreN2, PostN1, PostN2;
    QString sr="", s1;
    std::vector<QString>iniS, newS;
    for(int i=1; i<=L; i++){
        s1=MySubString_L1(where, N1);
        iniS.push_back(s1);
    }
    if(N1<0)N1=L+N1+1;
    if(N2<0)N2=L+N2+1;
    if(N1>=1 && N1<=L && N2>=1 && N2<=L){

    }
    return sr;
}

//QString MySubString_byLs(QString where, int N1, int L);
QString MySubString_byLs_Formatting(QString where, int N1, int L, QString defaultVal){}
QString MySubString_L1(QString where, int N1){ return where.mid(N1-1);}


bool IsTrueWord(QString word){
    bool b=false;
    int L=word.length();
    if(L==1){
         if(word.mid(1-1, 1)=="1"){
             b=true;
         }
         else if(word.mid(1-1, 1)=="+"){
             b=true;
         }
    }
    if(L==3){
         if(
                 (word.mid(1-1, 1)=="y" || word.mid(1-1, 1)=="Y")
                 &&
                 (word.mid(2-1, 1)=="e" || word.mid(2-1, 1)=="E")
                 &&
                 (word.mid(3-1, 1)=="s" || word.mid(3-1, 1)=="S")
         ){
             b=true;
         }
    }
    if(L==4){
         if(
                 (word.mid(1-1, 1)=="t" || word.mid(1-1, 1)=="T")
                 &&
                 (word.mid(2-1, 1)=="r" || word.mid(2-1, 1)=="R")
                 &&
                 (word.mid(3-1, 1)=="u" || word.mid(3-1, 1)=="U")
                 &&
                 (word.mid(4-1, 1)=="e" || word.mid(4-1, 1)=="E")
         ){
             b=true;
         }
    }
    return b;
}
bool IsTrueWord(char word[]){
    bool b=false;
    int L=strlen(word);
    if(L==1){
         if(word[1-1]=='1'){
             b=true;
         }
         else if(word[1-1]=='+'){
             b=true;
         }
    }
    if(L==3){
         if(
                 (word[1-1]=='y' || word[1-1]=='Y')
                 &&
                 (word[2-1]=='e' || word[2-1]=='E')
                 &&
                 (word[3-1]=='s' || word[3-1]=='S')
         ){
             b=true;
         }
    }
    if(L==4){
         if(
                 (word[1-1]=='t' || word[1-1]=='T')
                 &&
                 (word[2-1]=='r' || word[2-1]=='"')
                 &&
                 (word[3-1]=='u' || word[3-1]=='U')
                 &&
                 (word[4-1]=='e' || word[4-1]=='E')
         ){
             b=true;
         }
    }
    return b;
}
bool IsFalseWord(QString word){
    bool b=false;
    int L=word.length();
    if(L==1){
         if(word.mid(1-1, 1)=="0"){
             b=true;
         }
         else if(word.mid(1-1, 1)=="-"){
             b=true;
         }
    }
    if(L==2){
         if(
                 (word.mid(1-1, 1)=="n" || word.mid(1-1, 1)=="N")
                 &&
                 (word.mid(1-1, 1)=="o" || word.mid(1-1, 1)=="O")
         ){
             b=true;
         }
    }
    if(L==5){
         if(
                 (word.mid(1-1, 1)=="f" || word.mid(1-1, 1)=="F")
                 &&
                 (word.mid(1-1, 1)=="a" || word.mid(1-1, 1)=="A")
                 &&
                 (word.mid(1-1, 1)=="l" || word.mid(1-1, 1)=="L")
                 &&
                 (word.mid(1-1, 1)=="s" || word.mid(1-1, 1)=="S")
                 &&
                 (word.mid(1-1, 1)=="e" || word.mid(1-1, 1)=="E")
         ){
             b=true;
         }
    }
    return b;
}

bool IsFalseWord(char word[]){
    bool b=false;
    int L=strlen(word);
    if(L==1){
         if(word[1-1]=='0'){
             b=true;
         }
         else if(word[1-1]=='-'){
             b=true;
         }
    }
    if(L==2){
         if(
                 (word[1-1]=='n' || word[1-1]=='N')
                 &&
                 (word[2-1]=='o' || word[2-1]=='O')
         ){
             b=true;
         }
    }
    if(L==5){
         if(
                 (word[1-1]=='f' || word[1-1]=='F')
                 &&
                 (word[2-1]=='a' || word[2-1]=='A')
                 &&
                 (word[3-1]=='l' || word[3-1]=='L')
                 &&
                 (word[4-1]=='s' || word[4-1]=='S')
                 &&
                 (word[5-1]=='e' || word[5-1]=='E')
         ){
             b=true;
         }
    }
    return b;
}

std::vector<int>GetListOfNsByRange(int N1, int N2, int L){
    std::vector<int>Ns;
    int N2min;
    if(N1==0)N1=L;
    if(N2==0) N2=N1;
    if(N1<0)N1=L+N1+1;
    if(N2<0) N2=L+N2+1;
    if(L==0) L=N2;
    if(N2<=L)N2min=N2;
    else N2min=L;
    //
    if(N2>0){
       if(N1<0){
           for(int i=1; i<=-N1; i++){
               Ns.push_back(0);
           }
       }
       if(N2>=N1){
           for(int i=N1; i<=N2min; i++){
               Ns.push_back(i);
           }
           for(int i=N2min+1; i<=L; i++){
                Ns.push_back(0);
           }
       }else{
           for(int i=N1; i>=N2; i--){
               Ns.push_back(i);
           }
       }
    }
    return Ns;
}

TValsShowHide::TValsShowHide(){
    DisableWriting();
    this->ConsoleInterface=true;
    this->f=NULL;
}
TValsShowHide::~TValsShowHide(){
    //if(this->f!=NULL)delete this->f;//no need: V ne fy new oper
}
void TValsShowHide::Assign(const TValsShowHide&obj){
    this->ConsoleInterface=obj.ConsoleInterface;
    this->Show1Hide0=obj.Show1Hide0;
    this->f=obj.f;
    //
}
//void TValsShowHide::Assign(const TValsShowHide&obj){
void TValsShowHide::SetShow1Hide0(int Show1Hide0){
    this->Show1Hide0=Show1Hide0;
}
void TValsShowHide::EnableWriting(){
    this->Show1Hide0=1;
}
void TValsShowHide::DisableWriting(){
    this->Show1Hide0=0;
}
