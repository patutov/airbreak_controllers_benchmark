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
// C/C++ source code generated on : Fri Dec 11 03:35:49 2026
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
  void Controllore::STARPI_Leg_apogeo_3dof_anonFcn1(float apertura, float massa,
    float k_cd, const struct_Dlk4LOHxSw7p4F91K8VI6G *P, float k_freno, const
    float proiezione[3], const float stato[4], float varargout_1[4])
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
    v_rel[2] = stato[3];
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

    absxk = std::abs(stato[3]);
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
    if (k_cd == k_freno) {
      t = k_cd * STARPI_Legge_Control_cd_tabella(absxk, apertura, &P->Cd_tab[0],
        &P->M_tab[0], &P->delta_tab[0]);
    } else {
      t = STARPI_Legge_Control_cd_tabella(absxk, 0.0F, &P->Cd_tab[0], &P->M_tab
        [0], &P->delta_tab[0]);
      t = ((STARPI_Legge_Control_cd_tabella(absxk, apertura, &P->Cd_tab[0],
             &P->M_tab[0], &P->delta_tab[0]) - t) * k_freno) + (k_cd * t);
    }

    if (proiezione[0] > 0.0F) {
      t = std::fmax(0.0F, (proiezione[1] * t) + proiezione[2]);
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
          / massa);
    v_rel[0] *= V;
    v_rel[1] *= V;
    varargout_1[0] = stato[3];
    varargout_1[1] = v_rel[0];
    varargout_1[2] = v_rel[1];
    varargout_1[3] = (V * stato[3]) - ((absxk * absxk) * P->g0);
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::starpi_legge_apogeo_anonFcn3_n(float
    predizione_workspace_nav_h, float predizione_workspace_nav_v_est, float
    predizione_workspace_nav_v_nord, float predizione_workspace_nav_v_z, float
    predizione_workspace_nav_m, float predizione_workspace_nav_k_cd, const
    struct_Dlk4LOHxSw7p4F91K8VI6G *predizione_workspace_P, float
    predizione_workspace_k_freno, float obiettivo, float apertura)
  {
    std::array<bool, 4> b;
    std::array<bool, 4> c;
    std::array<float, 4> k1;
    std::array<float, 4> k2;
    std::array<float, 4> k3;
    std::array<float, 4> tmp;
    std::array<float, 4> x;
    std::array<float, 4> x_0;
    float a;
    float dt;
    float k1_0;
    float n_passi;
    float s;
    float varargout_1;
    int32_t i;
    int32_t k;
    bool y;
    static const std::array<float, 3> d{ { 0.0F, 1.0F, 0.0F } };

    bool exitg1;
    if (std::isinf(predizione_workspace_P->dt_pred_3dof) || std::isnan
        (predizione_workspace_P->dt_pred_3dof)) {
      s = (rtNaNF);
    } else if (predizione_workspace_P->dt_pred_3dof <= 0.0F) {
      s = (rtNaNF);
    } else {
      dt = predizione_workspace_P->dt_pred_3dof;
      x[0] = predizione_workspace_nav_h;
      x[1] = predizione_workspace_nav_v_est;
      x[2] = predizione_workspace_nav_v_nord;
      x[3] = predizione_workspace_nav_v_z;
      if (predizione_workspace_nav_v_z <= 0.0F) {
        s = predizione_workspace_nav_h;
      } else {
        s = (rtNaNF);
        n_passi = std::ceil(60.0F / predizione_workspace_P->dt_pred_3dof);
        if (n_passi < 2.1474836E+9F) {
          i = 0;
          exitg1 = false;
          while (!exitg1 && (i <= (static_cast<int32_t>(n_passi) - static_cast<
                   int32_t>(1)))) {
            STARPI_Leg_apogeo_3dof_anonFcn1(apertura, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x[0], &k1[0]);
            a = dt / 2.0F;
            x_0[0] = (a * k1[0]) + x[0];
            x_0[1] = (a * k1[1]) + x[1];
            x_0[2] = (a * k1[2]) + x[2];
            x_0[3] = (a * k1[3]) + x[3];
            STARPI_Leg_apogeo_3dof_anonFcn1(apertura, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x_0[0], &k2[0]);
            x_0[0] = (a * k2[0]) + x[0];
            x_0[1] = (a * k2[1]) + x[1];
            x_0[2] = (a * k2[2]) + x[2];
            x_0[3] = (a * k2[3]) + x[3];
            STARPI_Leg_apogeo_3dof_anonFcn1(apertura, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x_0[0], &k3[0]);
            a = dt / 6.0F;
            x_0[0] = (dt * k3[0]) + x[0];
            x_0[1] = (dt * k3[1]) + x[1];
            x_0[2] = (dt * k3[2]) + x[2];
            x_0[3] = (dt * k3[3]) + x[3];
            STARPI_Leg_apogeo_3dof_anonFcn1(apertura, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x_0[0], &tmp[0]);
            k1_0 = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) * a) + x
              [0];
            k1[0] = k1_0;
            b[0] = !std::isinf(k1_0);
            c[0] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) * a) + x
              [1];
            k1[1] = k1_0;
            b[1] = !std::isinf(k1_0);
            c[1] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[2]) + k1[2] + (2.0F * k3[2]) + tmp[2]) * a) + x
              [2];
            k1[2] = k1_0;
            b[2] = !std::isinf(k1_0);
            c[2] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[3]) + k1[3] + (2.0F * k3[3]) + tmp[3]) * a) + x
              [3];
            b[3] = !std::isinf(k1_0);
            c[3] = !std::isnan(k1_0);
            y = true;
            k = 0;
            while (k < static_cast<int8_t>(4)) {
              if (!b[k] || !c[k]) {
                y = false;
                break;
              } else {
                k += static_cast<int32_t>(1);
              }
            }

            if (!y) {
              exitg1 = true;
            } else if (k1_0 <= 0.0F) {
              s = x[3] / (x[3] - k1_0);
              s = (((3.0F - (2.0F * s)) * (s * s)) * (k1[0] - x[0])) + x[0] +
                ((((1.0F - s) * x[3]) - (s * k1_0)) * ((dt * s) * (1.0F - s)));
              break;
            } else {
              x[0] = k1[0];
              x[1] = k1[1];
              x[2] = k1[2];
              x[3] = k1_0;
              i += static_cast<int32_t>(1);
            }
          }
        }
      }
    }

    varargout_1 = s - obiettivo;
    return varargout_1;
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::ST_starpi_legge_apogeo_anonFcn3(float
    predizione_workspace_nav_h, float predizione_workspace_nav_v_est, float
    predizione_workspace_nav_v_nord, float predizione_workspace_nav_v_z, float
    predizione_workspace_nav_m, float predizione_workspace_nav_k_cd, const
    struct_Dlk4LOHxSw7p4F91K8VI6G *predizione_workspace_P, float
    predizione_workspace_k_freno, float obiettivo)
  {
    std::array<bool, 4> b;
    std::array<bool, 4> c;
    std::array<float, 4> k1;
    std::array<float, 4> k2;
    std::array<float, 4> k3;
    std::array<float, 4> tmp;
    std::array<float, 4> x;
    std::array<float, 4> x_0;
    float a;
    float dt;
    float k1_0;
    float n_passi;
    float s;
    float varargout_1;
    int32_t i;
    int32_t k;
    bool y;
    static const std::array<float, 3> d{ { 0.0F, 1.0F, 0.0F } };

    bool exitg1;
    if (std::isinf(predizione_workspace_P->dt_pred_3dof) || std::isnan
        (predizione_workspace_P->dt_pred_3dof)) {
      s = (rtNaNF);
    } else if (predizione_workspace_P->dt_pred_3dof <= 0.0F) {
      s = (rtNaNF);
    } else {
      dt = predizione_workspace_P->dt_pred_3dof;
      x[0] = predizione_workspace_nav_h;
      x[1] = predizione_workspace_nav_v_est;
      x[2] = predizione_workspace_nav_v_nord;
      x[3] = predizione_workspace_nav_v_z;
      if (predizione_workspace_nav_v_z <= 0.0F) {
        s = predizione_workspace_nav_h;
      } else {
        s = (rtNaNF);
        n_passi = std::ceil(60.0F / predizione_workspace_P->dt_pred_3dof);
        if (n_passi < 2.1474836E+9F) {
          i = 0;
          exitg1 = false;
          while (!exitg1 && (i <= (static_cast<int32_t>(n_passi) - static_cast<
                   int32_t>(1)))) {
            STARPI_Leg_apogeo_3dof_anonFcn1(0.0F, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x[0], &k1[0]);
            a = dt / 2.0F;
            x_0[0] = (a * k1[0]) + x[0];
            x_0[1] = (a * k1[1]) + x[1];
            x_0[2] = (a * k1[2]) + x[2];
            x_0[3] = (a * k1[3]) + x[3];
            STARPI_Leg_apogeo_3dof_anonFcn1(0.0F, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x_0[0], &k2[0]);
            x_0[0] = (a * k2[0]) + x[0];
            x_0[1] = (a * k2[1]) + x[1];
            x_0[2] = (a * k2[2]) + x[2];
            x_0[3] = (a * k2[3]) + x[3];
            STARPI_Leg_apogeo_3dof_anonFcn1(0.0F, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x_0[0], &k3[0]);
            a = dt / 6.0F;
            x_0[0] = (dt * k3[0]) + x[0];
            x_0[1] = (dt * k3[1]) + x[1];
            x_0[2] = (dt * k3[2]) + x[2];
            x_0[3] = (dt * k3[3]) + x[3];
            STARPI_Leg_apogeo_3dof_anonFcn1(0.0F, predizione_workspace_nav_m,
              predizione_workspace_nav_k_cd, predizione_workspace_P,
              predizione_workspace_k_freno, &d[0], &x_0[0], &tmp[0]);
            k1_0 = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) * a) + x
              [0];
            k1[0] = k1_0;
            b[0] = !std::isinf(k1_0);
            c[0] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) * a) + x
              [1];
            k1[1] = k1_0;
            b[1] = !std::isinf(k1_0);
            c[1] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[2]) + k1[2] + (2.0F * k3[2]) + tmp[2]) * a) + x
              [2];
            k1[2] = k1_0;
            b[2] = !std::isinf(k1_0);
            c[2] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[3]) + k1[3] + (2.0F * k3[3]) + tmp[3]) * a) + x
              [3];
            b[3] = !std::isinf(k1_0);
            c[3] = !std::isnan(k1_0);
            y = true;
            k = 0;
            while (k < static_cast<int8_t>(4)) {
              if (!b[k] || !c[k]) {
                y = false;
                break;
              } else {
                k += static_cast<int32_t>(1);
              }
            }

            if (!y) {
              exitg1 = true;
            } else if (k1_0 <= 0.0F) {
              s = x[3] / (x[3] - k1_0);
              s = (((3.0F - (2.0F * s)) * (s * s)) * (k1[0] - x[0])) + x[0] +
                ((((1.0F - s) * x[3]) - (s * k1_0)) * ((dt * s) * (1.0F - s)));
              break;
            } else {
              x[0] = k1[0];
              x[1] = k1[1];
              x[2] = k1[2];
              x[3] = k1_0;
              i += static_cast<int32_t>(1);
            }
          }
        }
      }
    }

    varargout_1 = s - obiettivo;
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
    std::array<bool, 4> g;
    std::array<bool, 4> h;
    std::array<float, 4> k1;
    std::array<float, 4> k2;
    std::array<float, 4> k3;
    std::array<float, 4> tmp;
    std::array<float, 4> x;
    std::array<float, 4> x_0;
    struct_Dlk4LOHxSw7p4F91K8VI6G P;
    float a;
    float absx;
    float b;
    float b_s;
    float f;
    float fa;
    float fc;
    float mezzo;
    float n_passi;
    float passo_precedente;
    float r;
    float rtb_delta_req;
    float s;
    int32_t b_k;
    int32_t exponent;
    int32_t k;
    uint16_t i;
    uint16_t iterazioni;
    bool y;
    static const std::array<float, 3> l{ { 0.0F, 1.0F, 0.0F } };

    int32_t exitg3;
    bool exitg1;

    // MATLAB Function: '<S2>/Calcola apertura' incorporates:
    //   Constant: '<S2>/Passo RK4 (s)'
    //   Inport: '<Root>/passo_rk4_s'
    //   UnitDelay: '<Root>/Apertura richiesta precedente'
    //
    //  Block description for '<S2>/Passo RK4 (s)':
    //   Passo interno di RK4 in secondi.
    //
    //  Block description for '<Root>/passo_rk4_s':
    //   Passo RK4 in secondi. Zero usa il valore della costante in M3DOF.

    b = STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST;
    P = STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa;
    if (STARPI_Legge_Controllo_U.passo_rk4_s == 0.0F) {
      P.dt_pred_3dof = 0.2F;
    } else {
      P.dt_pred_3dof = STARPI_Legge_Controllo_U.passo_rk4_s;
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
    for (k = 0; k < static_cast<int8_t>(6); k += static_cast<int32_t>(1)) {
      a = b_x[k];
      d[k] = !std::isinf(a);
      e[k] = !std::isnan(a);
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
        P.p_suolo = STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
        P.T_suolo = STARPI_Legge_Controllo_U.missione.T_suolo_K;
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
          f = ST_starpi_legge_apogeo_anonFcn3(STARPI_Legge_Controllo_U.stato.h,
            STARPI_Legge_Controllo_U.stato.v_est,
            STARPI_Legge_Controllo_U.stato.v_nord,
            STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.m,
            STARPI_Legge_Controllo_U.k_corpo, &P,
            STARPI_Legge_Controllo_U.k_freno,
            STARPI_Legge_Controllo_U.missione.h_target_m);

          // Outport: '<Root>/predizioni_totali'
          STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>(1U);
          if (!std::isinf(f) && !std::isnan(f)) {
            rtb_delta_req = (f > 0.0F) ? 1.0F : 0.0F;
          }
        } else {
          f = starpi_legge_apogeo_anonFcn3_n(STARPI_Legge_Controllo_U.stato.h,
            STARPI_Legge_Controllo_U.stato.v_est,
            STARPI_Legge_Controllo_U.stato.v_nord,
            STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.m,
            STARPI_Legge_Controllo_U.k_corpo, &P,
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
                if (std::isinf(P.dt_pred_3dof) || std::isnan(P.dt_pred_3dof)) {
                  fc = (rtNaNF);
                } else if (P.dt_pred_3dof <= 0.0F) {
                  fc = (rtNaNF);
                } else {
                  f = P.dt_pred_3dof;
                  x[0] = STARPI_Legge_Controllo_U.stato.h;
                  x[1] = STARPI_Legge_Controllo_U.stato.v_est;
                  x[2] = STARPI_Legge_Controllo_U.stato.v_nord;
                  x[3] = STARPI_Legge_Controllo_U.stato.v_z;
                  b_s = STARPI_Legge_Controllo_U.stato.m;
                  if (STARPI_Legge_Controllo_U.stato.v_z <= 0.0F) {
                    fc = STARPI_Legge_Controllo_U.stato.h;
                  } else {
                    fc = (rtNaNF);
                    n_passi = std::ceil(60.0F / P.dt_pred_3dof);
                    if (n_passi < 2.1474836E+9F) {
                      k = 0;
                      exitg1 = false;
                      while (!exitg1 && (k <= (static_cast<int32_t>(n_passi) -
                               static_cast<int32_t>(1)))) {
                        STARPI_Leg_apogeo_3dof_anonFcn1(1.0F, b_s,
                          STARPI_Legge_Controllo_U.k_corpo, &P,
                          STARPI_Legge_Controllo_U.k_freno, &l[0], &x[0], &k1[0]);
                        passo_precedente = f / 2.0F;
                        x_0[0] = (passo_precedente * k1[0]) + x[0];
                        x_0[1] = (passo_precedente * k1[1]) + x[1];
                        x_0[2] = (passo_precedente * k1[2]) + x[2];
                        x_0[3] = (passo_precedente * k1[3]) + x[3];
                        STARPI_Leg_apogeo_3dof_anonFcn1(1.0F, b_s,
                          STARPI_Legge_Controllo_U.k_corpo, &P,
                          STARPI_Legge_Controllo_U.k_freno, &l[0], &x_0[0], &k2
                          [0]);
                        x_0[0] = (passo_precedente * k2[0]) + x[0];
                        x_0[1] = (passo_precedente * k2[1]) + x[1];
                        x_0[2] = (passo_precedente * k2[2]) + x[2];
                        x_0[3] = (passo_precedente * k2[3]) + x[3];
                        STARPI_Leg_apogeo_3dof_anonFcn1(1.0F, b_s,
                          STARPI_Legge_Controllo_U.k_corpo, &P,
                          STARPI_Legge_Controllo_U.k_freno, &l[0], &x_0[0], &k3
                          [0]);
                        passo_precedente = f / 6.0F;
                        x_0[0] = (f * k3[0]) + x[0];
                        x_0[1] = (f * k3[1]) + x[1];
                        x_0[2] = (f * k3[2]) + x[2];
                        x_0[3] = (f * k3[3]) + x[3];
                        STARPI_Leg_apogeo_3dof_anonFcn1(1.0F, b_s,
                          STARPI_Legge_Controllo_U.k_corpo, &P,
                          STARPI_Legge_Controllo_U.k_freno, &l[0], &x_0[0],
                          &tmp[0]);
                        absx = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0])
                                * passo_precedente) + x[0];
                        k1[0] = absx;
                        g[0] = !std::isinf(absx);
                        h[0] = !std::isnan(absx);
                        absx = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1])
                                * passo_precedente) + x[1];
                        k1[1] = absx;
                        g[1] = !std::isinf(absx);
                        h[1] = !std::isnan(absx);
                        absx = (((2.0F * k2[2]) + k1[2] + (2.0F * k3[2]) + tmp[2])
                                * passo_precedente) + x[2];
                        k1[2] = absx;
                        g[2] = !std::isinf(absx);
                        h[2] = !std::isnan(absx);
                        absx = (((2.0F * k2[3]) + k1[3] + (2.0F * k3[3]) + tmp[3])
                                * passo_precedente) + x[3];
                        g[3] = !std::isinf(absx);
                        h[3] = !std::isnan(absx);
                        b_k = 0;
                        while (b_k < static_cast<int8_t>(4)) {
                          if (!g[b_k] || !h[b_k]) {
                            y = false;
                            break;
                          } else {
                            b_k += static_cast<int32_t>(1);
                          }
                        }

                        if (!y) {
                          break;
                        } else if (absx <= 0.0F) {
                          b_s = x[3] / (x[3] - absx);
                          fc = (((3.0F - (2.0F * b_s)) * (b_s * b_s)) * (k1[0] -
                                 x[0])) + x[0] + ((((1.0F - b_s) * x[3]) - (b_s *
                            absx)) * ((f * b_s) * (1.0F - b_s)));
                          break;
                        } else {
                          x[0] = k1[0];
                          x[1] = k1[1];
                          x[2] = k1[2];
                          x[3] = absx;
                          k += static_cast<int32_t>(1);
                        }
                      }
                    }
                  }
                }

                f = fc - STARPI_Legge_Controllo_U.missione.h_target_m;
              } else {
                a = 0.0F;
                fa = ST_starpi_legge_apogeo_anonFcn3
                  (STARPI_Legge_Controllo_U.stato.h,
                   STARPI_Legge_Controllo_U.stato.v_est,
                   STARPI_Legge_Controllo_U.stato.v_nord,
                   STARPI_Legge_Controllo_U.stato.v_z,
                   STARPI_Legge_Controllo_U.stato.m,
                   STARPI_Legge_Controllo_U.k_corpo, &P,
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
                  b_s = a;
                  fc = fa;
                  n_passi = b - a;
                  passo_precedente = n_passi;
                  iterazioni = static_cast<uint16_t>(0U);
                  i = static_cast<uint16_t>(0U);
                  do {
                    exitg3 = 0;
                    if (((f > 0.0F) && (fc > 0.0F)) || ((f < 0.0F) && (fc < 0.0F)))
                    {
                      b_s = a;
                      fc = fa;
                      n_passi = b - a;
                      passo_precedente = n_passi;
                    }

                    if (std::abs(fc) < std::abs(f)) {
                      a = b;
                      fa = f;
                      b = b_s;
                      f = fc;
                      b_s = a;
                      fc = fa;
                    }

                    mezzo = (b_s - b) / 2.0F;
                    absx = std::abs(b);
                    if (std::isinf(absx) || std::isnan(absx)) {
                      absx = (rtNaNF);
                    } else if (absx < 2.3509887E-38F) {
                      absx = 1.0E-45F;
                    } else {
                      (void)std::frexp(absx, &exponent);
                      absx = std::ldexp(1.0F, exponent - static_cast<int32_t>(24));
                    }

                    absx = std::fmax(5.0E-7F, 2.0F * absx);
                    s = std::abs(f);
                    if ((s <= 0.1F) || (std::abs(mezzo) <= absx) || (i ==
                         static_cast<uint8_t>(13))) {
                      exitg3 = 1;
                    } else {
                      if ((std::abs(passo_precedente) >= absx) && (std::abs(fa) >
                           s)) {
                        s = f / fa;
                        if (a == b_s) {
                          a = (2.0F * mezzo) * s;
                          fa = 1.0F - s;
                        } else {
                          fa /= fc;
                          r = f / fc;
                          a = ((((2.0F * mezzo) * fa) * (fa - r)) - ((b - a) *
                                (r - 1.0F))) * s;
                          fa = ((fa - 1.0F) * (r - 1.0F)) * (s - 1.0F);
                        }

                        if (a > 0.0F) {
                          fa = -fa;
                        }

                        a = std::abs(a);
                        if ((2.0F * a) < std::fmin(((3.0F * mezzo) * fa) - std::
                             abs(absx * fa), std::abs(passo_precedente * fa))) {
                          passo_precedente = n_passi;
                          n_passi = a / fa;
                        } else {
                          n_passi = mezzo;
                          passo_precedente = mezzo;
                        }
                      } else {
                        n_passi = mezzo;
                        passo_precedente = mezzo;
                      }

                      a = b;
                      fa = f;
                      if (std::abs(n_passi) > absx) {
                        b += n_passi;
                      } else {
                        if (std::isnan(mezzo)) {
                          f = (rtNaNF);
                        } else if (mezzo < 0.0F) {
                          f = -1.0F;
                        } else {
                          f = (mezzo > 0.0F) ? 1.0F : 0.0F;
                        }

                        b += f * absx;
                      }

                      f = starpi_legge_apogeo_anonFcn3_n
                        (STARPI_Legge_Controllo_U.stato.h,
                         STARPI_Legge_Controllo_U.stato.v_est,
                         STARPI_Legge_Controllo_U.stato.v_nord,
                         STARPI_Legge_Controllo_U.stato.v_z,
                         STARPI_Legge_Controllo_U.stato.m,
                         STARPI_Legge_Controllo_U.k_corpo, &P,
                         STARPI_Legge_Controllo_U.k_freno,
                         STARPI_Legge_Controllo_U.missione.h_target_m, b);
                      iterazioni = static_cast<uint16_t>(static_cast<int32_t>(
                        static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                      if (std::isinf(f) || std::isnan(f)) {
                        exitg3 = 1;
                      } else {
                        i = static_cast<uint16_t>(static_cast<int32_t>(
                          static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                      }
                    }
                  } while (exitg3 == static_cast<int8_t>(0));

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
