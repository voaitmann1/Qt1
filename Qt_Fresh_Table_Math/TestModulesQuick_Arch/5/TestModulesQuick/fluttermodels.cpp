#include "fluttermodels.h"

//FlutterModels::FlutterModels()
//{

//}

Flutter_IsolatedBladeNoFriction_Data::Flutter_IsolatedBladeNoFriction_Data(){
   // public:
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
    double
       gamma0_param,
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
       d11,
       d12,
       d21,
       d22,
       b11,
       b12,
       b22;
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
    fsib_C_S1E1beta2=1;
    fsib_C_S1E1beta1=d11*w_,//iqv if w
    fsib_C_S1E1beta0=w_*w_,//iqv if w
    fsib_C_S1E1fi2=c12,
    fsib_C_S1E1fi1=d12*w_,//iqv if w
    fsib_C_S1E1fi0=b12*w_*w_,//iqv if w
    //Equation 2 with beta"==0, fi"!=0
    fsib_C_S1E2beta2=c21,
    fsib_C_S1E2beta1=d21*w_,
    fsib_C_S1E2beta0=(chi_param*p_kr*p_kr+c21*w_*w_),//iqv qre chi_param et p_kr
    fsib_C_S1E2fi2=1,
    fsib_C_S1E2fi1=d22*w_*w_;
    fsib_C_S1E2fi0=(p_kr*p_kr+b22*w_*w_),
    //system 2, solv'd r'2nd derivs
    //equation beta
    fsib_C_S2Ebeta_beta2,//=1,//,
    fsib_C_S2Ebeta_beta1,
    fsib_C_S2Ebeta_beta0,
    fsib_C_S2Ebeta_fi2,
    fsib_C_S2Ebeta_fi1,
    fsib_C_S2Ebeta_fi0,
    fsib_C_S2Efi_beta2,
    fsib_C_S2Efi_beta1,
    fsib_C_S2Efi_beta0,
    fsib_C_S2Efi_fi2,//=1,
    fsib_C_S2Efi_fi1,
    fsib_C_S2Efi_fi0;
    //Flutter_IsolatedBladeNoFriction_Data();
//};
}
Flutter_IsolatedBladeNoFriction_Data::Flutter_IsolatedBladeNoFriction_Data(bool check){
   double CrpS1E1, CrpS1E2, CrpS2E1, CrpS2E2;
   double _d2beta=-394, _d2fi=5, _dbeta=3, _dfi=7, _beta=-1, _fi=9;
    // public:
    //Ini params
   // double
    //    sigma_param,  //p 359 - dist btwn axe o'ax'l hinge et weight ebnter - ms'b ini param uz blade
    //    sigma_f_param, // p 356 - dist btwn focus et rigidity axis - ms'b ini param uz blade
    //    theta0, // p 360 angle of setting o'blade's butt => r_=min (or spec)
    //    d_frict,//=0.35,//frict coef, steel-steel, ob tams Lager => ms'b steel-steel rolling
    //    c_ctrl; //p 360 - rigidity coef o'controlling sys
   // double
    //   here_r,
    //   here_r_;
    //int
    // profN_cur,
    // profN_next,
    // N_M_prev,
    // N_M_next;
    //TPosInSucc M_Pos_cur, M_Pos_next;
    //double alfa_cur, alfa_next, v_cur, v_next, //no not ob es Segment()
    //double
    // M_cur,
    //  M_next;
    //segment seg_cur, seg_next;
    //vvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvvv
   // double
    // gamma0_param,
     //  i0_param,
     // dCy_dalfa,
    //  dCy_dalfa_next,
     //  dCy_dalfa_cur,
     //  x0_param,     // p 356 - dist btw vorn edge et rigidity center
       chi_param=441.75;//-883.5;//=_k, //flap compens'z val, p 366 //not chi, chi_sr, khi
      p_kr=-2;// = sqrt(c_ctrl/I_osh),  // p. 360: proper frecuency  of krut vibrs of blade
     //  b_param_,
     //  b_param_next,
     //  b_param_cur,
       w_=2;// = w / p_kr;
    //double
       c12=4;
       c21=-5;
       d11=1;
       d12=6;
       d21=-6;
       d22=-3;
       b11=10000000000000;
       b12=8;
       b22=-4;
    //^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^
    //double
    //  c21_SubIn,//=0,
    //  d11_SubInt,//=0,
    //  d12_SubInt,//=0,
    //  d21_SubInt,//=0,
    //  d22_SubInt1,//=0,
    //  d22_SubInt2,//=0,
    //  b12_SubInt,//=0,
    //  b22_SubInt;//=0;
    //std::vector<double>
    //  alfas_cur,
    //  alfas_next,
    //  Ms_cur,
    //  Ms_next,
    //  CysForMCur,
    //  CysForMNext,
    //  M_toInterp,
    //  Cy_toInterp,
    //  ReX,
    //  ImX;
    //double CurVal;
    //double
    //   A1,
    //   B1,
    //   B2,
    //   C1,
    //   C2,
    //   D1,
    //   D2,
    //   Cp4,
    //   Cp3,
    //   Cp2,
    //   Cp1,
    //   Cp0;
    //double
    //__lambdaI_Re[2],
    // __lambdaI_Im[2],
    // __lambdaII_Re[2],
    // __lambdaII_Im[2],
    // lambdaI_Re[2],
    // lambdaI_Im[2],
    // lambdaII_Re[2],
    //lambdaII_Im[2];
    //double
    //   _q1,
   //   _p1,
   //    _q2,
   //    _p2,
   //   cfL,
   //    cfM,
   //    _w_fl_cr_1,
   //    _w_fl_cr_2,
   //   _p_fl_cr_1,
   //   _p_fl_cr_2,
   //  _w_diverg;
    // f'num solv flutter o'single isol'd blade FSIB:
    //double
    //system 1 (mil vol 1 #2.19),
    //Equation1 with beta"!=0, fi"==0
    std::cout<<"Equation1 with beta''!=0, fi''==0 "<<std::endl;
    fsib_C_S1E1beta2=1;//=1;//=1,
    std::cout<<"fsib_C_S1E1beta2=1= "<<fsib_C_S1E1beta2<<std::endl;
    fsib_C_S1E1beta1=d11*w_;//iqv if w //2
    std::cout<<"fsib_C_S1E1beta1=2= "<<fsib_C_S1E1beta1<<std::endl;
    fsib_C_S1E1beta0=w_*w_;//iqv if w //4
    std::cout<<"fsib_C_S1E1beta0=4= "<<fsib_C_S1E1beta0<<std::endl;
    fsib_C_S1E1fi2=c12;//4
    std::cout<<"fsib_C_S1E1fi2=4= "<<fsib_C_S1E1fi2<<std::endl;
    fsib_C_S1E1fi1=d12*w_,//iqv if w //12
    std::cout<<"fsib_C_S1E1fi1=12= "<<fsib_C_S1E1fi1<<std::endl;
    fsib_C_S1E1fi0=b12*w_*w_;//iqv if w //32
    std::cout<<"fsib_C_S1E1fi0=32= "<<fsib_C_S1E1fi0<<std::endl;
    //Equation 2 with beta"==0, fi"!=0
    std::cout<<"Equation2 with fi''!=0, beta''==0"<<std::endl;
    fsib_C_S1E2beta2=c21;//-5
    std::cout<<"fsib_C_S1E2beta2=-5= "<<fsib_C_S1E2beta2<<std::endl;
    fsib_C_S1E2beta1=d21*w_;//-12
    std::cout<<"fsib_C_S1E2beta1=-12= "<<fsib_C_S1E2beta1<<std::endl;
    fsib_C_S1E2beta0=(chi_param*p_kr*p_kr + c21*w_*w_);//1747//iqv qre chi_param et p_kr
    std::cout<<"fsib_C_S1E2beta0=1747= "<<fsib_C_S1E2beta0<<std::endl;
    fsib_C_S1E2fi2=1;
    std::cout<<"fsib_C_S1E2fi2=1= "<<fsib_C_S1E2fi2<<std::endl;
    fsib_C_S1E2fi1=d22*w_*w_;//-12
    std::cout<<"fsib_C_S1E2fi1=-12= "<<fsib_C_S1E2fi1<<std::endl;
    fsib_C_S1E2fi0=(p_kr*p_kr+b22*w_*w_);//-12
    std::cout<<"fsib_C_S1E2fi0=-12= "<<fsib_C_S1E2fi0<<std::endl;
    //
    CrpS1E1= fsib_C_S1E1beta2*_d2beta + fsib_C_S1E1beta1*_dbeta + fsib_C_S1E1beta0*_beta + fsib_C_S1E1beta1*_dbeta + fsib_C_S1E1beta0*_beta;
    //
    //system 2, solv'd r'2nd derivs
    //equation beta
    fsib_C_S2Ebeta_beta2;
    fsib_C_S2Ebeta_beta1;
    fsib_C_S2Ebeta_beta0;
    fsib_C_S2Ebeta_fi2;
    fsib_C_S2Ebeta_fi0;
    //equation fi
    fsib_C_S2Efi_beta2=1;
    fsib_C_S2Efi_beta1;
    fsib_C_S2Efi_beta0;
    fsib_C_S2Efi_fi2;
    fsib_C_S2Efi_fi0;
    //Flutter_IsolatedBladeNoFriction_Data();
//};
}
