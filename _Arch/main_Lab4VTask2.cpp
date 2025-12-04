#include<iostream>
#include<windows.h>
using namespace std;
#include"conio.h"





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
//void Lab4Va13N3();

int main(int argc, char** argv) {
	//
    Lab4();
    //Lab4Va13N3();
    //
	system("pause");
	//
	return 0;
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
    std::cout<<"Ïğèâåò, ìèğ!"<<std::endl;
    std::cout<<"´¥ºª¿¯³² - öå  º óêğà¿íñüêà ìîâà!"<<std::endl;

    //
    char EnLowerCase[60]="qwertyuiop[]asdfghjkl;zxcvbnm,.`1234567890-='\0";//slash deleted
    char EnUpperCase[60]="QWERTYUIOP{}ASDFGHJKL:||ZXCVBNM<>?\0";//"" deleted
    //char RuLowerCase[60]="éöóêåíãøùçõúôûâàïğîëäæıÿ÷ñìèòüáş.¸1234567890-=\0";// ", \\ deleted
    //char RuUpperCase[60]="ÉÖÓÊÅÍÃØÙÇÕÚÔÛÂÀÏĞÎËÄÆİ//ß×ÑÌÈÒÜÁŞ,¨!¹;%:?*()_+\0"; //", \\ deleted
    //char UaLowerCase[60]="éöóêåíãøùçõ¿ô³âàïğîëäæº´ÿ÷ñìèòüáş.¸1234567890-=\0";// \\ deleted
    //char UaUpperCase[60]="ÉÖÓÊÅÍÃØÙÇÕ¯Ô²ÂÀÏĞÎËÄÆª¥ß×ÑÌÈÒÜÁŞ,¨!¹;%:?()_+\0"; // // and " deleted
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
    
    //--------------------------------
    

    //cout<<"Vrn8"<<endl;
    //


    char decDigits_chrArr_fxL[14]="1234567890\0";
    char lat_vowels_LC_chrArr_fxL[30]="aeiouy\0";
    char lat_vowels_UC_chrArr_fxL[30]="AEIOUY\0";
    char rus_vowels_LC_chrArr_fxL[30]="àå¸îóûışÿ\0";
    char rus_vowels_UC_chrArr_fxL[30]="ÀÅ¨ÎÓÛİßŞ\0";
    char ukr_vowels_LC_chrArr_fxL[30]="àºå³¿îóşÿ\0";
    char ukr_vowels_UC_chrArr_fxL[30]="ÀªÅ²¯ÎÓŞß\0";
    char lat_consonants_LC_chrArr_fxL[30]="bcdfghjklmnpqrstvwxz\0";
    char lat_consonants_UC_chrArr_fxL[30]="BCDFGHJKLMNPQRSTVWXZ\0";
   
    char rus_LettersSigns_LC_chrArr_fxL[10]="üú\0";
    char rus_LettersSigns_UC_chrArr_fxL[10]="ÜÚ\0";
    char ukr_LettersSigns_LC_chrArr_fxL[10]="ü\0";
    char ukr_LettersSigns_UC_chrArr_fxL[10]="Ü\0";
    char lat_letters_LC_chrArr_fxL[40]="abcdefghijklmnopqrstuvwxyz\0";
    char lat_letters_UC_chrArr_fxL[40]="ABCDEFGHIJKLMNOPQRSTUVWXYZ\0";
    //char rus_letters_LC_chrArr_fxL[40]="àáâãäå¸æçèéêëìíîïğñò\0";//óôõö÷øùúûüışÿ\0";//initializer-string for array of char is too long [-fppermissive]
    char rus_letters_LC_chrArr_fxL_1[40]="àáâãäå¸æçèéêëìíîïğñ\0";//òóôõö÷øùúûüışÿ\0";
    char rus_letters_LC_chrArr_fxL_2[40]="òóôõö÷øùúûüışÿ\0";
   
    //char ukr_letters_LC_chrArr_fxL[40]="àáâã´äåºæçè³¿êëìíîïğ\0";//ñòóôõö÷øùüşÿ\0;//initializer-string for array of char is too long [-fppermissive]
    char ukr_letters_LC_chrArr_fxL_1[40]="àáâã´äåºæçè³¿êëìíîï\0";//
    char ukr_letters_LC_chrArr_fxL_2[40]="ğñòóôõö÷øùüşÿ\0;";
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
	int count_LCLetters, count_UCLetters, count_LCLatLetters, count_UCLatLetters, count_LCRusLetters, count_UCRusLetters, count_LCUkrLetters, count_UCUkrLetters, count_LatLetters, count_RusLetters, count_UkrLetters;
    //                          count_lat_consonats
    int count_words, count_curWordVowels, count_curWordConsonants, count_WordsMostlyConsonants, count_WordsMostlyVowels,
        count_WordsL1, count_WordsL2, count_WordsL3,
        count_UpperCaseLetters, count_LowerCaseLetters, count_EnLetters, 
		//count_UkrLetters, 
		count_ukr_consonats,
        count_Words_VowelsMoreThanConsonants,
        inputL, curCode;
    int curDigitLetterSuccPos, curDigitLetterSuccN, curDigitLetterSuccL,
        maxDigitLetterSuccPos, maxDigitLetterSuccN, maxDigitLetterSuccL,
        isSuccNo0LetDig1DigLet2;
    //----------------------------------
    
	//////--------------------------------------------------------------
    cout<<"Task b variant 26"<<endl;
    //--------------------------------------------------------------
    cout<<"next task"<<endl;
    //----------------
    char correctedText[130];
    //gets(text);
    //text="d$*@23$^*$%@&*7?d%^&*%^($_#_)(*&$*@347?d%&*$((#$*$*@347\0";//incompatible char[57] too char[80];
    strcpy(text,"d$*@23$^*$%@&*7?d%^&*%^($_#_)(*&$*@347?d%&*$((#$*$*@347\0");
    int L=strlen(text);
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
	 //
	cout<<"press a key to continue"<<endl;
	getch();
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
	//
	cout<<"press a key to continue"<<endl;
	getch();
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
	//
	cout<<"press a key to continue"<<endl;
	getch();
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
		cout<<"press a key to continue"<<endl;
		getch();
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
		 //
	cout<<"press a key to continue"<<endl;
	getch();
    //-----------------------------------
    //int R=strstr("abcdcdb", "yz");
    //if(R==NULL)cout<<"NULL"<<endl;
    //else cout<<R<<endl;
    //cout<<"strstr(abcdcdb, yz) "<<strstr("abcdcdb", "yz")<<endl;//hangs, stops
    //cout<<"strchr(abcdcdb, c) "<<strchr("abcdcdb", 'c')<<endl;
    //cout<<"strchr(abcdcdb, c) "<<strchr("abcdcdb", "c")<<endl;//invalid conv char* to int
    //cout<<"strstr(abcdcdb, cd) "<<strstr("abcdcdb", "cd")<<endl;
    //cout<<"strchr(abcdcdb, z) "<<strchr("abcdcdb", 'z')<<endl;
    //cout<<"strstr(abcdcdb, yz) "<<strstr("abcdcdb", "yz")<<endl;
    //
	
    /*
    string str1="mouses and mousesports";
    cout<<str1.data()<<endl;
    string str2=string::replace("mouses","mice");//string::replace
    cout<<str2.data()<<endl;
    */
    //--------------------------------------
	cout<<"tASK 3 vAR 5"<<endl;
	//vrn commented, after it gut vrn
	//---------------------------------------
	/*
	//also interesting task - make all words reversed, but task was different
	char textOfWords[130], textOfReversedWords[130], wordCurIni[15], wordCurReversed[15], charPair[2];
	strcpy(textOfWords,"Unfortunately, words of this sentencve are not palindromes: they will mean nothing if reversed");
	//gets(textOfWords);
	//bool isWord;//above
	strcpy(textOfReversedWords,"\0");//without this it has unknown first char
	cout<<"Text of initial words is:"<<endl;
	cout<<textOfWords<<endl;
	c10harPair[2-1]='\0';
	L=strlen(textOfWords);
	int Lw=0;
	//int N;
	for(int i=1; i<=L; i++){
		charPair[1-1]=textOfWords[i-1];
		if(isalnum(textOfWords[i-1])){
			Lw++;
			wordCurIni[Lw-1]=textOfWords[i-1];
		}
		if(!isalnum(textOfWords[i-1]) || i==L){//not else because reversing process does not start if last char is alpha, and in order not to write it twice
			if(Lw>0){
				wordCurIni[Lw]='\0';//no need
				//cout<<"Word: "<<wordCurIni<<endl;
				//cout<<"Reversed word: ";
				for(int j=1; j<=Lw; j++){
					wordCurReversed[j-1]=wordCurIni[Lw-j+1-1];
				}
				wordCurReversed[Lw]='\0';
				//cout<<wordCurReversed<<endl;
				strcat(textOfReversedWords, wordCurReversed);
			}
			if(!isalnum(textOfWords[i-1])){
				Lw=0;
				strcat(textOfReversedWords, charPair);
			}
		}
	}
	cout<<"Text of reversed words is:"<<endl;
	cout<<textOfReversedWords<<endl;
	*/
	
	//------------------------------------------------------
	//gut solution, no array of words used!
	char textOfWords[130], textOfReversedWords[130], wordCurIni[15], wordCurReversed[15], charPair[2];
	strcpy(textOfWords,"Unfortunately, words of this sentencve are not palindromes: they will mean nothing if reversed");
	//gets(textOfWords);
	//bool isWord;//above
	strcpy(textOfReversedWords,"\0");//without this it has unknown first char
	cout<<"Text of initial words is:"<<endl;
	cout<<textOfWords<<endl;
	charPair[2-1]='\0';
	L=strlen(textOfWords);
	int Lw=0;
	//int N;
	for(int i=1; i<=L; i++){
		N=L-i+1;
		charPair[1-1]=textOfWords[N-1];
		if(isalnum(textOfWords[N-1])){
			Lw++;
			wordCurIni[Lw-1]=textOfWords[N-1];
		}
		if(!isalnum(textOfWords[N-1]) || N==1){//not else because reversing process does not start if last char is alpha, and in order not to write it twice
			if(Lw>0){
				wordCurIni[Lw]='\0';//no need
				//cout<<"Word: "<<wordCurIni<<endl;
				//cout<<"Reversed word: ";
				for(int j=1; j<=Lw; j++){
					wordCurReversed[j-1]=wordCurIni[Lw-j+1-1];
				}
				wordCurReversed[Lw]='\0';
				//cout<<wordCurReversed<<endl;
				strcat(textOfReversedWords, wordCurReversed);
			}
			if(!isalnum(textOfWords[N-1])){
				Lw=0;
				strcat(textOfReversedWords, charPair);//maybe no need
			}
		}
	}
	cout<<"Text of reversed words is:"<<endl;
	cout<<textOfReversedWords<<endl;
	//----------------------------------------------------
	cout<<endl;
	cout<<"Var35 task 1 Method directPrimitive"<<endl;
	cout<<endl;
	//----------------------------------------------------
	strcpy(text,"Is this bug? No, this is feature");
	cout<<text<<endl;
	cout<<"Press any key to continue"<<endl;
	getch();
	//
	char wordSeparators[]=" .,!?\0", word[80];
	int minLengthRequired=2, maxLengthRequired=8;
	int LengthesRequired[80], QLengthesRequired=5;
	LengthesRequired[1-1]=2;
	LengthesRequired[2-1]=3;
	LengthesRequired[3-1]=5;
	LengthesRequired[4-1]=6;
	LengthesRequired[5-1]=7;
	int countLatVowels=0, countLatConsonants=0;
	count_WordsMostlyVowels=0;
	count_WordsMostlyConsonants=0;
	int countWordsOfNeededLength=0;
	int Lsep=4, curL, minL, maxL, N1, countWords=0, n_of_min, n_of_max;
	int Ltext=-1;//strlen(text);//can't avoid using it, nicht wahr?
	while(true){
		Ltext++;
		if(text[Ltext]=='\0') break;
	}
	cout<<"Text length="<<Ltext<<endl;
	//we can refuse using strtok
	int wordSeparatorNs[80], countWordSeparators=0;
	for(int i=1; i<=Ltext; i++){
		for(int j=1; j<=Lsep; j++){
			if(text[i-1]==wordSeparators[j-1]){
				countWordSeparators++;
				wordSeparatorNs[countWordSeparators-1]=i;
			}
		}
	}
	//
	if(countWordSeparators==0){
		minL=Ltext;
		maxL=Ltext;
		cout<<"Text consists of a single word: ";
		for(int j=1; j<=Ltext; j++){
			cout<<text[j-1];
		}
		cout<<endl;
	}else{
		cout<<"Text consists of several words"<<endl;
		if(wordSeparatorNs[1-1]>1){
			curL=wordSeparatorNs[1-1]-1;
			minL=curL;
			maxL=curL;
			N1=2;
			countWords++;
			n_of_min=countWords;
			n_of_max=countWords;
			cout<<"Word N"<<countWords<<" (L="<<curL<<")=";
			for(int i=1; i<=wordSeparatorNs[1-1]-1; i++){
				cout<<text[i-1];
				//
				for(int j=1; j<=Q_lat_vowels; j++){
					if(text[i-1]==lat_vowels_LC_chrArr_fxL[j-1] || text[i-1]==lat_vowels_UC_chrArr_fxL[j-1]){
						count_lat_vowels++;
						break;
					}
				}
				for(int j=1; j<=Q_lat_consonants; j++){
					if(text[i-1]==lat_consonants_LC_chrArr_fxL[j-1] || text[i-1]==lat_consonants_UC_chrArr_fxL[j-1]){
						count_lat_consonants++;
						break;
					}
				}
			}
			cout<<endl;
			//
			if(count_lat_vowels>count_lat_consonants){
				count_WordsMostlyVowels++;
			}else if(count_lat_vowels<count_lat_consonants){
				count_WordsMostlyConsonants++;
			}
			for(int j=1; j<=QLengthesRequired; j++){
				if(curL==LengthesRequired[j-1]){
					cout<<"this is the word of required length!"<<endl;
					countWordsOfNeededLength++;
					break;
				}
			}
		}//else if(countWordSeparators>1){
		for(int wordSeparatorN=1; wordSeparatorN<=countWordSeparators-1; wordSeparatorN++){
			curL=wordSeparatorNs[wordSeparatorN+1-1]-wordSeparatorNs[wordSeparatorN-1]-1;
			if(curL>0){
				countWords++;
				cout<<"Word N "<<countWords<<" with length= "<<curL<<" is ";
				for(int i=wordSeparatorNs[wordSeparatorN-1]+1; i<=wordSeparatorNs[wordSeparatorN+1-1]-1; i++){
					cout<<text[i-1];
					//
					for(int j=1; j<=Q_lat_vowels; j++){
						if(text[i-1]==lat_vowels_LC_chrArr_fxL[j-1] || text[i-1]==lat_vowels_UC_chrArr_fxL[j-1]){
							count_lat_vowels++;
							break;
						}
					}
					for(int j=1; j<=Q_lat_consonants; j++){
						if(text[i-1]==lat_consonants_LC_chrArr_fxL[j-1] || text[i-1]==lat_consonants_UC_chrArr_fxL[j-1]){
							count_lat_consonants++;
							break;
						}
					}
				}
				cout<<endl;
				//
				if(count_lat_vowels>count_lat_consonants){
					count_WordsMostlyVowels++;
				}else if(count_lat_vowels<count_lat_consonants){
					count_WordsMostlyConsonants++;
				}
				//
				if(countWords==1){
					minL=curL;
					maxL=curL;
				}else{
					if(minL<curL){
						cout<<"This is the word of minimal length among analyzed"<<endl;
						minL=curL;
						n_of_min=countWords;
					}
					if(maxL>curL){
						cout<<"This is the word of maximal length among analyzed"<<endl;
						maxL=curL;
						n_of_max=countWords;
					}
				}
				for(int j=1; j<=QLengthesRequired; j++){
					if(curL==LengthesRequired[j-1]){
						cout<<"this is the word of required length!"<<endl;
						countWordsOfNeededLength++;
						break;
					}
				}
			}else{
				cout<<wordSeparatorNs[wordSeparatorN-1]<<wordSeparatorNs[wordSeparatorN+1-1]<<" is a single words separator"<<endl;
			}
		}
		//
		if(wordSeparatorNs[countWordSeparators-1]<Ltext){
			curL=Ltext-wordSeparatorNs[countWordSeparators-1]-1;
			if(curL<0){
				countWords++;
				if(curL<minL){
					n_of_min=countWords;
					minL=curL;
					cout<<"This is the word of minimal length among analyzed"<<endl;
				}
				if(curL<maxL){
					n_of_max=countWords;
					maxL=curL;
					cout<<"This is the word of maximal length among analyzed"<<endl;
				}
				cout<<"Word N"<<countWords<<" (L="<<curL<<")=";
				for(int i=wordSeparatorNs[countWordSeparators-1]+1; i<Ltext; i++){
					cout<<text[i-1];
					//
					//
					for(int j=1; j<=Q_lat_vowels; j++){
						if(text[i-1]==lat_vowels_LC_chrArr_fxL[j-1] || text[i-1]==lat_vowels_UC_chrArr_fxL[j-1]){
							count_lat_vowels++;
						}
					}
					for(int j=1; j<=Q_lat_consonants; j++){
						if(text[i-1]==lat_consonants_LC_chrArr_fxL[j-1] || text[i-1]==lat_consonants_UC_chrArr_fxL[j-1]){
							count_lat_consonants++;
						}
					}
				}
				cout<<endl;
				//
				if(count_lat_vowels>count_lat_consonants){
					count_WordsMostlyVowels++;
				}else if(count_lat_vowels<count_lat_consonants){
					count_WordsMostlyConsonants++;
				}
				//
				for(int j=1; j<=QLengthesRequired; j++){
					if(curL==LengthesRequired[j-1]){
						cout<<"this is the word of required length!"<<endl;
						countWordsOfNeededLength;
						break;
					}
				}//for
				
			}else{
				cout<<text[wordSeparatorNs[countWordSeparators-1]-1]<<text[Ltext-1]<<"- these are single word separator"<<endl;
			}
		}
		//cout<<"max length "<<maxL<<" has word N "<<n_of_max<<", min length "<<minL<<" has word N "<<n_of_min<<endl;
		cout<<"Last word of minimal length = "<<minL<<"is N "<<n_of_min<<". Last word of maximal length = "<<maxL<<"is N "<<n_of_max<<endl;
		cout<<"Text contains "<<count_WordsMostlyVowels<<" words having more vovels than consonants";
		cout<<" and "<<count_WordsMostlyConsonants<<" words having more consonants than vovels";
		cout<<" and "<<countWordsOfNeededLength<<" words required length";
	}
	//
	cout<<"press a key to continue"<<endl;
	getch();
	cout<<"Way by using fns of string.h"<<endl;
	 int wordLengthMin, wordLengthMax, count_w;
     //int lengthes[]={4,5,6};//above
    //int QLengthes=3;//above
     //strcpy(text,"Is this bug? No, this is feature"); //above
     char*pch=strtok(text, " .,!?");
     //int L;//above
     count_words=0;
	 count_WordsL1=0;
	 count_WordsL2=0;
	 count_WordsL3=0;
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
}

