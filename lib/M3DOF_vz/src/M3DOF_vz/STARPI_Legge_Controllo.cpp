//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: STARPI_Legge_Controllo.cpp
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
#include "STARPI_Legge_Controllo.h"
#include <cmath>
#include <cstring>
#include <array>
#include <stdint.h>
#include <stdbool.h>
#include <limits>

extern "C"
{
  double rtNaN { -std::numeric_limits<double>::quiet_NaN() };

  double rtInf { std::numeric_limits<double>::infinity() };

  double rtMinusInf { -std::numeric_limits<double>::infinity() };

  float rtNaNF { -std::numeric_limits<float>::quiet_NaN() };

  float rtInfF { std::numeric_limits<float>::infinity() };

  float rtMinusInfF { -std::numeric_limits<float>::infinity() };
}

extern "C"
{
  // Return rtInf needed by the generated code.
  static double rtGetInf(void)
  {
    return rtInf;
  }

  // Get rtInfF needed by the generated code.
  static float rtGetInfF(void)
  {
    return rtInfF;
  }

  // Return rtMinusInf needed by the generated code.
  static double rtGetMinusInf(void)
  {
    return rtMinusInf;
  }

  // Return rtMinusInfF needed by the generated code.
  static float rtGetMinusInfF(void)
  {
    return rtMinusInfF;
  }
}

extern "C"
{
  // Return rtNaN needed by the generated code.
  static double rtGetNaN(void)
  {
    return rtNaN;
  }

  // Return rtNaNF needed by the generated code.
  static float rtGetNaNF(void)
  {
    return rtNaNF;
  }
}

extern "C"
{
  // Test if value is infinite
  static bool rtIsInf(double value)
  {
    return std::isinf(value);
  }

  // Test if single-precision value is infinite
  static bool rtIsInfF(float value)
  {
    return std::isinf(value);
  }

  // Test if value is not a number
  static bool rtIsNaN(double value)
  {
    return std::isnan(value);
  }

  // Test if single-precision value is not a number
  static bool rtIsNaNF(float value)
  {
    return std::isnan(value);
  }
}

namespace Airbrake
{
  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::STARPI_Legge_Contro_interp1_lin(const float x[2], const
    float Y[2], float xq)
  {
    float y;
    if (xq <= x[0]) {
      y = Y[0];
    } else if (xq >= x[1]) {
      y = Y[1];
    } else {
      y = (((xq - x[0]) / (x[1] - x[0])) * (Y[1] - Y[0])) + Y[0];
    }

    return y;
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::STARPI_Legge_Control_cd_tabella(float M, float delta, const
    float P_Cd_tab[30], const float P_M_tab[5], const float P_delta_tab[6])
  {
    int32_t i;
    int32_t j;
    M = std::fmin(std::fmax(M, P_M_tab[0]), P_M_tab[4]);
    delta = std::fmin(std::fmax(delta, 0.0F), 1.0F);
    i = 1;
    while ((i < static_cast<int8_t>(4)) && (P_M_tab[i] < M)) {
      i += static_cast<int32_t>(1);
    }

    j = 1;
    while ((j < static_cast<int8_t>(5)) && (P_delta_tab[j] < delta)) {
      j += static_cast<int32_t>(1);
    }

    float r;
    float s;
    int32_t Cd0_tmp;
    s = P_M_tab[i - static_cast<int32_t>(1)];
    s = (M - s) / (P_M_tab[i] - s);
    r = P_delta_tab[j - static_cast<int32_t>(1)];
    r = (delta - r) / (P_delta_tab[j] - r);
    Cd0_tmp = ((j - static_cast<int32_t>(1)) * static_cast<int32_t>(5)) + i;
    i += static_cast<int32_t>(5) * j;
    return (((1.0F - s) * (1.0F - r)) * P_Cd_tab[Cd0_tmp - static_cast<int32_t>
            (1)]) + (((1.0F - r) * s) * P_Cd_tab[Cd0_tmp]) + (((1.0F - s) * r) *
      P_Cd_tab[i - static_cast<int32_t>(1)]) + ((s * r) * P_Cd_tab[i]);
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  void Controllore::starpi_legge_pred_3dof_vz_anonF(float apertura, float nav_m,
    float nav_k_cd, const sPZdxmR1zS1mFqSz2KDYoRD_STARP_T *P, float k_freno,
    const float stato[3], float vz, float varargout_1[3])
  {
    std::array<float, 3> v_rel;
    float V;
    float absxk;
    float scale;
    float t;
    float tmp;
    float tmp_0;
    float u0;
    float u1;
    int32_t exitg1;
    int32_t k;
    v_rel[0] = stato[1] - STARPI_Legge_Contro_interp1_lin(&P->vento_quote[0],
      &P->vento_x[0], stato[0]);
    v_rel[1] = stato[2] - STARPI_Legge_Contro_interp1_lin(&P->vento_quote[0],
      &P->vento_y[0], stato[0]);
    v_rel[2] = vz;
    scale = 1.2924697E-26F;
    absxk = std::abs(v_rel[0]);
    if (absxk > 1.2924697E-26F) {
      V = 1.0F;
      scale = absxk;
    } else {
      t = absxk / 1.2924697E-26F;
      V = t * t;
    }

    absxk = std::abs(v_rel[1]);
    if (absxk > scale) {
      t = scale / absxk;
      V = ((V * t) * t) + 1.0F;
      scale = absxk;
    } else {
      t = absxk / scale;
      V += t * t;
    }

    absxk = std::abs(vz);
    if (absxk > scale) {
      t = scale / absxk;
      V = ((V * t) * t) + 1.0F;
      scale = absxk;
    } else {
      t = absxk / scale;
      V += t * t;
    }

    V = scale * std::sqrt(V);
    if (std::isnan(V)) {
      k = 0;
      do {
        exitg1 = 0;
        if (k < static_cast<int8_t>(3)) {
          if (std::isnan(v_rel[k])) {
            exitg1 = 1;
          } else {
            k += static_cast<int32_t>(1);
          }
        } else {
          V = (rtInfF);
          exitg1 = 1;
        }
      } while (exitg1 == static_cast<int8_t>(0));
    }

    scale = P->T_suolo - (P->L_isa * stato[0]);
    absxk = V / std::sqrt((P->gamma_aria * P->R_aria) * scale);
    if (nav_k_cd == k_freno) {
      t = nav_k_cd * STARPI_Legge_Control_cd_tabella(absxk, apertura, &P->
        Cd_tab[0], &P->M_tab[0], &P->delta_tab[0]);
    } else {
      t = STARPI_Legge_Control_cd_tabella(absxk, 0.0F, &P->Cd_tab[0], &P->M_tab
        [0], &P->delta_tab[0]);
      t = ((STARPI_Legge_Control_cd_tabella(absxk, apertura, &P->Cd_tab[0],
             &P->M_tab[0], &P->delta_tab[0]) - t) * k_freno) + (nav_k_cd * t);
    }

    absxk = P->R_terra / (P->h_sito + stato[0] + P->R_terra);
    u0 = scale / P->T_suolo;
    u1 = P->g0 / (P->R_aria * P->L_isa);
    if (std::isnan(u0) || std::isnan(u1)) {
      u0 = (rtNaNF);
    } else {
      tmp = std::abs(u0);
      tmp_0 = std::abs(u1);
      if (std::isinf(u1)) {
        if (tmp == 1.0F) {
          u0 = 1.0F;
        } else if (tmp > 1.0F) {
          if (u1 > 0.0F) {
            u0 = (rtInfF);
          } else {
            u0 = 0.0F;
          }
        } else if (u1 > 0.0F) {
          u0 = 0.0F;
        } else {
          u0 = (rtInfF);
        }
      } else if (tmp_0 == 0.0F) {
        u0 = 1.0F;
      } else if (tmp_0 == 1.0F) {
        if (!(u1 > 0.0F)) {
          u0 = 1.0F / u0;
        }
      } else if (u1 == 2.0F) {
        u0 *= u0;
      } else if ((u1 == 0.5F) && (u0 >= 0.0F)) {
        u0 = std::sqrt(u0);
      } else if ((u0 < 0.0F) && (u1 > std::floor(u1))) {
        u0 = (rtNaNF);
      } else {
        u0 = std::pow(u0, u1);
      }
    }

    V = -(((((((P->p_suolo * u0) / (P->R_aria * scale)) * 0.5F) * P->S) * t) * V)
          / nav_m);
    v_rel[0] *= V;
    v_rel[1] *= V;
    scale = (V * vz) - ((absxk * absxk) * P->g0);
    varargout_1[0] = vz / scale;
    varargout_1[1] = v_rel[0] / scale;
    varargout_1[2] = v_rel[1] / scale;
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::starpi_legge_apogeo_anonFcn3_a(float
    predizione_workspace_nav_h, float predizione_workspace_nav_v_est, float
    predizione_workspace_nav_v_nord, float predizione_workspace_nav_v_z, float
    predizione_workspace_nav_m, float predizione_workspace_nav_k_cd, const
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T *predizione_workspace_P, float
    predizione_workspace_k_freno, float obiettivo, float apertura)
  {
    std::array<bool, 3> c;
    std::array<bool, 3> d;
    std::array<float, 3> k1;
    std::array<float, 3> k2;
    std::array<float, 3> k3;
    std::array<float, 3> tmp;
    std::array<float, 3> x;
    std::array<float, 3> x_0;
    float b_varargout_1;
    float dv;
    float fine;
    float mezzo;
    float n;
    float passo;
    float varargout_1;
    float vz;
    int32_t exitg1;
    int32_t i;
    int32_t k;
    bool y;
    b_varargout_1 = (rtNaNF);
    if (!std::isinf(predizione_workspace_P->dv_pred_3dof) && !std::isnan
        (predizione_workspace_P->dv_pred_3dof) &&
        !(predizione_workspace_P->dv_pred_3dof <= 0.0F)) {
      if (predizione_workspace_nav_v_z <= 0.0F) {
        b_varargout_1 = predizione_workspace_nav_h;
      } else {
        n = std::fmax(std::ceil(predizione_workspace_nav_v_z /
          predizione_workspace_P->dv_pred_3dof), 1.0F);
        if (n < 2.1474836E+9F) {
          dv = -predizione_workspace_nav_v_z / n;
          x[0] = predizione_workspace_nav_h;
          x[1] = predizione_workspace_nav_v_est;
          x[2] = predizione_workspace_nav_v_nord;
          i = 0;
          do {
            exitg1 = 0;
            if (i <= (static_cast<int32_t>(n) - static_cast<int32_t>(1))) {
              vz = ((static_cast<float>(i) + 1.0F - 1.0F) * dv) +
                predizione_workspace_nav_v_z;
              if ((static_cast<float>(i) + 1.0F) == n) {
                fine = 0.0F;
              } else {
                fine = ((static_cast<float>(i) + 1.0F) * dv) +
                  predizione_workspace_nav_v_z;
              }

              passo = fine - vz;
              mezzo = (vz + fine) / 2.0F;
              starpi_legge_pred_3dof_vz_anonF(apertura,
                predizione_workspace_nav_m, predizione_workspace_nav_k_cd,
                predizione_workspace_P, predizione_workspace_k_freno, &x[0], vz,
                &k1[0]);
              vz = passo / 2.0F;
              x_0[0] = (vz * k1[0]) + x[0];
              x_0[1] = (vz * k1[1]) + x[1];
              x_0[2] = (vz * k1[2]) + x[2];
              starpi_legge_pred_3dof_vz_anonF(apertura,
                predizione_workspace_nav_m, predizione_workspace_nav_k_cd,
                predizione_workspace_P, predizione_workspace_k_freno, &x_0[0],
                mezzo, &k2[0]);
              x_0[0] = (vz * k2[0]) + x[0];
              x_0[1] = (vz * k2[1]) + x[1];
              x_0[2] = (vz * k2[2]) + x[2];
              starpi_legge_pred_3dof_vz_anonF(apertura,
                predizione_workspace_nav_m, predizione_workspace_nav_k_cd,
                predizione_workspace_P, predizione_workspace_k_freno, &x_0[0],
                mezzo, &k3[0]);
              mezzo = passo / 6.0F;
              x_0[0] = (passo * k3[0]) + x[0];
              x_0[1] = (passo * k3[1]) + x[1];
              x_0[2] = (passo * k3[2]) + x[2];
              starpi_legge_pred_3dof_vz_anonF(apertura,
                predizione_workspace_nav_m, predizione_workspace_nav_k_cd,
                predizione_workspace_P, predizione_workspace_k_freno, &x_0[0],
                fine, &tmp[0]);
              vz = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) * mezzo)
                + x[0];
              x[0] = vz;
              c[0] = !std::isinf(vz);
              d[0] = !std::isnan(vz);
              vz = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) * mezzo)
                + x[1];
              x[1] = vz;
              c[1] = !std::isinf(vz);
              d[1] = !std::isnan(vz);
              vz = (((2.0F * k2[2]) + k1[2] + (2.0F * k3[2]) + tmp[2]) * mezzo)
                + x[2];
              x[2] = vz;
              c[2] = !std::isinf(vz);
              d[2] = !std::isnan(vz);
              y = true;
              k = 0;
              while (k < static_cast<int8_t>(3)) {
                if (!c[k] || !d[k]) {
                  y = false;
                  break;
                } else {
                  k += static_cast<int32_t>(1);
                }
              }

              if (!y) {
                exitg1 = 1;
              } else {
                i += static_cast<int32_t>(1);
              }
            } else {
              b_varargout_1 = x[0];
              exitg1 = 1;
            }
          } while (exitg1 == static_cast<int8_t>(0));
        }
      }
    }

    varargout_1 = b_varargout_1 - obiettivo;
    return varargout_1;
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::ST_starpi_legge_apogeo_anonFcn3(float
    predizione_workspace_nav_h, float predizione_workspace_nav_v_est, float
    predizione_workspace_nav_v_nord, float predizione_workspace_nav_v_z, float
    predizione_workspace_nav_m, float predizione_workspace_nav_k_cd, const
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T *predizione_workspace_P, float
    predizione_workspace_k_freno, float obiettivo)
  {
    std::array<bool, 3> c;
    std::array<bool, 3> d;
    std::array<float, 3> k1;
    std::array<float, 3> k2;
    std::array<float, 3> k3;
    std::array<float, 3> tmp;
    std::array<float, 3> x;
    std::array<float, 3> x_0;
    float b_varargout_1;
    float dv;
    float fine;
    float mezzo;
    float n;
    float passo;
    float varargout_1;
    float vz;
    int32_t exitg1;
    int32_t i;
    int32_t k;
    bool y;
    b_varargout_1 = (rtNaNF);
    if (!std::isinf(predizione_workspace_P->dv_pred_3dof) && !std::isnan
        (predizione_workspace_P->dv_pred_3dof) &&
        !(predizione_workspace_P->dv_pred_3dof <= 0.0F)) {
      if (predizione_workspace_nav_v_z <= 0.0F) {
        b_varargout_1 = predizione_workspace_nav_h;
      } else {
        n = std::fmax(std::ceil(predizione_workspace_nav_v_z /
          predizione_workspace_P->dv_pred_3dof), 1.0F);
        if (n < 2.1474836E+9F) {
          dv = -predizione_workspace_nav_v_z / n;
          x[0] = predizione_workspace_nav_h;
          x[1] = predizione_workspace_nav_v_est;
          x[2] = predizione_workspace_nav_v_nord;
          i = 0;
          do {
            exitg1 = 0;
            if (i <= (static_cast<int32_t>(n) - static_cast<int32_t>(1))) {
              vz = ((static_cast<float>(i) + 1.0F - 1.0F) * dv) +
                predizione_workspace_nav_v_z;
              if ((static_cast<float>(i) + 1.0F) == n) {
                fine = 0.0F;
              } else {
                fine = ((static_cast<float>(i) + 1.0F) * dv) +
                  predizione_workspace_nav_v_z;
              }

              passo = fine - vz;
              mezzo = (vz + fine) / 2.0F;
              starpi_legge_pred_3dof_vz_anonF(0.0F, predizione_workspace_nav_m,
                predizione_workspace_nav_k_cd, predizione_workspace_P,
                predizione_workspace_k_freno, &x[0], vz, &k1[0]);
              vz = passo / 2.0F;
              x_0[0] = (vz * k1[0]) + x[0];
              x_0[1] = (vz * k1[1]) + x[1];
              x_0[2] = (vz * k1[2]) + x[2];
              starpi_legge_pred_3dof_vz_anonF(0.0F, predizione_workspace_nav_m,
                predizione_workspace_nav_k_cd, predizione_workspace_P,
                predizione_workspace_k_freno, &x_0[0], mezzo, &k2[0]);
              x_0[0] = (vz * k2[0]) + x[0];
              x_0[1] = (vz * k2[1]) + x[1];
              x_0[2] = (vz * k2[2]) + x[2];
              starpi_legge_pred_3dof_vz_anonF(0.0F, predizione_workspace_nav_m,
                predizione_workspace_nav_k_cd, predizione_workspace_P,
                predizione_workspace_k_freno, &x_0[0], mezzo, &k3[0]);
              mezzo = passo / 6.0F;
              x_0[0] = (passo * k3[0]) + x[0];
              x_0[1] = (passo * k3[1]) + x[1];
              x_0[2] = (passo * k3[2]) + x[2];
              starpi_legge_pred_3dof_vz_anonF(0.0F, predizione_workspace_nav_m,
                predizione_workspace_nav_k_cd, predizione_workspace_P,
                predizione_workspace_k_freno, &x_0[0], fine, &tmp[0]);
              vz = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) * mezzo)
                + x[0];
              x[0] = vz;
              c[0] = !std::isinf(vz);
              d[0] = !std::isnan(vz);
              vz = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) * mezzo)
                + x[1];
              x[1] = vz;
              c[1] = !std::isinf(vz);
              d[1] = !std::isnan(vz);
              vz = (((2.0F * k2[2]) + k1[2] + (2.0F * k3[2]) + tmp[2]) * mezzo)
                + x[2];
              x[2] = vz;
              c[2] = !std::isinf(vz);
              d[2] = !std::isnan(vz);
              y = true;
              k = 0;
              while (k < static_cast<int8_t>(3)) {
                if (!c[k] || !d[k]) {
                  y = false;
                  break;
                } else {
                  k += static_cast<int32_t>(1);
                }
              }

              if (!y) {
                exitg1 = 1;
              } else {
                i += static_cast<int32_t>(1);
              }
            } else {
              b_varargout_1 = x[0];
              exitg1 = 1;
            }
          } while (exitg1 == static_cast<int8_t>(0));
        }
      }
    }

    varargout_1 = b_varargout_1 - obiettivo;
    return varargout_1;
  }
}

namespace Airbrake
{
  // Model step function
  void Controllore::step()
  {
    std::array<float, 6> b_x;
    std::array<bool, 6> d;
    std::array<bool, 6> e;
    std::array<bool, 3> g;
    std::array<bool, 3> h;
    std::array<float, 3> k1;
    std::array<float, 3> k2;
    std::array<float, 3> k3;
    std::array<float, 3> tmp;
    std::array<float, 3> x;
    std::array<float, 3> x_0;
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T expl_temp;
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T expl_temp_0;
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T expl_temp_1;
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T expl_temp_2;
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T expl_temp_3;
    sPZdxmR1zS1mFqSz2KDYoRD_STARP_T expl_temp_4;
    float P_T_suolo;
    float P_dv_pred_3dof;
    float a;
    float b;
    float b_mezzo;
    float b_passo;
    float b_x_0;
    float dv;
    float f;
    float fa;
    float fine;
    float n;
    float r;
    float residuo_workspace_predizione__0;
    float residuo_workspace_predizione_wo;
    float rtb_delta_req;
    float s;
    float vz;
    int32_t b_k;
    int32_t exitg2;
    int32_t exponent;
    int32_t k;
    uint16_t i;
    uint16_t iterazioni;
    bool y;

    // MATLAB Function: '<S2>/Calcola apertura' incorporates:
    //   Constant: '<S2>/Passo massimo vz'
    //   Inport: '<Root>/passo_vz_m_s'
    //   UnitDelay: '<Root>/Apertura richiesta precedente'
    //
    //  Block description for '<S2>/Passo massimo vz':
    //   Decremento massimo di velocita verticale in m/s.
    //
    //  Block description for '<Root>/passo_vz_m_s':
    //   Passo massimo in m/s. Zero usa il valore della costante in M3DOF_vz.

    b = STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST;
    if (STARPI_Legge_Controllo_U.passo_vz_m_s == 0.0F) {
      P_dv_pred_3dof = 8.0F;
    } else {
      P_dv_pred_3dof = STARPI_Legge_Controllo_U.passo_vz_m_s;
    }

    rtb_delta_req = (rtNaNF);

    // Outport: '<Root>/predizioni_totali' incorporates:
    //   MATLAB Function: '<S2>/Calcola apertura'

    STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>(0U);

    // MATLAB Function: '<S2>/Calcola apertura' incorporates:
    //   Inport: '<Root>/k_corpo'
    //   Inport: '<Root>/k_freno'
    //   Inport: '<Root>/missione'
    //   Inport: '<Root>/stato'
    //   UnitDelay: '<Root>/Apertura richiesta precedente'

    b_x[0] = STARPI_Legge_Controllo_U.stato.h;
    b_x[1] = STARPI_Legge_Controllo_U.stato.v_z;
    b_x[2] = STARPI_Legge_Controllo_U.stato.m;
    b_x[3] = STARPI_Legge_Controllo_U.missione.h_target_m;
    b_x[4] = STARPI_Legge_Controllo_U.k_corpo;
    b_x[5] = STARPI_Legge_Controllo_U.k_freno;
    for (b_k = 0; b_k < static_cast<int8_t>(6); b_k += static_cast<int32_t>(1))
    {
      b_x_0 = b_x[b_k];
      d[b_k] = !std::isinf(b_x_0);
      e[b_k] = !std::isnan(b_x_0);
    }

    y = true;
    k = 0;
    while (k < static_cast<int8_t>(6)) {
      if (!d[k] || !e[k]) {
        y = false;
        break;
      } else {
        k += static_cast<int32_t>(1);
      }
    }

    if (y && !(STARPI_Legge_Controllo_U.stato.m <= 0.0F) &&
        !(STARPI_Legge_Controllo_U.k_corpo < 0.0F) &&
        !(STARPI_Legge_Controllo_U.k_freno < 0.0F)) {
      if (STARPI_Legge_Controllo_U.stato.v_z <= 0.0F) {
        rtb_delta_req = 0.0F;
      } else {
        b_x_0 = STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
        P_T_suolo = STARPI_Legge_Controllo_U.missione.T_suolo_K;
        residuo_workspace_predizione_wo = STARPI_Legge_Controllo_U.stato.v_z;
        residuo_workspace_predizione__0 = STARPI_Legge_Controllo_U.stato.m;
        if (std::isinf(STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST)
            || std::isnan
            (STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST)) {
          b = 0.0F;
        } else if ((STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST <
                    0.0F) ||
                   (STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST >
                    1.0F)) {
          b = 0.0F;
        } else {
          // no actions
        }

        if (STARPI_Legge_Controllo_U.k_freno == 0.0F) {
          expl_temp_2.dv_pred_3dof = P_dv_pred_3dof;
          expl_temp_2.tol_newton_m = 0.001F;
          expl_temp_2.iterazioni_max_brent = static_cast<uint16_t>(13U);
          expl_temp_2.vz_min_pred = 8.0F;
          expl_temp_2.vento_y[0] = -1.2279612F;
          expl_temp_2.vento_x[0] = -4.01648F;
          expl_temp_2.vento_quote[0] = 0.0F;
          expl_temp_2.vento_y[1] = -1.2279612F;
          expl_temp_2.vento_x[1] = -4.01648F;
          expl_temp_2.vento_quote[1] = 10000.0F;
          expl_temp_2.usa_alfa_pred = 0.0F;
          expl_temp_2.tol_apogeo_brent_m = 0.1F;
          expl_temp_2.tol_apertura_brent = 1.0E-6F;
          expl_temp_2.T_suolo = STARPI_Legge_Controllo_U.missione.T_suolo_K;
          expl_temp_2.p_suolo = STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
          expl_temp_2.h_sito = 145.0F;
          expl_temp_2.gamma_aria = 1.4F;
          expl_temp_2.g0 = 9.80665F;
          expl_temp_2.dt_pred_3dof = 0.2F;
          expl_temp_2.dt_pred_1dof = 0.2F;
          for (b_k = 0; b_k < static_cast<int8_t>(6); b_k += static_cast<int32_t>
               (1)) {
            expl_temp_2.delta_tab[b_k] =
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [b_k];
          }

          for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
               static_cast<int32_t>(1)) {
            expl_temp_2.a_Cd[b_k] =
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd[
              b_k];
          }

          expl_temp_2.S = 0.017436625F;
          expl_temp_2.R_terra = 6.371E+6F;
          expl_temp_2.R_aria = 287.053F;
          expl_temp_2.N_newton = static_cast<uint16_t>(10U);
          for (b_k = 0; b_k < static_cast<int8_t>(5); b_k += static_cast<int32_t>
               (1)) {
            expl_temp_2.M_tab[b_k] =
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [b_k];
          }

          expl_temp_2.L_isa = 0.0065F;
          (void)std::memcpy(&expl_temp_2.Cd_tab[0],
                            &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                            [0], static_cast<size_t>(static_cast<uint32_t>(
            static_cast<uint32_t>(30U) * sizeof(float))));
          expl_temp_2.CNa = 9.5F;
          f = ST_starpi_legge_apogeo_anonFcn3(STARPI_Legge_Controllo_U.stato.h,
            STARPI_Legge_Controllo_U.stato.v_est,
            STARPI_Legge_Controllo_U.stato.v_nord,
            STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.m,
            STARPI_Legge_Controllo_U.k_corpo, &expl_temp_2,
            STARPI_Legge_Controllo_U.k_freno,
            STARPI_Legge_Controllo_U.missione.h_target_m);

          // Outport: '<Root>/predizioni_totali'
          STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>(1U);
          if (!std::isinf(f) && !std::isnan(f)) {
            rtb_delta_req = (f > 0.0F) ? 1.0F : 0.0F;
          }
        } else {
          expl_temp_2.dv_pred_3dof = P_dv_pred_3dof;
          expl_temp_2.tol_newton_m = 0.001F;
          expl_temp_2.iterazioni_max_brent = static_cast<uint16_t>(13U);
          expl_temp_2.vz_min_pred = 8.0F;
          expl_temp_2.vento_y[0] = -1.2279612F;
          expl_temp_2.vento_x[0] = -4.01648F;
          expl_temp_2.vento_quote[0] = 0.0F;
          expl_temp_2.vento_y[1] = -1.2279612F;
          expl_temp_2.vento_x[1] = -4.01648F;
          expl_temp_2.vento_quote[1] = 10000.0F;
          expl_temp_2.usa_alfa_pred = 0.0F;
          expl_temp_2.tol_apogeo_brent_m = 0.1F;
          expl_temp_2.tol_apertura_brent = 1.0E-6F;
          expl_temp_2.T_suolo = STARPI_Legge_Controllo_U.missione.T_suolo_K;
          expl_temp_2.p_suolo = STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
          expl_temp_2.h_sito = 145.0F;
          expl_temp_2.gamma_aria = 1.4F;
          expl_temp_2.g0 = 9.80665F;
          expl_temp_2.dt_pred_3dof = 0.2F;
          expl_temp_2.dt_pred_1dof = 0.2F;
          for (b_k = 0; b_k < static_cast<int8_t>(6); b_k += static_cast<int32_t>
               (1)) {
            expl_temp_2.delta_tab[b_k] =
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [b_k];
          }

          for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
               static_cast<int32_t>(1)) {
            expl_temp_2.a_Cd[b_k] =
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd[
              b_k];
          }

          expl_temp_2.S = 0.017436625F;
          expl_temp_2.R_terra = 6.371E+6F;
          expl_temp_2.R_aria = 287.053F;
          expl_temp_2.N_newton = static_cast<uint16_t>(10U);
          for (b_k = 0; b_k < static_cast<int8_t>(5); b_k += static_cast<int32_t>
               (1)) {
            expl_temp_2.M_tab[b_k] =
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [b_k];
          }

          expl_temp_2.L_isa = 0.0065F;
          (void)std::memcpy(&expl_temp_2.Cd_tab[0],
                            &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                            [0], static_cast<size_t>(static_cast<uint32_t>(
            static_cast<uint32_t>(30U) * sizeof(float))));
          expl_temp_2.CNa = 9.5F;
          f = starpi_legge_apogeo_anonFcn3_a(STARPI_Legge_Controllo_U.stato.h,
            STARPI_Legge_Controllo_U.stato.v_est,
            STARPI_Legge_Controllo_U.stato.v_nord,
            STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.m,
            STARPI_Legge_Controllo_U.k_corpo, &expl_temp_2,
            STARPI_Legge_Controllo_U.k_freno,
            STARPI_Legge_Controllo_U.missione.h_target_m, b);

          // Outport: '<Root>/predizioni_totali'
          STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>(1U);
          if (!std::isinf(f) && !std::isnan(f)) {
            if (((b == 0.0F) && (f <= 0.0F)) || ((b == 1.0F) && (f > 0.0F))) {
              rtb_delta_req = b;
            } else if ((b > 0.0F) && (b < 1.0F) && (std::abs(f) <= 0.1F)) {
              rtb_delta_req = b;
            } else {
              if (f > 0.0F) {
                a = b;
                fa = f;
                b = 1.0F;
                f = (rtNaNF);
                if (!std::isinf(P_dv_pred_3dof) && !std::isnan(P_dv_pred_3dof) &&
                    !(P_dv_pred_3dof <= 0.0F)) {
                  if (STARPI_Legge_Controllo_U.stato.v_z <= 0.0F) {
                    f = STARPI_Legge_Controllo_U.stato.h;
                  } else {
                    n = std::fmax(std::ceil(STARPI_Legge_Controllo_U.stato.v_z /
                      P_dv_pred_3dof), 1.0F);
                    if (n < 2.1474836E+9F) {
                      dv = -STARPI_Legge_Controllo_U.stato.v_z / n;
                      x[0] = STARPI_Legge_Controllo_U.stato.h;
                      x[1] = STARPI_Legge_Controllo_U.stato.v_est;
                      x[2] = STARPI_Legge_Controllo_U.stato.v_nord;
                      k = 0;
                      if ((static_cast<int32_t>(n) - static_cast<int32_t>(1)) >=
                          static_cast<int8_t>(0)) {
                        for (b_k = 0; b_k < static_cast<int8_t>(6); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_3.delta_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_3.a_Cd[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(5); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_3.M_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                            [b_k];
                        }

                        (void)std::memcpy(&expl_temp_3.Cd_tab[0],
                                          &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                                          [0], static_cast<size_t>
                                          (static_cast<uint32_t>
                                           (static_cast<uint32_t>(30U) * sizeof
                                            (float))));
                        for (b_k = 0; b_k < static_cast<int8_t>(6); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp.delta_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp.a_Cd[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(5); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp.M_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                            [b_k];
                        }

                        (void)std::memcpy(&expl_temp.Cd_tab[0],
                                          &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                                          [0], static_cast<size_t>
                                          (static_cast<uint32_t>
                                           (static_cast<uint32_t>(30U) * sizeof
                                            (float))));
                        for (b_k = 0; b_k < static_cast<int8_t>(6); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_0.delta_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_0.a_Cd[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(5); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_0.M_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                            [b_k];
                        }

                        (void)std::memcpy(&expl_temp_0.Cd_tab[0],
                                          &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                                          [0], static_cast<size_t>
                                          (static_cast<uint32_t>
                                           (static_cast<uint32_t>(30U) * sizeof
                                            (float))));
                        for (b_k = 0; b_k < static_cast<int8_t>(6); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_1.delta_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_1.a_Cd[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
                            [b_k];
                        }

                        for (b_k = 0; b_k < static_cast<int8_t>(5); b_k +=
                             static_cast<int32_t>(1)) {
                          expl_temp_1.M_tab[b_k] =
                            STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                            [b_k];
                        }

                        (void)std::memcpy(&expl_temp_1.Cd_tab[0],
                                          &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                                          [0], static_cast<size_t>
                                          (static_cast<uint32_t>
                                           (static_cast<uint32_t>(30U) * sizeof
                                            (float))));
                      }

                      do {
                        exitg2 = 0;
                        if (k <= (static_cast<int32_t>(n) - static_cast<int32_t>
                                  (1))) {
                          vz = ((static_cast<float>(k) + 1.0F - 1.0F) * dv) +
                            residuo_workspace_predizione_wo;
                          if ((static_cast<float>(k) + 1.0F) == n) {
                            fine = 0.0F;
                          } else {
                            fine = ((static_cast<float>(k) + 1.0F) * dv) +
                              residuo_workspace_predizione_wo;
                          }

                          b_passo = fine - vz;
                          b_mezzo = (vz + fine) / 2.0F;
                          expl_temp_3.dv_pred_3dof = P_dv_pred_3dof;
                          expl_temp_3.tol_newton_m = 0.001F;
                          expl_temp_3.iterazioni_max_brent =
                            static_cast<uint16_t>(13U);
                          expl_temp_3.vz_min_pred = 8.0F;
                          expl_temp_3.vento_y[0] = -1.2279612F;
                          expl_temp_3.vento_x[0] = -4.01648F;
                          expl_temp_3.vento_quote[0] = 0.0F;
                          expl_temp_3.vento_y[1] = -1.2279612F;
                          expl_temp_3.vento_x[1] = -4.01648F;
                          expl_temp_3.vento_quote[1] = 10000.0F;
                          expl_temp_3.usa_alfa_pred = 0.0F;
                          expl_temp_3.tol_apogeo_brent_m = 0.1F;
                          expl_temp_3.tol_apertura_brent = 1.0E-6F;
                          expl_temp_3.T_suolo = P_T_suolo;
                          expl_temp_3.p_suolo = b_x_0;
                          expl_temp_3.h_sito = 145.0F;
                          expl_temp_3.gamma_aria = 1.4F;
                          expl_temp_3.g0 = 9.80665F;
                          expl_temp_3.dt_pred_3dof = 0.2F;
                          expl_temp_3.dt_pred_1dof = 0.2F;
                          expl_temp_3.S = 0.017436625F;
                          expl_temp_3.R_terra = 6.371E+6F;
                          expl_temp_3.R_aria = 287.053F;
                          expl_temp_3.N_newton = static_cast<uint16_t>(10U);
                          expl_temp_3.L_isa = 0.0065F;
                          expl_temp_3.CNa = 9.5F;
                          starpi_legge_pred_3dof_vz_anonF(1.0F,
                            residuo_workspace_predizione__0,
                            STARPI_Legge_Controllo_U.k_corpo, &expl_temp_3,
                            STARPI_Legge_Controllo_U.k_freno, &x[0], vz, &k1[0]);
                          vz = b_passo / 2.0F;
                          expl_temp.dv_pred_3dof = P_dv_pred_3dof;
                          expl_temp.tol_newton_m = 0.001F;
                          expl_temp.iterazioni_max_brent = static_cast<uint16_t>
                            (13U);
                          expl_temp.vz_min_pred = 8.0F;
                          expl_temp.vento_y[0] = -1.2279612F;
                          expl_temp.vento_x[0] = -4.01648F;
                          expl_temp.vento_quote[0] = 0.0F;
                          expl_temp.vento_y[1] = -1.2279612F;
                          expl_temp.vento_x[1] = -4.01648F;
                          expl_temp.vento_quote[1] = 10000.0F;
                          expl_temp.usa_alfa_pred = 0.0F;
                          expl_temp.tol_apogeo_brent_m = 0.1F;
                          expl_temp.tol_apertura_brent = 1.0E-6F;
                          expl_temp.T_suolo = P_T_suolo;
                          expl_temp.p_suolo = b_x_0;
                          expl_temp.h_sito = 145.0F;
                          expl_temp.gamma_aria = 1.4F;
                          expl_temp.g0 = 9.80665F;
                          expl_temp.dt_pred_3dof = 0.2F;
                          expl_temp.dt_pred_1dof = 0.2F;
                          expl_temp.S = 0.017436625F;
                          expl_temp.R_terra = 6.371E+6F;
                          expl_temp.R_aria = 287.053F;
                          expl_temp.N_newton = static_cast<uint16_t>(10U);
                          expl_temp.L_isa = 0.0065F;
                          expl_temp.CNa = 9.5F;
                          x_0[0] = (vz * k1[0]) + x[0];
                          x_0[1] = (vz * k1[1]) + x[1];
                          x_0[2] = (vz * k1[2]) + x[2];
                          starpi_legge_pred_3dof_vz_anonF(1.0F,
                            residuo_workspace_predizione__0,
                            STARPI_Legge_Controllo_U.k_corpo, &expl_temp,
                            STARPI_Legge_Controllo_U.k_freno, &x_0[0], b_mezzo,
                            &k2[0]);
                          expl_temp_0.dv_pred_3dof = P_dv_pred_3dof;
                          expl_temp_0.tol_newton_m = 0.001F;
                          expl_temp_0.iterazioni_max_brent =
                            static_cast<uint16_t>(13U);
                          expl_temp_0.vz_min_pred = 8.0F;
                          expl_temp_0.vento_y[0] = -1.2279612F;
                          expl_temp_0.vento_x[0] = -4.01648F;
                          expl_temp_0.vento_quote[0] = 0.0F;
                          expl_temp_0.vento_y[1] = -1.2279612F;
                          expl_temp_0.vento_x[1] = -4.01648F;
                          expl_temp_0.vento_quote[1] = 10000.0F;
                          expl_temp_0.usa_alfa_pred = 0.0F;
                          expl_temp_0.tol_apogeo_brent_m = 0.1F;
                          expl_temp_0.tol_apertura_brent = 1.0E-6F;
                          expl_temp_0.T_suolo = P_T_suolo;
                          expl_temp_0.p_suolo = b_x_0;
                          expl_temp_0.h_sito = 145.0F;
                          expl_temp_0.gamma_aria = 1.4F;
                          expl_temp_0.g0 = 9.80665F;
                          expl_temp_0.dt_pred_3dof = 0.2F;
                          expl_temp_0.dt_pred_1dof = 0.2F;
                          expl_temp_0.S = 0.017436625F;
                          expl_temp_0.R_terra = 6.371E+6F;
                          expl_temp_0.R_aria = 287.053F;
                          expl_temp_0.N_newton = static_cast<uint16_t>(10U);
                          expl_temp_0.L_isa = 0.0065F;
                          expl_temp_0.CNa = 9.5F;
                          x_0[0] = (vz * k2[0]) + x[0];
                          x_0[1] = (vz * k2[1]) + x[1];
                          x_0[2] = (vz * k2[2]) + x[2];
                          starpi_legge_pred_3dof_vz_anonF(1.0F,
                            residuo_workspace_predizione__0,
                            STARPI_Legge_Controllo_U.k_corpo, &expl_temp_0,
                            STARPI_Legge_Controllo_U.k_freno, &x_0[0], b_mezzo,
                            &k3[0]);
                          b_mezzo = b_passo / 6.0F;
                          expl_temp_1.dv_pred_3dof = P_dv_pred_3dof;
                          expl_temp_1.tol_newton_m = 0.001F;
                          expl_temp_1.iterazioni_max_brent =
                            static_cast<uint16_t>(13U);
                          expl_temp_1.vz_min_pred = 8.0F;
                          expl_temp_1.vento_y[0] = -1.2279612F;
                          expl_temp_1.vento_x[0] = -4.01648F;
                          expl_temp_1.vento_quote[0] = 0.0F;
                          expl_temp_1.vento_y[1] = -1.2279612F;
                          expl_temp_1.vento_x[1] = -4.01648F;
                          expl_temp_1.vento_quote[1] = 10000.0F;
                          expl_temp_1.usa_alfa_pred = 0.0F;
                          expl_temp_1.tol_apogeo_brent_m = 0.1F;
                          expl_temp_1.tol_apertura_brent = 1.0E-6F;
                          expl_temp_1.T_suolo = P_T_suolo;
                          expl_temp_1.p_suolo = b_x_0;
                          expl_temp_1.h_sito = 145.0F;
                          expl_temp_1.gamma_aria = 1.4F;
                          expl_temp_1.g0 = 9.80665F;
                          expl_temp_1.dt_pred_3dof = 0.2F;
                          expl_temp_1.dt_pred_1dof = 0.2F;
                          expl_temp_1.S = 0.017436625F;
                          expl_temp_1.R_terra = 6.371E+6F;
                          expl_temp_1.R_aria = 287.053F;
                          expl_temp_1.N_newton = static_cast<uint16_t>(10U);
                          expl_temp_1.L_isa = 0.0065F;
                          expl_temp_1.CNa = 9.5F;
                          x_0[0] = (b_passo * k3[0]) + x[0];
                          x_0[1] = (b_passo * k3[1]) + x[1];
                          x_0[2] = (b_passo * k3[2]) + x[2];
                          starpi_legge_pred_3dof_vz_anonF(1.0F,
                            residuo_workspace_predizione__0,
                            STARPI_Legge_Controllo_U.k_corpo, &expl_temp_1,
                            STARPI_Legge_Controllo_U.k_freno, &x_0[0], fine,
                            &tmp[0]);
                          vz = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0])
                                * b_mezzo) + x[0];
                          x[0] = vz;
                          g[0] = !std::isinf(vz);
                          h[0] = !std::isnan(vz);
                          vz = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1])
                                * b_mezzo) + x[1];
                          x[1] = vz;
                          g[1] = !std::isinf(vz);
                          h[1] = !std::isnan(vz);
                          vz = (((2.0F * k2[2]) + k1[2] + (2.0F * k3[2]) + tmp[2])
                                * b_mezzo) + x[2];
                          x[2] = vz;
                          g[2] = !std::isinf(vz);
                          h[2] = !std::isnan(vz);
                          b_k = 0;
                          while (b_k < static_cast<int8_t>(3)) {
                            if (!g[b_k] || !h[b_k]) {
                              y = false;
                              break;
                            } else {
                              b_k += static_cast<int32_t>(1);
                            }
                          }

                          if (!y) {
                            exitg2 = 1;
                          } else {
                            k += static_cast<int32_t>(1);
                          }
                        } else {
                          f = x[0];
                          exitg2 = 1;
                        }
                      } while (exitg2 == static_cast<int8_t>(0));
                    }
                  }
                }

                f -= STARPI_Legge_Controllo_U.missione.h_target_m;
              } else {
                a = 0.0F;
                expl_temp_3.dv_pred_3dof = P_dv_pred_3dof;
                expl_temp_3.tol_newton_m = 0.001F;
                expl_temp_3.iterazioni_max_brent = static_cast<uint16_t>(13U);
                expl_temp_3.vz_min_pred = 8.0F;
                expl_temp_3.vento_y[0] = -1.2279612F;
                expl_temp_3.vento_x[0] = -4.01648F;
                expl_temp_3.vento_quote[0] = 0.0F;
                expl_temp_3.vento_y[1] = -1.2279612F;
                expl_temp_3.vento_x[1] = -4.01648F;
                expl_temp_3.vento_quote[1] = 10000.0F;
                expl_temp_3.usa_alfa_pred = 0.0F;
                expl_temp_3.tol_apogeo_brent_m = 0.1F;
                expl_temp_3.tol_apertura_brent = 1.0E-6F;
                expl_temp_3.T_suolo =
                  STARPI_Legge_Controllo_U.missione.T_suolo_K;
                expl_temp_3.p_suolo =
                  STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
                expl_temp_3.h_sito = 145.0F;
                expl_temp_3.gamma_aria = 1.4F;
                expl_temp_3.g0 = 9.80665F;
                expl_temp_3.dt_pred_3dof = 0.2F;
                expl_temp_3.dt_pred_1dof = 0.2F;
                for (b_k = 0; b_k < static_cast<int8_t>(6); b_k += static_cast<
                     int32_t>(1)) {
                  expl_temp_3.delta_tab[b_k] =
                    STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                    [b_k];
                }

                for (b_k = 0; b_k < static_cast<int8_t>(12); b_k += static_cast<
                     int32_t>(1)) {
                  expl_temp_3.a_Cd[b_k] =
                    STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
                    [b_k];
                }

                expl_temp_3.S = 0.017436625F;
                expl_temp_3.R_terra = 6.371E+6F;
                expl_temp_3.R_aria = 287.053F;
                expl_temp_3.N_newton = static_cast<uint16_t>(10U);
                for (b_k = 0; b_k < static_cast<int8_t>(5); b_k +=
                     static_cast<int32_t>(1)) {
                  expl_temp_3.M_tab[b_k] =
                    STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                    [b_k];
                }

                expl_temp_3.L_isa = 0.0065F;
                (void)std::memcpy(&expl_temp_3.Cd_tab[0],
                                  &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                                  [0], static_cast<size_t>(static_cast<uint32_t>
                  (static_cast<uint32_t>(30U) * sizeof(float))));
                expl_temp_3.CNa = 9.5F;
                fa = ST_starpi_legge_apogeo_anonFcn3
                  (STARPI_Legge_Controllo_U.stato.h,
                   STARPI_Legge_Controllo_U.stato.v_est,
                   STARPI_Legge_Controllo_U.stato.v_nord,
                   STARPI_Legge_Controllo_U.stato.v_z,
                   STARPI_Legge_Controllo_U.stato.m,
                   STARPI_Legge_Controllo_U.k_corpo, &expl_temp_3,
                   STARPI_Legge_Controllo_U.k_freno,
                   STARPI_Legge_Controllo_U.missione.h_target_m);
              }

              // Outport: '<Root>/predizioni_totali'
              STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>
                (2U);
              if (!std::isinf(fa) && !std::isnan(fa) && (!std::isinf(f) && !std::
                   isnan(f)) && !(f > fa)) {
                if (fa <= 0.0F) {
                  rtb_delta_req = 0.0F;
                } else if (f >= 0.0F) {
                  rtb_delta_req = 1.0F;
                } else {
                  n = a;
                  dv = fa;
                  fine = b - a;
                  b_passo = fine;
                  iterazioni = static_cast<uint16_t>(0U);
                  i = static_cast<uint16_t>(0U);
                  do {
                    exitg2 = 0;
                    if (((f > 0.0F) && (dv > 0.0F)) || ((f < 0.0F) && (dv < 0.0F)))
                    {
                      n = a;
                      dv = fa;
                      fine = b - a;
                      b_passo = fine;
                    }

                    if (std::abs(dv) < std::abs(f)) {
                      a = b;
                      fa = f;
                      b = n;
                      f = dv;
                      n = a;
                      dv = fa;
                    }

                    b_mezzo = (n - b) / 2.0F;
                    vz = std::abs(b);
                    if (std::isinf(vz) || std::isnan(vz)) {
                      vz = (rtNaNF);
                    } else if (vz < 2.3509887E-38F) {
                      vz = 1.0E-45F;
                    } else {
                      (void)std::frexp(vz, &exponent);
                      vz = std::ldexp(1.0F, exponent - static_cast<int32_t>(24));
                    }

                    vz = std::fmax(5.0E-7F, 2.0F * vz);
                    s = std::abs(f);
                    if ((s <= 0.1F) || (std::abs(b_mezzo) <= vz) || (i ==
                         static_cast<uint8_t>(13))) {
                      exitg2 = 1;
                    } else {
                      if ((std::abs(b_passo) >= vz) && (std::abs(fa) > s)) {
                        s = f / fa;
                        if (a == n) {
                          a = (2.0F * b_mezzo) * s;
                          fa = 1.0F - s;
                        } else {
                          fa /= dv;
                          r = f / dv;
                          a = ((((2.0F * b_mezzo) * fa) * (fa - r)) - ((b - a) *
                                (r - 1.0F))) * s;
                          fa = ((fa - 1.0F) * (r - 1.0F)) * (s - 1.0F);
                        }

                        if (a > 0.0F) {
                          fa = -fa;
                        }

                        a = std::abs(a);
                        if ((2.0F * a) < std::fmin(((3.0F * b_mezzo) * fa) - std::
                             abs(vz * fa), std::abs(b_passo * fa))) {
                          b_passo = fine;
                          fine = a / fa;
                        } else {
                          fine = b_mezzo;
                          b_passo = b_mezzo;
                        }
                      } else {
                        fine = b_mezzo;
                        b_passo = b_mezzo;
                      }

                      a = b;
                      fa = f;
                      if (std::abs(fine) > vz) {
                        b += fine;
                      } else {
                        if (std::isnan(b_mezzo)) {
                          f = (rtNaNF);
                        } else if (b_mezzo < 0.0F) {
                          f = -1.0F;
                        } else {
                          f = (b_mezzo > 0.0F) ? 1.0F : 0.0F;
                        }

                        b += f * vz;
                      }

                      expl_temp_4.dv_pred_3dof = P_dv_pred_3dof;
                      expl_temp_4.tol_newton_m = 0.001F;
                      expl_temp_4.iterazioni_max_brent = static_cast<uint16_t>
                        (13U);
                      expl_temp_4.vz_min_pred = 8.0F;
                      expl_temp_4.vento_y[0] = -1.2279612F;
                      expl_temp_4.vento_x[0] = -4.01648F;
                      expl_temp_4.vento_quote[0] = 0.0F;
                      expl_temp_4.vento_y[1] = -1.2279612F;
                      expl_temp_4.vento_x[1] = -4.01648F;
                      expl_temp_4.vento_quote[1] = 10000.0F;
                      expl_temp_4.usa_alfa_pred = 0.0F;
                      expl_temp_4.tol_apogeo_brent_m = 0.1F;
                      expl_temp_4.tol_apertura_brent = 1.0E-6F;
                      expl_temp_4.T_suolo = P_T_suolo;
                      expl_temp_4.p_suolo = b_x_0;
                      expl_temp_4.h_sito = 145.0F;
                      expl_temp_4.gamma_aria = 1.4F;
                      expl_temp_4.g0 = 9.80665F;
                      expl_temp_4.dt_pred_3dof = 0.2F;
                      expl_temp_4.dt_pred_1dof = 0.2F;
                      for (b_k = 0; b_k < static_cast<int8_t>(6); b_k +=
                           static_cast<int32_t>(1)) {
                        expl_temp_4.delta_tab[b_k] =
                          STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                          [b_k];
                      }

                      for (b_k = 0; b_k < static_cast<int8_t>(12); b_k +=
                           static_cast<int32_t>(1)) {
                        expl_temp_4.a_Cd[b_k] =
                          STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
                          [b_k];
                      }

                      expl_temp_4.S = 0.017436625F;
                      expl_temp_4.R_terra = 6.371E+6F;
                      expl_temp_4.R_aria = 287.053F;
                      expl_temp_4.N_newton = static_cast<uint16_t>(10U);
                      for (b_k = 0; b_k < static_cast<int8_t>(5); b_k +=
                           static_cast<int32_t>(1)) {
                        expl_temp_4.M_tab[b_k] =
                          STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                          [b_k];
                      }

                      expl_temp_4.L_isa = 0.0065F;
                      (void)std::memcpy(&expl_temp_4.Cd_tab[0],
                                        &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                                        [0], static_cast<size_t>
                                        (static_cast<uint32_t>
                                         (static_cast<uint32_t>(30U) * sizeof
                                          (float))));
                      expl_temp_4.CNa = 9.5F;
                      f = starpi_legge_apogeo_anonFcn3_a
                        (STARPI_Legge_Controllo_U.stato.h,
                         STARPI_Legge_Controllo_U.stato.v_est,
                         STARPI_Legge_Controllo_U.stato.v_nord,
                         residuo_workspace_predizione_wo,
                         residuo_workspace_predizione__0,
                         STARPI_Legge_Controllo_U.k_corpo, &expl_temp_4,
                         STARPI_Legge_Controllo_U.k_freno,
                         STARPI_Legge_Controllo_U.missione.h_target_m, b);
                      iterazioni = static_cast<uint16_t>(static_cast<int32_t>(
                        static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                      if (std::isinf(f) || std::isnan(f)) {
                        exitg2 = 1;
                      } else {
                        i = static_cast<uint16_t>(static_cast<int32_t>(
                          static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                      }
                    }
                  } while (exitg2 == static_cast<int8_t>(0));

                  // Outport: '<Root>/predizioni_totali'
                  STARPI_Legge_Controllo_Y.predizioni_totali =
                    static_cast<uint16_t>(static_cast<int32_t>
                    (static_cast<int32_t>(iterazioni) + static_cast<int32_t>(2)));
                  if (!std::isinf(f) && !std::isnan(f)) {
                    rtb_delta_req = b;
                  }
                }
              }
            }
          }
        }
      }
    }

    // Outport: '<Root>/delta_req'
    STARPI_Legge_Controllo_Y.delta_req = rtb_delta_req;

    // Update for UnitDelay: '<Root>/Apertura richiesta precedente'
    STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST = rtb_delta_req;
  }

  // Model initialize function
  void Controllore::initialize()
  {
    // (no initialization code required)
  }

  // Model terminate function
  void Controllore::terminate()
  {
    // (no terminate code required)
  }

  const char* Controllore::RT_MODEL_STARPI_Legge_Control_T::getErrorStatus()
    const
  {
    return (errorStatus);
  }

  void Controllore::RT_MODEL_STARPI_Legge_Control_T::setErrorStatus(const char*
    const volatile aErrorStatus)
  {
    (errorStatus = aErrorStatus);
  }

  // Constructor
  Controllore::Controllore() :
    STARPI_Legge_Controllo_U(),
    STARPI_Legge_Controllo_Y(),
    STARPI_Legge_Controllo_DW(),
    STARPI_Legge_Controllo_M()
  {
    // Currently there is no constructor body generated.
  }

  // Destructor
  // Currently there is no destructor body generated.
  Controllore::~Controllore() = default;

  // Real-Time Model get method
  Controllore::RT_MODEL_STARPI_Legge_Control_T * Controllore::getRTM()
  {
    return (&STARPI_Legge_Controllo_M);
  }
}

//
// File trailer for generated code.
//
// [EOF]
//
