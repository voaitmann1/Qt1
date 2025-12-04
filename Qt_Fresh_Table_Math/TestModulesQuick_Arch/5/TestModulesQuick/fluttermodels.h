#ifndef FLUTTERMODELS_H
#define FLUTTERMODELS_H

#include"mymathlib.h"


//class FlutterModels
//{
//public:
//    FlutterModels();
//};

class Flutter_IsolatedBladeNoFriction_Data{
    public:
    //Ini params
    double sigma_param,  //p 359 - dist btwn axe o'ax'l hinge et weight ebnter - ms'b ini param uz blade
           sigma_f_param, // p 356 - dist btwn focus et rigidity axis - ms'b ini param uz blade
           theta0, // p 360 angle of setting o'blade's butt => r_=min (or spec)
           d_frict,//=0.35,//frict coef, steel-steel, ob tams Lager => ms'b steel-steel rolling
           c_ctrl; //p 360 - rigidity coef o'controlling sys
    double
           here_r,
           here_r_;
    int
         profN_cur,
         profN_next,
         N_M_prev,
         N_M_next;
    //TPosInSucc M_Pos_cur, M_Pos_next;
    //double alfa_cur, alfa_next, v_cur, v_next, //no not ob es Segment()
    double
           M_cur,
           M_next;
    //segment seg_cur, seg_next;
    double gamma0_param,
           i0_param,
           dCy_dalfa,
           dCy_dalfa_next,
           dCy_dalfa_cur,
           x0_param,     // p 356 - dist btw vorn edge et rigidity center
           chi_param,//=_k, //flap compens'z val, p 366 //not chi, chi_sr, khi
           p_kr,// = sqrt(c_ctrl/I_osh),  // p. 360: proper frecuency  of krut vibrs of blade
           b_param_,
           b_param_next,
           b_param_cur,
           w_;// = w / p_kr;
    double
           c12,
           c21,
           d11, d12, d21, d22, b11, b12, b22;
    double
          c21_SubIn,//=0,
          d11_SubInt,//=0,
          d12_SubInt,//=0,
          d21_SubInt,//=0,
          d22_SubInt1,//=0,
          d22_SubInt2,//=0,
          b12_SubInt,//=0,
          b22_SubInt;//=0;
    std::vector<double>
          alfas_cur,
          alfas_next,
          Ms_cur,
          Ms_next,
          CysForMCur,
          CysForMNext,
          M_toInterp,
          Cy_toInterp,
          ReX,
          ImX;
    double CurVal;
    double
           A1,
           B1,
           B2,
           C1,
           C2,
           D1,
           D2,
           Cp4,
           Cp3,
           Cp2,
           Cp1,
           Cp0;
    double
          __lambdaI_Re[2],
          __lambdaI_Im[2],
          __lambdaII_Re[2],
          __lambdaII_Im[2],
          lambdaI_Re[2],
          lambdaI_Im[2],
          lambdaII_Re[2],
          lambdaII_Im[2];
    double
            _q1,
            _p1,
            _q2,
            _p2,
            cfL,
            cfM,
            _w_fl_cr_1,
            _w_fl_cr_2,
           _p_fl_cr_1,
           _p_fl_cr_2,
           _w_diverg;
    // f'num solv flutter o'single isol'd blade FSIB:
    double
    //system 1 (mil vol 1 #2.19),
    //Equation1 with beta"!=0, fi"==0
    fsib_C_S1E1beta2,//=1,
    fsib_C_S1E1beta1,//=d11*w,//iqv if w
    fsib_C_S1E1beta0,//=w*w,//iqv if w
    fsib_C_S1E1fi2,//=c12,
    fsib_C_S1E1fi1,//=d12*w,//iqv if w
    fsib_C_S1E1fi0,//=b12*w*w,//iqv if w
    //Equation 2 with beta"==0, fi"!=0
    fsib_C_S1E2beta2=c21,
    fsib_C_S1E2beta1=d21*w_,
    fsib_C_S1E2beta0,//=(chi_param*p_kr*p_kr+c21*w*w),//iqv qre chi_param et p_kr
    fsib_C_S1E2fi2,//=1,
    fsib_C_S1E2fi1,//=d22*w*w,
    fsib_C_S1E2fi0,//=(p_kr*p_kr+b22*w*w),
    //system 2, solv'd r'2nd derivs
    //equation beta
    fsib_C_S2Ebeta_beta2,
    fsib_C_S2Ebeta_beta1,
    fsib_C_S2Ebeta_beta0,
    fsib_C_S2Ebeta_fi2,
    fsib_C_S2Ebeta_fi1,
    fsib_C_S2Ebeta_fi0,
    //equation fi
    fsib_C_S2Efi_beta2,
    fsib_C_S2Efi_beta1,
    fsib_C_S2Efi_beta0,
    fsib_C_S2Efi_fi2,
    fsib_C_S2Efi_fi1,
    fsib_C_S2Efi_fi0;
    Flutter_IsolatedBladeNoFriction_Data();
    Flutter_IsolatedBladeNoFriction_Data(bool check);
};

double FlutIsolBldNoFr_ES2ord2Vars_d2Beta(double Beta, double WBeta, double Fi, double WFi, const Flutter_IsolatedBladeNoFriction_Data&data);
double FlutIsolBldNoFr_ESS2ord2Vars_d2Fi(double Beta, double WBeta, double Fi, double WFi, const Flutter_IsolatedBladeNoFriction_Data&data);
double FlutIsolBldNoFr_ES1ord4Vars_dWBeta();
double FlutIsolBldNoFr_ES1ord4Vars_dWFi();
double FlutIsolBldNoFr_ES1ord4Vars_dBeta();
double FlutIsolBldNoFr_ES1ord4Vars_dFi();

#endif // FLUTTERMODELS_H
