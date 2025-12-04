#include <QCoreApplication>
#include<iostream>
#include<windows.h>
using namespace std;


int CharCodeNegativeToPositive(int negCode){
    int posCode=255+1;
    for(int i=-1; i>=negCode; i--){
        posCode--;
    }
    return posCode;
}
int CharCodePositiveToNegative(int posCode){
    int negCode=-1+1;
    for(int i=255; i>=posCode; i--){
        negCode--;
    }
    return negCode;
}
void Lab4();
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    //
    Lab4();
    //
    return a.exec();
}

void Lab4(){


    //setlocale(LC_ALL, "Ukrainian");//works, ukr g spec and i are incorrect
    //setlocale(LC_ALL, "Russian");//works, ukr g spec and i are incorrect
    //setlocale(LC_ALL, "ALL");//so ne works
    //setlocale(LC_ALL, "1251");//so ne works
    setlocale(LC_ALL, ".1251");//works, ukr g spec and i are incorrect // https://forum.vingrad.ru/topic-299410.html
    //
    //SetConsoleCP(1251);//so ne works
    //SetConsoleOutputCP(1251);//so ne works //advice ab https://qna.habr.com/q/951599
    //SetConsoleOutputCP(CP_UTF8);//so ne works //advice ab https://ru.stackoverflow.com/questions/892493/%D0%9A%D0%B8%D1%80%D0%B8%D0%BB%D0%BB%D0%B8%D1%86%D0%B0-%D0%B2-clion
    //
    std::cout<<"Hello, world!"<<std::endl;
    std::cout<<"Привет, мир!"<<std::endl;
    std::cout<<"ґҐєЄїЇіІ - це  є українська мова!"<<std::endl;

    //
    char EnLowerCase[60]="qwertyuiop[]asdfghjkl;zxcvbnm,.`1234567890-='\0";//slash deleted
    char EnUpperCase[60]="QWERTYUIOP{}ASDFGHJKL:||ZXCVBNM<>?\0";//"" deleted
    //char RuLowerCase[60]="йцукенгшщзхъфывапролджэячсмитьбю.ё1234567890-=\0";// ", \\ deleted
    //char RuUpperCase[60]="ЙЦУКЕНГШЩЗХЪФЫВАПРОЛДЖЭ//ЯЧСМИТЬБЮ,Ё!№;%:?*()_+\0"; //", \\ deleted
    //char UaLowerCase[60]="йцукенгшщзхїфівапролджєґячсмитьбю.ё1234567890-=\0";// \\ deleted
    //char UaUpperCase[60]="ЙЦУКЕНГШЩЗХЇФІВАПРОЛДЖЄҐЯЧСМИТЬБЮ,Ё!№;%:?()_+\0"; // // and " deleted
    //
    cout<<"EnLowerCase="<<EnLowerCase<<endl;//slash deleted
    cout<<"EnUpperCase="<<EnUpperCase<<endl;;//"" deleted
    //cout<<"RuLowerCase="<<RuLowerCase<<endl;;//"deleted
    //cout<<"RuUpperCase="<<RuUpperCase<<endl;;
    //cout<<"UaLowerCase="<<UaLowerCase<<endl;;//?????
    //cout<<"UaUpperCase="<<UaUpperCase<<endl;; //"deleted
    //
    // 1 - 2 ways: 2  string, 3 - string.h or string,  consider separating signs
    // 1 - 34 // lite
    // 1 -  20 - array words
    // 1 - 22 -  count cases, 41 - change cases, , 43 - change tags, 44 (count in) 7 - in general ukr leters//sngl array
    // 1 - 31, 37 two arrays
    // 1 - 38 - 2D matrix
    // 2 - 48, 44, 40, 35, 34, 26, 11
    // 3 - 29 (mouses->mice xpt mposesports), 43, 33, 34, 124 ukr
    //
    //ASCI table-----------------------
    char c;
    int n;
    /*
    for(int i=0; i<=255; i++){
       if(i!=0 && i<10)cout<<"00";
       else if(i<100)cout<<"0";
       cout<<i<<" "<<char(i)<<" ";
       if(i>=127){
           cout<<" "<<(int)char(i)<<" ";
       }
       if(i%10==0 || i>=127){
           cout<<endl;
       }
    }
    cout<<endl;
    */
    //--------------------------------
    /*for(int i=-128; i<=-1; i++){
      n=CharCodeNegativeToPositive(i);
      cout<<i<<" "<<char(i)<<" => "<<n<<" "<<char(n)<<endl;
    }
    for(int i=128; i<=255; i++){
      n=CharCodePositiveToNegative(i);
      cout<<i<<" "<<char(i)<<" => "<<n<<" "<<char(n)<<endl;
    }*/

    //cout<<"Vrn8"<<endl;
    //


    char decDigits_chrArr_fxL[14]="1234567890\0";
    char lat_vowels_LC_chrArr_fxL[30]="aeiouy\0";
    char lat_vowels_UC_chrArr_fxL[30]="AEIOUY\0";
    char rus_vowels_LC_chrArr_fxL[30]="аеёоуыэюя\0";
    char rus_vowels_UC_chrArr_fxL[30]="АЕЁОУЫЭЯЮ\0";
    char ukr_vowels_LC_chrArr_fxL[30]="аєеіїоуюя\0";
    char ukr_vowels_UC_chrArr_fxL[30]="АЄЕІЇОУЮЯ\0";
    char lat_consonants_LC_chrArr_fxL[30]="bcdfghjklmnpqrstvwxz\0";
    char lat_consonants_UC_chrArr_fxL[30]="BCDFGHJKLMNPQRSTVWXZ\0";
    /*char rus_consonants_LC_chrArr_fxL[30]="бвгджзйклмнпрстфхцчшщ\0";
    char rus_consonants_UC_chrArr_fxL[30]="БВГДЖЗЙКЛМНПРСТФХЦЧШЩ\0";
    char ukr_consonants_LC_chrArr_fxL[30]="бвгґджзклмнпрстфхцчшщ\0";
    char ukr_consonants_UC_chrArr_fxL[30]="БВГҐДЖЗКЛМНПРСТФХЦЧШЩ\0";*/
    char rus_LettersSigns_LC_chrArr_fxL[10]="ьъ\0";
    char rus_LettersSigns_UC_chrArr_fxL[10]="ЬЪ\0";
    char ukr_LettersSigns_LC_chrArr_fxL[10]="ь\0";
    char ukr_LettersSigns_UC_chrArr_fxL[10]="Ь\0";
    char lat_letters_LC_chrArr_fxL[40]="abcdefghijklmnopqrstuvwxyz\0";
    char lat_letters_UC_chrArr_fxL[40]="ABCDEFGHIJKLMNOPQRSTUVWXYZ\0";
    //char rus_letters_LC_chrArr_fxL[40]="абвгдеёжзийклмнопрст\0";//уфхцчшщъыьэюя\0";//initializer-string for array of char is too long [-fppermissive]
    char rus_letters_LC_chrArr_fxL_1[40]="абвгдеёжзийклмнопрс\0";//туфхцчшщъыьэюя\0";
    char rus_letters_LC_chrArr_fxL_2[40]="туфхцчшщъыьэюя\0";
    /*char rus_letters_UC_chrArr_fxL[40]="АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ\0";
    char ukr_letters_LC_chrArr_fxL[40]="абвгґдеєжзиіїклмнопрстуфхцчшщьюя\0";
    char ukr_letters_UC_chrArr_fxL[40]="АБВГҐДЕЄЖЗИІЇКЛМНОПРСТУФХЦЧШЩЬЮЯ\0";*/
    //char ukr_letters_LC_chrArr_fxL[40]="абвгґдеєжзиіїклмнопр\0";//стуфхцчшщьюя\0;//initializer-string for array of char is too long [-fppermissive]
    char ukr_letters_LC_chrArr_fxL_1[40]="абвгґдеєжзиіїклмноп\0";//
    char ukr_letters_LC_chrArr_fxL_2[40]="рстуфхцчшщьюя\0;";
    //
    //in task is required to count words with ukr vowels and consonants
    //words consist of leters both cases, but uppercase and lowercase and isalpha maybe ne work with chars with codes >128
    //more than that, ne work isalpha and so on for
    //
    int Q_rus_vowels=strlen(rus_vowels_LC_chrArr_fxL);
    int Q_ukr_vowels=strlen(ukr_vowels_LC_chrArr_fxL);
    int Q_lat_vowels=strlen(lat_vowels_LC_chrArr_fxL);
    //int Q_rus_consonants=strlen(rus_consonants_LC_chrArr_fxL);
    //int Q_ukr_consonants=strlen(ukr_consonants_LC_chrArr_fxL);
    int Q_lat_consonants=strlen(lat_consonants_LC_chrArr_fxL);
    int Q_rus_letters1=strlen(rus_letters_LC_chrArr_fxL_1);
    int Q_rus_letters2=strlen(rus_letters_LC_chrArr_fxL_2);
    int Q_ukr_letters1=strlen(ukr_letters_LC_chrArr_fxL_1);
    int Q_ukr_letters2=strlen(ukr_letters_LC_chrArr_fxL_2);
    int Q_lat_letters=strlen(lat_letters_LC_chrArr_fxL);
    //int Q_lat_letters2=strlen(lat_vowels_LC_chrArr_fxL)
    //
    cout<<"Lat vowels ("<<Q_lat_vowels<<"): "<<lat_vowels_LC_chrArr_fxL<<endl;
    cout<<"Ukr vowels ("<<Q_ukr_vowels<<"): "<<ukr_vowels_LC_chrArr_fxL<<endl;
    //
    char*ptrToFind;
    //
    //
    char curLetter, curLowerCaseLetter, letterOfSet;
    bool isLatLetter, isRusLetter, isUkrLetter, isSign, isSpace, isDecDigit;
    bool isLatVowel, isLatConsonant, isRusVowel, isRusConsonant, isUkrVowel, isUkrConsonant;
    bool isWord;
    //int isNil0DigLet1LetDig2;
    //
    char text[80], curword[80], curChar, prevChar, prePrevChar, curLCChar, curCharOfASet, charOfMinCode, charOfMaxCode, *chptr;
    int mx=0, mn=0;
    int lengthes[]={4,5,6};
    int QLengthes=3;
    //
    int count_ukr_vowels=0, count_lat_vowels=0, count_rus_vowels=0;
    int count_ukr_consonants=0, count_lat_consonants=0, count_rust_consonants=0;
    //                          count_lat_consonats
    int count_words, count_curWordVowels, count_curWordConsonants, count_WordsMostlyConsonants, count_WordsMostlyVowels,
        count_WordsL1, count_WordsL2, count_WordsL3,
        count_UpperCaseLetters, count_LowerCaseLetters, count_EnLetters, count_UkrLetters, count_ukr_consonats,
        count_Words_VowelsMoreThanConsonants,
        inputL, curCode;
    int curDigitLetterSuccPos, curDigitLetterSuccN, curDigitLetterSuccL,
        maxDigitLetterSuccPos, maxDigitLetterSuccN, maxDigitLetterSuccL,
        isSuccNo0LetDig1DigLet2;
    //----------------------------------
    cout<<"Task 1 Var 7 and 44"<<endl;
    //-----------------------------------
    cout<<endl;
    cout<<"Input string array"<<endl;
    strcpy(text,"qW1e2e3eqwE1e2e3e4e5e66e7Ee\0");//test example
    //gets(text);
    //cin>>text;//gets also possible; cin.getline ne works
    //getline(std::cin, text);//uz std::string
    //std::cin.getline(text);
    //std::cin.getline(&text);
    //std::cin.getline(chptr);
    //std::cin.getline()
    cout<<"Was input following text: "<<endl<<text<<endl;
    cout<<endl;
    count_words=0;
    count_ukr_vowels=0;//task 1 vrn 7
    count_ukr_consonats=0;//task 1 vrn 19
    count_Words_VowelsMoreThanConsonants=0;//task3 vrn 22;
    count_UpperCaseLetters=0; //task1 vrn 22
    count_LowerCaseLetters=0; //task1 vrn 22
    count_EnLetters=0;//task 2 vrn 23
    count_UkrLetters=0;//task 2 vrn 23
    //isNil0DigLet1LetDig2=0;
    isSuccNo0LetDig1DigLet2=0;
    curDigitLetterSuccN=0;
    inputL=strlen(text);
    for(int i=1; i<=inputL; i++){
        curChar=text[i-1];
        //code
        curCode=(int)curChar;
        if(curCode<0)curCode=CharCodeNegativeToPositive(curCode);
        if(i==1 || (i>1 && curCode>mx)){
            mx=curCode;
            charOfMinCode=curChar;
        }
        if(i==1|| (i>1 && curCode<mn)){
            mn=curCode;
            charOfMaxCode=curChar;
        }
        //sort chars by type
        for(int j=1; j<=Q_ukr_vowels; j++){
           cout<<"str["<<i<<"]="<<text[i-1]<<"(code "<<(int)text[i-1]<<") ";
           if(curChar==ukr_vowels_LC_chrArr_fxL[j]){
               cout<<"ukr_vowel["<<j<<"]="<<ukr_vowels_LC_chrArr_fxL[j-1]<<" : ";
              //cout<<"str["<<i<<"]="<<str[i-1]<<" is ukr vowel #"<<j<<" = "<<ukr_vowels_str[j-1]<<endl;
              cout<<"ukr vowel found! - "<<ukr_vowels_LC_chrArr_fxL[j-1];
              count_ukr_vowels++;
           }else if(curChar==ukr_vowels_UC_chrArr_fxL[j]){
               //cout<<"ukr_vowel["<<j<<"]="<<ukr_vowels_UC_chrArr_fxL[j-1]<<" : ";
              //cout<<"str["<<i<<"]="<<str[i-1]<<" is ukr vowel #"<<j<<" = "<<ukr_vowels_str[j-1]<<endl;
              cout<<"ukr vowel found! - "<<ukr_vowels_UC_chrArr_fxL[j-1];
              count_ukr_vowels++;
           }else{
               cout<<"viewing next, string does not contain "<<ukr_vowels_LC_chrArr_fxL[j-1];
           }
           cout<<endl;
        }
        //if()
        for(int j=1; j<=Q_lat_vowels; j++){
            cout<<"str["<<i<<"]="<<text[i-1]<<"(code "<<(int)text[i-1]<<") ";
            if(curChar==lat_vowels_LC_chrArr_fxL[j]){
                //cout<<"en_vowel["<<j<<"]="<<lat_vowels_LC_chrArr_fxL[j-1]<<" : ";
                //cout<<"str["<<i<<"]="<<str[i-1]<<" is ukr vowel #"<<j<<" = "<<ukr_vowels_str[j-1]<<endl;
                cout<<"en vowel found!";
                count_lat_vowels++;
            }else{
                //cout<<"viewing next, string does not contain "<<ukr_vowels_LC_chrArr_fxL[j-1];
            }
            cout<<endl;
        }
        //
        //
        /*
        for(int j=1; j<=Q_ukr_consonants; j++){
            cout<<"str["<<i<<"]="<<text[i-1]<<"(code "<<(int)text[i-1]<<") ";
           if(curChar==ukr_consonants_LC_chrArr_fxL[j]){
               cout<<"ukr_consonant["<<j<<"]="<<ukr_consonants_LC_chrArr_fxL[j-1]<<" : ";
              //cout<<"str["<<i<<"]="<<str[i-1]<<" is ukr vowel #"<<j<<" = "<<ukr_vowels_str[j-1]<<endl;
              cout<<"ukr consonant found!";
              count_ukr_consonants++;
           }else{
               cout<<"viewing next, string does not contain "<<ukr_consonants_LC_chrArr_fxL[j-1];
           }
           cout<<endl;
        }
        */
        for(int j=1; j<=Q_lat_consonants; j++){
            cout<<"str["<<i<<"]="<<text[i-1]<<"(code "<<(int)text[i-1]<<") ";
            if(curChar==lat_consonants_LC_chrArr_fxL[j]){
                cout<<"consonant["<<j<<"]="<<lat_consonants_LC_chrArr_fxL[j-1]<<" : ";
                //cout<<"str["<<i<<"]="<<str[i-1]<<" is ukr vowel #"<<j<<" = "<<ukr_vowels_str[j-1]<<endl;
                cout<<"en consonant found!";
                count_lat_consonants++;
            }else{
               // cout<<"viewing next, string does not contain "<<ukr_consonants_LC_chrArr_fxL[j-1];
            }
            cout<<endl;
        }

        //succ letter number
        cout<<i<<") "<<curChar;
        if(i>=2){
            prevChar=text[i-1-1];
            cout<<" prev: "<<prevChar;
            if(i>=3){
                prePrevChar=text[i-2-1];
                cout<<" pre prev: "<<prePrevChar;
            }
        }
        cout<<endl;
        /*if(islower(curChar)){
            cout<<curChar<<" is lower case letter "<<endl;
        }
        if(isupper(curChar)){
            cout<<curChar<<" is upper case letter "<<endl;
        }
        if(isdigit(curChar)){
            cout<<curChar<<" is decimal digit "<<endl;
        }
        if(isblank(curChar)){
            cout<<curChar<<" is space "<<endl;
        }
        if(ispunct(curChar)){
            cout<<curChar<<" is punctuation sign "<<endl;
        }*/
        // qW1e2e3eqwE1e2e3e4e5e66e7Ee
        if(isdigit(curChar) && isalpha(prevChar)){
            if(i==2 || (i>2 && !isdigit(prePrevChar) )){//start new  DigLetSucc, separate or intersecting
                curDigitLetterSuccPos=i-1;
                curDigitLetterSuccN++;
                curDigitLetterSuccL=2;
                isSuccNo0LetDig1DigLet2=2;
                cout<<" case1: starting succ letter-digit"<<endl;
            }else if(curDigitLetterSuccL>0 && isdigit(prePrevChar) ){//continue DigLetSucc
                curDigitLetterSuccL++;
                cout<<" case2: continuing succ letter-digit. Now L="<<curDigitLetterSuccL<<endl;
            }else if(isSuccNo0LetDig1DigLet2==1){//can't be so
                //NOp;
                cout<<" case3 -so can not be"<<endl;
            }
        }else if(isalpha(curChar) && isdigit(prevChar)){
            if(i==2 || (i>2 && !isalpha(prePrevChar) ) ){//start new  DigLetSucc, separate or intersecting
                curDigitLetterSuccPos=i-1;
                curDigitLetterSuccN++;
                curDigitLetterSuccL=2;
                isSuccNo0LetDig1DigLet2=1;
                cout<<" case4 starting succ digit-letter"<<endl;
            }else if(curDigitLetterSuccL>0 && isalpha(prePrevChar) ){//continue DigLetSucc
                curDigitLetterSuccL++;
                cout<<" case5 continuing succ digit-letter. Now L="<<curDigitLetterSuccL<<endl;
            }else if(isSuccNo0LetDig1DigLet2==2){//can't be so
                cout<<" case6  -so can not be"<<endl;
                //NOp;
            }
        }else if(isSuccNo0LetDig1DigLet2>0){//finalize cur DigLetSucc
            isSuccNo0LetDig1DigLet2=0;
            cout<<"Succession of digits and letters N "<<curDigitLetterSuccN<<" starting from pos "<<curDigitLetterSuccPos<<" with length "<<curDigitLetterSuccL<<" is: ";
            for(int j=1; j<=curDigitLetterSuccL; j++){
                cout<<text[curDigitLetterSuccPos-1+j-1];
            }
            if(curDigitLetterSuccN==1 || (curDigitLetterSuccN>1 && curDigitLetterSuccL>maxDigitLetterSuccL)){
                cout<<" case7.1";//endl;
                maxDigitLetterSuccL=curDigitLetterSuccL;
                maxDigitLetterSuccN=curDigitLetterSuccN;
                maxDigitLetterSuccPos=curDigitLetterSuccPos;
                cout<<" It is the longest succession among analyzed. ";
            }else{
                cout<<" case7.2";//endl;
            }
            cout<<endl;
        }else{
             cout<<" case8 - other"<<endl;
        }
    }
    cout<<"In input line: "<<endl;
    cout<<count_ukr_vowels<<" ukr vowel(s) found and "<<count_lat_vowels<<" lat vowels found, in all "<<(count_ukr_vowels+count_lat_vowels)<<" vowels found; "<<endl;
    //cout<<count_ukr_consonants<<" ukr consonant(s) found and ";
    cout<<count_lat_consonants<<" lat consonats found, in all "<<(count_ukr_consonants+count_lat_consonants)<<" consonats found; "<<endl;
    cout<<"Char of Max code="<<mx<<" is "<<charOfMaxCode<<", Char of min code = "<<mn<<" is "<<charOfMinCode<<endl;
    cout<<"Successions of letters and digits: in all: "<<curDigitLetterSuccN<<endl;
    cout<<"the longest among them is N"<<maxDigitLetterSuccN<<", starts from pos "<<maxDigitLetterSuccPos<<" and has length "<<maxDigitLetterSuccL<<endl;
    //----------------------------------------------------------
    cout<<"Next task"<<endl;
    //--------------------------------------------
    int wordLengthMin, wordLengthMax, count_w;
    //int lengthes[]={4,5,6};//above
    //int QLengthes=3;//above
    strcpy(text,"Is this bug? No, this is feature");
    char*pch=strtok(text, " .,!?");
    int L;
    count_words=0;
    while(pch!=NULL){
        cout<<pch;
        strcpy(curword, pch);
        cout<<" "<<curword<<endl;
        pch=strtok(NULL, " .,!?");
        L=strlen(curword);
        count_words++;
        count_curWordVowels=0;
        count_curWordConsonants=0;
        for(int i=1; i<=L; i++){
            curChar=curword[i-1];
            for(int j=1; j<=Q_lat_vowels; j++){
                if(curChar==lat_vowels_LC_chrArr_fxL[j-1] || curChar==lat_vowels_UC_chrArr_fxL[j-1]){
                    count_curWordVowels++;
                }
            }
            for(int j=1; j<=Q_lat_consonants; j++){
                if(curChar==lat_consonants_LC_chrArr_fxL[j-1] || curChar==lat_consonants_UC_chrArr_fxL[j-1]){
                    count_curWordConsonants++;
                }
            }
        }
        for(int i=1; i<=QLengthes; i++){
            if(L==lengthes[i-1]){
                cout<<curword<<" is the word of needed length="<<lengthes[i-1]<<endl;
                if(i==1)count_WordsL1++;
                if(i==2)count_WordsL2++;
                if(i==3)count_WordsL3++;
            }
        }
        if(count_words==1){
            wordLengthMin=L;
            wordLengthMax=L;
        }else{
            if(L<wordLengthMin){
                wordLengthMin=L;
            }
            if(L>wordLengthMax){
                wordLengthMax=L;
            }
        }
        if(count_curWordVowels>count_curWordConsonants){
            cout<<"This is word we need - it has more vowels("<<count_curWordVowels<<"), than consonants ("<<count_curWordConsonants<<")!"<<endl;
        }else{
            cout<<"This  word has NOT more vowels("<<count_curWordVowels<<"), than consonants ("<<count_curWordConsonants<<")!"<<endl;
        }
    }
    cout<<"In all: "<<count_words<<" words, min length="<<wordLengthMin<<", max length="<<wordLengthMax<<" Quantity of words of needed length: "<<(count_WordsL1+count_WordsL2+count_WordsL3)<<endl;
    //--------------------------------------------------------------
    cout<<"Task b variant 26"<<endl;
    //--------------------------------------------------------------
    cout<<"next task"<<endl;
    //----------------
    char correctedText[130];
    //gets(text);
    //text="d$*@23$^*$%@&*7?d%^&*%^($_#_)(*&$*@347?d%&*$((#$*$*@347\0";//incompatible char[57] too char[80];
    strcpy(text,"d$*@23$^*$%@&*7?d%^&*%^($_#_)(*&$*@347?d%&*$((#$*$*@347\0");
    L=strlen(text);
    cout<<"Text was input (L="<<L<<")"<<endl;
    cout<<text<<endl;
    bool afterFirstQuestMark=false;

    int N=0;
    while(N<L){
        //for(int i=1; i<=strlen(text); i++){
        N++;
        cout<<N<<") "<<text[N-1]<<" "<<endl;
        if(text[N-1]=='?'){
            afterFirstQuestMark=true;
            cout<<"first ? , since this it is after first ?."<<endl;
        }else if(text[N-1]=='$'){
            if(!afterFirstQuestMark){
                text[N-1]='*';
                cout<<"Replacing $ with *"<<endl;
                cout<<text<<endl;
            }
        }else if(text[N-1]=='@'){
            if(afterFirstQuestMark){
                cout<<"Deleting @"<<endl;
                for(int i=N; i<=L-1; i++){
                    text[i-1]=text[i+1-1];
                }
                L--;
                text[L+1-1]='\0';
                cout<<text<<endl;
            }
        }
    }
    cout<<"Initial text"<<endl;
    cout<<"d$*@23$^*$%@&*7?d%^&*%^($_#_)(*&$*@347?d%&*$((#$*$*@347\0"<<endl;
    cout<<"Corrected text"<<endl;
    cout<<text<<endl;
    //-----------------------------------
    cout<<"Var 35, task b"<<endl;
    //-----------------------------------
    char text1[80], text2[80];
    strcpy(text1,"MarieTouchet\0");//12 xctc //big m
    strcpy(text2,"JeiCharmeTout\0");
    cout<<text1<<"  =>  "<<text2<<endl;
    int L1=strlen(text1), L2=strlen(text2);
    char*anw;
    bool canAnagram=true;
    for(int i=1; i<=L1; i++){
        anw=strchr(text2, text1[i-1]);//short but doesn't differ small and big letters
        cout<<i<<") "<<text1[i-1]<<" ";
        if(anw!=NULL){
            cout<<" "<<anw<<" IS present"<<endl;
        }else{
            cout<<" "<<text[i-1]<<" is NOT present"<<endl;
            canAnagram=false;
        }
        //
        canAnagram=false;
        for(int j=1; j<=L2; j++){
            if(tolower(text1[i-1])==tolower(text2[j-1])){
                canAnagram=true;
            }
        }
        if(canAnagram){
            cout<<" "<<tolower(text1[i-1])<<" IS present"<<endl;
        }else{
            cout<<" "<<tolower(text1[i-1])<<" is NOT present"<<endl;
        }
    }
    if(canAnagram){
        cout<<"Yes, we can compose "<<text1<<" of chars contained in "<<text2<<endl;
    }else{
        cout<<"No, "<<text1<<" has some chars, which are absent in "<<text2<<endl;
    }
    //----------------------------------
    cout<<"Var 35, task b"<<endl;
    //----------------------------------
    strcpy(text, "one two  three   two  one end");
    cout<<text1<<endl;
    L=strlen(text);
    //N=0;
    //while(N<=L){
    N=0;
    for(int i=2; i<=L; i++){
        if(i==1 || (i>1 && !((text[i-1]==' ') && (text[i-1-1]==' ')))){
            N++;
            text1[N-1]=text[i-1];
        }
    }
    text1[N]='\0';
    cout<<text1<<endl;
    //-----------------------------------
    cout<<"task 3 vrn 29"<<endl;
    //-----------------------------------
        //char correctedText[130]="",
        string correctedString, stringAboutMouses, mousesString;
        strcpy(correctedText,"\0");
        char textAboutMouses[130]="Mouses are animals also mouses are devices for mousesports and portmouses. That is what mousOs are. That is all about mouses\0";
        cout<<textAboutMouses<<endl;
        cout<<"L="<<strlen(textAboutMouses)<<endl;
        char mousesWord[10]="mouses";
        char rplcWord[2];
        int firstNs[130];
        int countNeededCases=0;
        char textChPre=' ', textChr1, textChr2, textChr3, textChr4, textChr5, textChr6, textChrPost=' ';
        bool wordPresent, isFirst, isLast, firstIsLetterOrDigit, lastIsLetterOrDigit, verdictMouses;
        int firstN, lastN, LWhat=strlen(mousesWord), LWhere=strlen(textAboutMouses), lastPosN=LWhere-LWhat+1;
        //firstN=1;
        //lastN=lastN=firstN+LWhat-1;
        //while(lastN<lastPosN){
        for(int i=1; i<=lastPosN; i++){
            firstN=i;
            lastN=firstN+LWhat-1;
            textChr1=textAboutMouses[i-1+0];
            textChr2=textAboutMouses[i-1+1];
            textChr3=textAboutMouses[i-1+2];
            textChr4=textAboutMouses[i-1+3];
            textChr5=textAboutMouses[i-1+4];
            textChr6=textAboutMouses[i-1+5];
            cout<<firstN<<"..."<<lastN<<" ) ";
            if(i>1){
                textChPre=textAboutMouses[i-1+-1];
                cout<<textChPre<<"| ";
            }
            cout<<textChr1<<textChr2<<textChr3<<textChr4<<textChr5<<textChr6;
            if(i+LWhat-1<LWhere){
                textChrPost=textAboutMouses[i-1+6];
                cout<<" |"<<textChrPost;
            }
            cout<<endl;
            wordPresent=(tolower(textChr1)=='m'&& tolower(textChr2)=='o'&&tolower(textChr3)=='u'&&tolower(textChr4)=='s'&&tolower(textChr5)=='e'&&tolower(textChr6)=='s');
            isFirst=(i==1);
            isLast=(i+strlen(mousesWord)-1==strlen(textAboutMouses));
            firstIsLetterOrDigit=isalnum(textChPre);
            lastIsLetterOrDigit=isalnum(textChrPost);
            verdictMouses=wordPresent && (isFirst || !firstIsLetterOrDigit) && (isLast || !lastIsLetterOrDigit);
            //if(i==48){
            /*
            if(wordPresent)cout<<"mouses combination of letters is found"<<endl;
            else cout<<"mouses combination of letters is found? - No"<<endl;
            if(isFirst)cout<<"it is the first  combination of letters in text"<<endl;
            else cout<<"it is the first  combination of letters in text? - No"<<endl;
            if(isLast)cout<<"it is the last  combination of letters in text"<<endl;
            else cout<<"it is the last  combination of letters in text? - No"<<endl;
            if(firstIsLetterOrDigit)cout<<"before is "<<textChPre<<" - it is part of word before"<<endl;
            else cout<<"mouses is the beginning of word"<<endl;
            if(lastIsLetterOrDigit)cout<<"after is "<<textChrPost<<" - it is part of word after"<<endl;
            else cout<<"mouses is the end of word"<<endl;
            if(verdictMouses)cout<<"it is to replace"<<endl;
            else cout<<"it is NOT to replace"<<endl;
            */
            //	}
            //
            if(verdictMouses){
                countNeededCases++;
                firstNs[countNeededCases-1]=firstN;
            }
        }
        //----
        cout<<"Poss to replace:"<<endl;
        for(int i=1; i<=countNeededCases; i++){
            cout<<firstNs[i-1]<<"..."<<firstNs[i-1]+LWhat-1<<"; ";
        }
        cout<<endl;

        if(countNeededCases>0){
            cout<<"Replacing!"<<endl;
            if(firstNs[1-1]==1){
                strcpy(correctedText,  "M");// '' insted of "" => error
                strcat(correctedText,"i");// '' insted of "" => error
                strcat(correctedText,"c");// '' insted of "" => error
                strcat(correctedText,"e");// '' insted of "" => error
            }
            cout<<correctedText<<endl;
            if(countNeededCases>0 && firstNs[1-1]>1){
                //strcpy(correctedText,   &textAboutMouses[1-1]);
                rplcWord[1-1]=textAboutMouses[1-1];
                rplcWord[2-1]='\0';
                strcpy(correctedText,  rplcWord);
                //cout<<correctedText<<endl;
                firstN=2;
                lastN=firstNs[1-1]-1;
                for(int i=firstN; i<=lastN; i++){
                    //strcat(correctedText ,&textAboutMouses[i-1]);
                    rplcWord[1-1]=textAboutMouses[i-1];
                    rplcWord[2-1]='\0';
                    strcat(correctedText ,rplcWord);
                }
                //cout<<correctedText<<endl;
                strcat(correctedText,"m");// '' insted of "" => error
                strcat(correctedText,"i");// '' insted of "" => error
                strcat(correctedText,"c");// '' insted of "" => error
                strcat(correctedText,"e");// '' insted of "" => error
                //cout<<correctedText<<endl;
            }
            for(int j=2; j<=countNeededCases; j++){
                firstN=firstNs[j-1-1]+LWhat;
                lastN=firstNs[j-1]-1;
                //cout<<"writing "<<firstN<<"..."<<lastN<<"(L="<<LWhere<<"): ";
                cout<<"writing "<<firstN<<"..."<<lastN<<"(L="<<LWhere<<"): "<<endl;
                for(int i=firstN; i<=lastN; i++){
                    //cout<<textAboutMouses[i-1];
                    //cout<<textAboutMouses[i-1]<<endl;
                    //strcat(correctedText ,&textAboutMouses[i-1]);
                    rplcWord[1-1]=textAboutMouses[i-1];
                    rplcWord[2-1]='\0';
                    strcat(correctedText ,rplcWord);
                    //cout<<correctedText<<endl;
                }
                cout<<endl;
                //cout<<correctedText<<endl;
                strcat(correctedText,"m");// '' insted of "" => error
                strcat(correctedText,"i");// '' insted of "" => error
                strcat(correctedText,"c");// '' insted of "" => error
                strcat(correctedText,"e");// '' insted of "" => error
                //cout<<correctedText<<endl;
            }
            firstN=firstNs[countNeededCases-1]+LWhat;
            lastN=LWhere;
            for(int i=firstN; i<=lastN; i++){
                strcat(correctedText ,&textAboutMouses[i-1]);
            }
            //cout<<correctedText<<endl;
        }
        strcpy(textAboutMouses, correctedText);
        cout<<"Text about mouses and mice after correction:"<<endl;
        cout<<textAboutMouses<<endl;
        //
        //---------------------------------
        cout<<"task 2 vrn 29"<<endl;
        //---------------------------------
        char textWhere[80], textWhat[80], textDone[80];
        int secondPoss[80];
        bool toProcess, toCopy;
        int countPoss=0, countToDo=0, countDone=0;
        //gets(textWhere);
        //textWhere="Mr.UtTerson mET  his frIEnd thrIce today Since hAlf pAst ten AM\0";
        strcpy(textWhere,"Mr.UtTerson mET  his frIEnd thrIce today Since hAlf pAst ten AM\0");
        //textWhat="eiatzusety\0";
        strcpy(textWhat,"eiatzusety\0");
        //gets(textWhat);
        cout<<"Ini text"<<endl;
        cout<<textWhere<<endl;
        LWhat=strlen(textWhat);
        LWhere=strlen(textWhere);
        strcpy(correctedText, "\0");
        int LDone=0;
        for(int i=1; i<=LWhat; i++){
            cout<<"Processing "<<textWhat[i-1]<<endl;
            toProcess=true;
            if(LDone==0){
                cout<<"No character has been already used before"<<endl;
            }else{
                for(int j=1; j<=LDone; j++){
                    if(tolower(textDone[j-1])==tolower(textWhat[i-1])){
                        cout<<"It has been already used before"<<endl;
                        toProcess=false;
                    }
                }
            }
            if(toProcess){
                countPoss=0;
                for(int j=1; j<=LWhere; j++){
                    if(tolower(textWhere[j-1])==tolower(textWhat[i-1])){
                        countPoss++;
                        if(countPoss==2){
                            countToDo++;
                            secondPoss[countToDo-1]=j;
                        }
                    }
                }
                if(countPoss<2){
                    cout<<"Character "<<tolower(textWhat[i-1])<<"is present in text "<<countPoss<<" times only"<<endl;
                }else{
                    cout<<"Second position of character "<<tolower(textWhat[i-1])<<" is "<<secondPoss[countToDo-1]<<endl;
                }
                textDone[i-1]=textWhat[i-1];
                LDone++;
            }//if to process


        }//for all chars
        for(int i=1; i<=LWhere; i++){
            toCopy=true;
            for(int j=1; j<=countToDo; j++){
                if(i==secondPoss[j-1]){
                    toCopy=false;
                }
            }
            if(toCopy){
                countDone++;
                correctedText[countDone-1]=textWhere[i-1];
            }
        }
        correctedText[strlen(correctedText)+1-1]='\0';
        correctedText[countDone+1-1]='\0';
        cout<<"Corrected text is:"<<endl;
        cout<<correctedText<<endl;
    //-----------------------------------
    //int R=strstr("abcdcdb", "yz");
    //if(R==NULL)cout<<"NULL"<<endl;
    //else cout<<R<<endl;
    //cout<<"strstr(abcdcdb, yz) "<<strstr("abcdcdb", "yz")<<endl;//hangs, stops
    cout<<"strchr(abcdcdb, c) "<<strchr("abcdcdb", 'c')<<endl;
    //cout<<"strchr(abcdcdb, c) "<<strchr("abcdcdb", "c")<<endl;//invalid conv char* to int
    cout<<"strstr(abcdcdb, cd) "<<strstr("abcdcdb", "cd")<<endl;
    //cout<<"strchr(abcdcdb, z) "<<strchr("abcdcdb", 'z')<<endl;
    //cout<<"strstr(abcdcdb, yz) "<<strstr("abcdcdb", "yz")<<endl;
    //
    /*
    string str1="mouses and mousesports";
    cout<<str1<<endl;
    string str2=replace("mouses","mice");//string::replace
    cout<<str2<<endl;
    */

}
