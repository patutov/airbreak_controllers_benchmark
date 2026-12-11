//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: STARPI_Legge_Controllo.h
//
// Code generated for Simulink model 'STARPI_Legge_Controllo'.
//
// Model version                  : 1.6
// Simulink Coder version         : 26.2 (R2026b) 22-May-2026
// C/C++ source code generated on : Fri Dec 11 03:37:07 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: Generic->32-bit Embedded Processor
// Code generation objectives:
//    1. Execution efficiency
//    2. MISRA CPP:2023 guidelines
// Validation result: Not run
//
#ifndef STARPI_LEGGE_CONTROLLO_H_
#define STARPI_LEGGE_CONTROLLO_H_
#include <stdbool.h>
#include <stdint.h>
#include <limits>
#include <cmath>
#include <array>
#ifndef DEFINED_TYPEDEF_FOR_STARPI_LEGGE_MISSIONE_
#define DEFINED_TYPEDEF_FOR_STARPI_LEGGE_MISSIONE_

struct STARPI_Legge_Missione
{
  float p_suolo_Pa;
  float T_suolo_K;
  float h_target_m;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_STARPI_LEGGE_STATO_
#define DEFINED_TYPEDEF_FOR_STARPI_LEGGE_STATO_

struct STARPI_Legge_Stato
{
  float h;
  float v_est;
  float v_nord;
  float v_z;
  float rho;
  float a;
  float H;
  float alfa_t;
  float m;
};

#endif

#ifndef DEFINED_TYPEDEF_FOR_STRUCT_DLK4LOHXSW7P4F91K8VI6G_
#define DEFINED_TYPEDEF_FOR_STRUCT_DLK4LOHXSW7P4F91K8VI6G_

struct struct_Dlk4LOHxSw7p4F91K8VI6G
{
  float CNa;
  std::array<float, 30> Cd_tab;
  float L_isa;
  std::array<float, 5> M_tab;
  uint16_t N_newton;
  float R_aria;
  float R_terra;
  float S;
  std::array<float, 12> a_Cd;
  std::array<float, 6> delta_tab;
  float dt_pred_1dof;
  float dt_pred_3dof;
  float g0;
  float gamma_aria;
  float h_sito;
  float p_suolo;
  float T_suolo;
  float tol_apertura_brent;
  float tol_apogeo_brent_m;
  float usa_alfa_pred;
  std::array<float, 2> vento_quote;
  std::array<float, 2> vento_x;
  std::array<float, 2> vento_y;
  float vz_min_pred;
  uint16_t iterazioni_max_brent;
  float tol_newton_m;
};

#endif

// Custom Type definition for MATLAB Function: '<S2>/Calcola apertura'
#ifndef STRUCT_SPZDXMR1ZS1MFQSZ2KDYORD_STARP_T
#define STRUCT_SPZDXMR1ZS1MFQSZ2KDYORD_STARP_T

struct sPZdxmR1zS1mFqSz2KDYoRD_STARP_T
{
  float CNa;
  std::array<float, 30> Cd_tab;
  float L_isa;
  std::array<float, 5> M_tab;
  uint16_t N_newton;
  float R_aria;
  float R_terra;
  float S;
  std::array<float, 12> a_Cd;
  std::array<float, 6> delta_tab;
  float dt_pred_1dof;
  float dt_pred_3dof;
  float g0;
  float gamma_aria;
  float h_sito;
  float p_suolo;
  float T_suolo;
  float tol_apertura_brent;
  float tol_apogeo_brent_m;
  float usa_alfa_pred;
  std::array<float, 2> vento_quote;
  std::array<float, 2> vento_x;
  std::array<float, 2> vento_y;
  float vz_min_pred;
  uint16_t iterazioni_max_brent;
  float tol_newton_m;
  float dv_pred_3dof;
};

#endif                                // STRUCT_SPZDXMR1ZS1MFQSZ2KDYORD_STARP_T

extern "C"
{
  static double rtGetInf(void);
  static float rtGetInfF(void);
  static double rtGetMinusInf(void);
  static float rtGetMinusInfF(void);
}                                      // extern "C"

extern "C"
{
  static double rtGetNaN(void);
  static float rtGetNaNF(void);
}                                      // extern "C"

extern "C"
{
  extern double rtInf;
  extern double rtMinusInf;
  extern double rtNaN;
  extern float rtInfF;
  extern float rtMinusInfF;
  extern float rtNaNF;
  static bool rtIsInf(double value);
  static bool rtIsInfF(float value);
  static bool rtIsNaN(double value);
  static bool rtIsNaNF(float value);
}                                      // extern "C"

// Class declaration for model STARPI_Legge_Controllo
namespace Airbrake
{
  class Controllore final
  {
    // public data and function members
   public:
    // Block signals and states (default storage) for system '<Root>'
    struct DW_STARPI_Legge_Controllo_T {
      float Aperturarichiestaprecedente_DST;
                                      // '<Root>/Apertura richiesta precedente'
    };

    // Constant parameters (default storage)
    struct ConstP_STARPI_Legge_Controllo_T {
      // Expression: STARPI_Legge_Parametri
      //  Referenced by: '<S2>/Calcola apertura'

      struct_Dlk4LOHxSw7p4F91K8VI6G Calcolaapertura_STARPI_Legge_Pa;
    };

    // External inputs (root inport signals with default storage)
    struct ExtU_STARPI_Legge_Controllo_T {
      STARPI_Legge_Stato stato;        // '<Root>/stato'
      STARPI_Legge_Missione missione;  // '<Root>/missione'
      float k_corpo;                   // '<Root>/k_corpo'
      float k_freno;                   // '<Root>/k_freno'
      float passo_rk4_s;               // '<Root>/passo_rk4_s'
      float passo_vz_m_s;              // '<Root>/passo_vz_m_s'
    };

    // External outputs (root outports fed by signals with default storage)
    struct ExtY_STARPI_Legge_Controllo_T {
      float delta_req;                 // '<Root>/delta_req'
      uint16_t predizioni_totali;      // '<Root>/predizioni_totali'
    };

    // Real-time Model Data Structure
    struct RT_MODEL_STARPI_Legge_Control_T {
      const char * volatile errorStatus;
      const char* getErrorStatus() const;
      void setErrorStatus(const char* const volatile aErrorStatus);
    };

    // Copy Constructor
    Controllore(Controllore const&) = delete;

    // Assignment Operator
    Controllore& operator= (Controllore const&) & = delete;

    // Move Constructor
    Controllore(Controllore &&) = delete;

    // Move Assignment Operator
    Controllore& operator= (Controllore &&) = delete;

    // Real-Time Model get method
    Controllore::RT_MODEL_STARPI_Legge_Control_T * getRTM();

    // Root inports set method
    void setExternalInputs(const ExtU_STARPI_Legge_Controllo_T
      *pExtU_STARPI_Legge_Controllo_T)
    {
      STARPI_Legge_Controllo_U = *pExtU_STARPI_Legge_Controllo_T;
    }

    // Root outports get method
    const ExtY_STARPI_Legge_Controllo_T &getExternalOutputs() const
    {
      return STARPI_Legge_Controllo_Y;
    }

    // model initialize function
    static void initialize();

    // model step function
    void step();

    // model terminate function
    static void terminate();

    // Constructor
    Controllore();

    // Destructor
    ~Controllore();

    // private data and function members
   private:
    // External inputs
    ExtU_STARPI_Legge_Controllo_T STARPI_Legge_Controllo_U;

    // External outputs
    ExtY_STARPI_Legge_Controllo_T STARPI_Legge_Controllo_Y;

    // Block states
    DW_STARPI_Legge_Controllo_T STARPI_Legge_Controllo_DW;

    // private member function(s) for subsystem '<Root>'
    float STARPI_Legge_Contro_interp1_lin(const float x[2], const float Y[2],
      float xq);
    float STARPI_Legge_Control_cd_tabella(float M, float delta, const float
      P_Cd_tab[30], const float P_M_tab[5], const float P_delta_tab[6]);
    void starpi_legge_pred_3dof_vz_anonF(float apertura, float nav_m, float
      nav_k_cd, const sPZdxmR1zS1mFqSz2KDYoRD_STARP_T *P, float k_freno, const
      float stato[3], float vz, float varargout_1[3]);
    float starpi_legge_apogeo_anonFcn3_a(float predizione_workspace_nav_h, float
      predizione_workspace_nav_v_est, float predizione_workspace_nav_v_nord,
      float predizione_workspace_nav_v_z, float predizione_workspace_nav_m,
      float predizione_workspace_nav_k_cd, const sPZdxmR1zS1mFqSz2KDYoRD_STARP_T
      *predizione_workspace_P, float predizione_workspace_k_freno, float
      obiettivo, float apertura);
    float ST_starpi_legge_apogeo_anonFcn3(float predizione_workspace_nav_h,
      float predizione_workspace_nav_v_est, float
      predizione_workspace_nav_v_nord, float predizione_workspace_nav_v_z, float
      predizione_workspace_nav_m, float predizione_workspace_nav_k_cd, const
      sPZdxmR1zS1mFqSz2KDYoRD_STARP_T *predizione_workspace_P, float
      predizione_workspace_k_freno, float obiettivo);

    // Real-Time Model
    RT_MODEL_STARPI_Legge_Control_T STARPI_Legge_Controllo_M;
  };
}

// Constant parameters (default storage)
extern const Airbrake::Controllore::ConstP_STARPI_Legge_Controllo_T
  STARPI_Legge_Controllo_ConstP;

//-
//  The generated code includes comments that allow you to trace directly
//  back to the appropriate location in the model.  The basic format
//  is <system>/block_name, where system is the system number (uniquely
//  assigned by Simulink) and block_name is the name of the block.
//
//  Use the MATLAB hilite_system command to trace the generated code back
//  to the model.  For example,
//
//  hilite_system('<S3>')    - opens system 3
//  hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
//
//  Here is the system hierarchy for this model
//
//  '<Root>' : 'STARPI_Legge_Controllo'
//  '<S1>'   : 'STARPI_Legge_Controllo/Legge di controllo apogeo'
//  '<S2>'   : 'STARPI_Legge_Controllo/Legge di controllo apogeo/M3DOF_vz'
//  '<S3>'   : 'STARPI_Legge_Controllo/Legge di controllo apogeo/M3DOF_vz/Calcola apertura'

#endif                                 // STARPI_LEGGE_CONTROLLO_H_

//
// File trailer for generated code.
//
// [EOF]
//
