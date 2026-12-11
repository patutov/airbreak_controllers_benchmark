//
// Academic License - for use in teaching, academic research, and meeting
// course requirements at degree granting institutions only.  Not for
// government, commercial, or other organizational use.
//
// File: STARPI_Legge_Controllo.cpp
//
// Code generated for Simulink model 'STARPI_Legge_Controllo'.
//
// Model version                  : 1.2
// Simulink Coder version         : 26.2 (R2026b) 22-May-2026
// C/C++ source code generated on : Fri Dec 11 00:12:09 2026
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
  void Controllore::STARPI_Leg_apogeo_1dof_anonFcn1(float apertura, float massa,
    float k_cd, const float P_Cd_tab[30], float P_L_isa, const float P_M_tab[5],
    float P_R_aria, float P_R_terra, float P_S, const float P_delta_tab[6],
    float P_g0, float P_gamma_aria, float P_h_sito, float P_p_suolo, float
    P_T_suolo, float k_freno, const float proiezione[3], const float stato[2],
    float varargout_1[2])
  {
    float Cd;
    float T;
    float V;
    float chiuso;
    float tmp;
    float tmp_0;
    float u0;
    float u1;
    T = P_T_suolo - (P_L_isa * stato[0]);
    V = std::abs(stato[1]);
    Cd = V / std::sqrt((P_gamma_aria * P_R_aria) * T);
    if (k_cd == k_freno) {
      Cd = k_cd * STARPI_Legge_Control_cd_tabella(Cd, apertura, P_Cd_tab,
        P_M_tab, P_delta_tab);
    } else {
      chiuso = STARPI_Legge_Control_cd_tabella(Cd, 0.0F, P_Cd_tab, P_M_tab,
        P_delta_tab);
      Cd = ((STARPI_Legge_Control_cd_tabella(Cd, apertura, P_Cd_tab, P_M_tab,
              P_delta_tab) - chiuso) * k_freno) + (k_cd * chiuso);
    }

    if (proiezione[0] > 0.0F) {
      Cd = std::fmax(0.0F, (proiezione[1] * Cd) + proiezione[2]);
    }

    chiuso = P_R_terra / (P_h_sito + stato[0] + P_R_terra);
    varargout_1[0] = stato[1];
    u0 = T / P_T_suolo;
    u1 = P_g0 / (P_R_aria * P_L_isa);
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

    varargout_1[1] = (-(((((((P_p_suolo * u0) / (P_R_aria * T)) * 0.5F) * P_S) *
                          Cd) * V) / massa) * stato[1]) - ((chiuso * chiuso) *
      P_g0);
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
    std::array<bool, 2> f;
    std::array<bool, 2> g;
    std::array<float, 2> k1;
    std::array<float, 2> k2;
    std::array<float, 2> k3;
    std::array<float, 2> tmp;
    std::array<float, 2> x;
    std::array<float, 2> x_0;
    float P_T_suolo;
    float a;
    float absx;
    float b_x_0;
    float c;
    float fa;
    float h_aperto;
    float h_chiuso;
    float k1_0;
    float mezzo;
    float passo;
    float passo_precedente;
    float r;
    float s;
    float x_tmp_idx_0;
    float x_tmp_idx_1;
    int32_t b_k;
    int32_t exponent;
    int32_t k;
    uint16_t i;
    bool y;
    static const std::array<float, 3> h{ { 0.0F, 1.0F, 0.0F } };

    int32_t exitg3;
    bool exitg1;

    // Outport: '<Root>/delta_req' incorporates:
    //   MATLAB Function: '<S2>/Calcola apertura'

    STARPI_Legge_Controllo_Y.delta_req = (rtNaNF);

    // Outport: '<Root>/iterazioni_brent' incorporates:
    //   MATLAB Function: '<S2>/Calcola apertura'

    STARPI_Legge_Controllo_Y.iterazioni_brent = static_cast<uint16_t>(0U);

    // MATLAB Function: '<S2>/Calcola apertura' incorporates:
    //   Inport: '<Root>/k_corpo'
    //   Inport: '<Root>/k_freno'
    //   Inport: '<Root>/missione'
    //   Inport: '<Root>/stato'

    b_x[0] = STARPI_Legge_Controllo_U.stato.h;
    b_x[1] = STARPI_Legge_Controllo_U.stato.v_z;
    b_x[2] = STARPI_Legge_Controllo_U.stato.m;
    b_x[3] = STARPI_Legge_Controllo_U.missione.h_target_m;
    b_x[4] = STARPI_Legge_Controllo_U.k_corpo;
    b_x[5] = STARPI_Legge_Controllo_U.k_freno;
    for (k = 0; k < static_cast<int8_t>(6); k += static_cast<int32_t>(1)) {
      b_x_0 = b_x[k];
      d[k] = !std::isinf(b_x_0);
      e[k] = !std::isnan(b_x_0);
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
        // Outport: '<Root>/delta_req'
        STARPI_Legge_Controllo_Y.delta_req = 0.0F;
      } else {
        b_x_0 = STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
        P_T_suolo = STARPI_Legge_Controllo_U.missione.T_suolo_K;
        x_tmp_idx_0 = STARPI_Legge_Controllo_U.stato.h;
        x_tmp_idx_1 = STARPI_Legge_Controllo_U.stato.v_z;
        x[0] = STARPI_Legge_Controllo_U.stato.h;
        x[1] = STARPI_Legge_Controllo_U.stato.v_z;
        h_aperto = STARPI_Legge_Controllo_U.stato.m;
        if (STARPI_Legge_Controllo_U.stato.v_z <= 0.0F) {
          h_chiuso = STARPI_Legge_Controllo_U.stato.h;
        } else {
          h_chiuso = (rtNaNF);
          k = 0;
          exitg1 = false;
          while (!exitg1 && (k <= static_cast<int16_t>(299))) {
            STARPI_Leg_apogeo_1dof_anonFcn1(0.0F, h_aperto,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x[0], &k1[0]);
            x_0[0] = (0.1F * k1[0]) + x[0];
            x_0[1] = (0.1F * k1[1]) + x[1];
            STARPI_Leg_apogeo_1dof_anonFcn1(0.0F, h_aperto,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &k2[0]);
            x_0[0] = (0.1F * k2[0]) + x[0];
            x_0[1] = (0.1F * k2[1]) + x[1];
            STARPI_Leg_apogeo_1dof_anonFcn1(0.0F, h_aperto,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &k3[0]);
            x_0[0] = (0.2F * k3[0]) + x[0];
            x_0[1] = (0.2F * k3[1]) + x[1];
            STARPI_Leg_apogeo_1dof_anonFcn1(0.0F, h_aperto,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &tmp[0]);
            k1_0 = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) *
                    0.033333335F) + x[0];
            k1[0] = k1_0;
            f[0] = !std::isinf(k1_0);
            g[0] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) *
                    0.033333335F) + x[1];
            f[1] = !std::isinf(k1_0);
            g[1] = !std::isnan(k1_0);
            b_k = 0;
            while (b_k < static_cast<int8_t>(2)) {
              if (!f[b_k] || !g[b_k]) {
                y = false;
                break;
              } else {
                b_k += static_cast<int32_t>(1);
              }
            }

            if (!y) {
              break;
            } else if (k1_0 <= 0.0F) {
              h_chiuso = x[1] / (x[1] - k1_0);
              h_chiuso = (((3.0F - (2.0F * h_chiuso)) * (h_chiuso * h_chiuso)) *
                          (k1[0] - x[0])) + x[0] + ((((1.0F - h_chiuso) * x[1])
                - (h_chiuso * k1_0)) * ((0.2F * h_chiuso) * (1.0F - h_chiuso)));
              break;
            } else {
              x[0] = k1[0];
              x[1] = k1_0;
              k += static_cast<int32_t>(1);
            }
          }
        }

        x[0] = STARPI_Legge_Controllo_U.stato.h;
        x[1] = STARPI_Legge_Controllo_U.stato.v_z;
        passo = STARPI_Legge_Controllo_U.stato.m;
        if (STARPI_Legge_Controllo_U.stato.v_z <= 0.0F) {
          h_aperto = STARPI_Legge_Controllo_U.stato.h;
        } else {
          h_aperto = (rtNaNF);
          k = 0;
          exitg1 = false;
          while (!exitg1 && (k <= static_cast<int16_t>(299))) {
            STARPI_Leg_apogeo_1dof_anonFcn1(1.0F, passo,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x[0], &k1[0]);
            x_0[0] = (0.1F * k1[0]) + x[0];
            x_0[1] = (0.1F * k1[1]) + x[1];
            STARPI_Leg_apogeo_1dof_anonFcn1(1.0F, passo,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &k2[0]);
            x_0[0] = (0.1F * k2[0]) + x[0];
            x_0[1] = (0.1F * k2[1]) + x[1];
            STARPI_Leg_apogeo_1dof_anonFcn1(1.0F, passo,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &k3[0]);
            x_0[0] = (0.2F * k3[0]) + x[0];
            x_0[1] = (0.2F * k3[1]) + x[1];
            STARPI_Leg_apogeo_1dof_anonFcn1(1.0F, passo,
              STARPI_Legge_Controllo_U.k_corpo,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
              [0], 0.0065F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
              [0], 287.053F, 6.371E+6F, 0.017436625F,
              &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
              [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
              STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &tmp[0]);
            k1_0 = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) *
                    0.033333335F) + x[0];
            k1[0] = k1_0;
            f[0] = !std::isinf(k1_0);
            g[0] = !std::isnan(k1_0);
            k1_0 = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) *
                    0.033333335F) + x[1];
            f[1] = !std::isinf(k1_0);
            g[1] = !std::isnan(k1_0);
            y = true;
            b_k = 0;
            while (b_k < static_cast<int8_t>(2)) {
              if (!f[b_k] || !g[b_k]) {
                y = false;
                break;
              } else {
                b_k += static_cast<int32_t>(1);
              }
            }

            if (!y) {
              break;
            } else if (k1_0 <= 0.0F) {
              h_aperto = x[1] / (x[1] - k1_0);
              h_aperto = (((3.0F - (2.0F * h_aperto)) * (h_aperto * h_aperto)) *
                          (k1[0] - x[0])) + x[0] + ((((1.0F - h_aperto) * x[1])
                - (h_aperto * k1_0)) * ((0.2F * h_aperto) * (1.0F - h_aperto)));
              break;
            } else {
              x[0] = k1[0];
              x[1] = k1_0;
              k += static_cast<int32_t>(1);
            }
          }
        }

        if (!std::isinf(h_chiuso) && !std::isnan(h_chiuso) && (!std::isinf
             (h_aperto) && !std::isnan(h_aperto)) && !(h_aperto > h_chiuso)) {
          if (STARPI_Legge_Controllo_U.missione.h_target_m >= h_chiuso) {
            // Outport: '<Root>/delta_req'
            STARPI_Legge_Controllo_Y.delta_req = 0.0F;
          } else if (STARPI_Legge_Controllo_U.missione.h_target_m <= h_aperto) {
            // Outport: '<Root>/delta_req'
            STARPI_Legge_Controllo_Y.delta_req = 1.0F;
          } else {
            fa = h_chiuso - STARPI_Legge_Controllo_U.missione.h_target_m;
            k1_0 = h_aperto - STARPI_Legge_Controllo_U.missione.h_target_m;
            a = 0.0F;
            h_chiuso = 1.0F;
            c = 0.0F;
            h_aperto = fa;
            passo = 1.0F;
            passo_precedente = 1.0F;
            i = static_cast<uint16_t>(0U);
            do {
              exitg3 = 0;
              if (((k1_0 > 0.0F) && (h_aperto > 0.0F)) || ((k1_0 < 0.0F) &&
                   (h_aperto < 0.0F))) {
                c = a;
                h_aperto = fa;
                passo = h_chiuso - a;
                passo_precedente = passo;
              }

              if (std::abs(h_aperto) < std::abs(k1_0)) {
                a = h_chiuso;
                fa = k1_0;
                h_chiuso = c;
                k1_0 = h_aperto;
                c = a;
                h_aperto = fa;
              }

              mezzo = (c - h_chiuso) / 2.0F;
              absx = std::abs(h_chiuso);
              if (std::isinf(absx) || std::isnan(absx)) {
                absx = (rtNaNF);
              } else if (absx < 2.3509887E-38F) {
                absx = 1.0E-45F;
              } else {
                (void)std::frexp(absx, &exponent);
                absx = std::ldexp(1.0F, exponent - static_cast<int32_t>(24));
              }

              absx = std::fmax(5.0E-7F, 2.0F * absx);
              s = std::abs(k1_0);
              if ((s <= 0.1F) || (std::abs(mezzo) <= absx) || (i ==
                   static_cast<uint8_t>(13))) {
                exitg3 = 1;
              } else {
                if ((std::abs(passo_precedente) >= absx) && (std::abs(fa) > s))
                {
                  s = k1_0 / fa;
                  if (a == c) {
                    a = (2.0F * mezzo) * s;
                    fa = 1.0F - s;
                  } else {
                    fa /= h_aperto;
                    r = k1_0 / h_aperto;
                    a = ((((2.0F * mezzo) * fa) * (fa - r)) - ((h_chiuso - a) *
                          (r - 1.0F))) * s;
                    fa = ((fa - 1.0F) * (r - 1.0F)) * (s - 1.0F);
                  }

                  if (a > 0.0F) {
                    fa = -fa;
                  }

                  a = std::abs(a);
                  if ((2.0F * a) < std::fmin(((3.0F * mezzo) * fa) - std::abs
                       (absx * fa), std::abs(passo_precedente * fa))) {
                    passo_precedente = passo;
                    passo = a / fa;
                  } else {
                    passo = mezzo;
                    passo_precedente = mezzo;
                  }
                } else {
                  passo = mezzo;
                  passo_precedente = mezzo;
                }

                a = h_chiuso;
                fa = k1_0;
                if (std::abs(passo) > absx) {
                  h_chiuso += passo;
                } else {
                  if (std::isnan(mezzo)) {
                    mezzo = (rtNaNF);
                  } else if (mezzo < 0.0F) {
                    mezzo = -1.0F;
                  } else {
                    mezzo = (mezzo > 0.0F) ? 1.0F : 0.0F;
                  }

                  h_chiuso += mezzo * absx;
                }

                x[0] = x_tmp_idx_0;
                x[1] = x_tmp_idx_1;
                mezzo = STARPI_Legge_Controllo_U.stato.m;
                if (x_tmp_idx_1 <= 0.0F) {
                  absx = x_tmp_idx_0;
                } else {
                  absx = (rtNaNF);
                  k = 0;
                  exitg1 = false;
                  while (!exitg1 && (k <= static_cast<int16_t>(299))) {
                    STARPI_Leg_apogeo_1dof_anonFcn1(h_chiuso, mezzo,
                      STARPI_Legge_Controllo_U.k_corpo,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                      [0], 0.0065F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                      [0], 287.053F, 6.371E+6F, 0.017436625F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                      [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
                      STARPI_Legge_Controllo_U.k_freno, &h[0], &x[0], &k1[0]);
                    x_0[0] = (0.1F * k1[0]) + x[0];
                    x_0[1] = (0.1F * k1[1]) + x[1];
                    STARPI_Leg_apogeo_1dof_anonFcn1(h_chiuso, mezzo,
                      STARPI_Legge_Controllo_U.k_corpo,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                      [0], 0.0065F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                      [0], 287.053F, 6.371E+6F, 0.017436625F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                      [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
                      STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &k2[0]);
                    x_0[0] = (0.1F * k2[0]) + x[0];
                    x_0[1] = (0.1F * k2[1]) + x[1];
                    STARPI_Leg_apogeo_1dof_anonFcn1(h_chiuso, mezzo,
                      STARPI_Legge_Controllo_U.k_corpo,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                      [0], 0.0065F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                      [0], 287.053F, 6.371E+6F, 0.017436625F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                      [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
                      STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &k3[0]);
                    x_0[0] = (0.2F * k3[0]) + x[0];
                    x_0[1] = (0.2F * k3[1]) + x[1];
                    STARPI_Leg_apogeo_1dof_anonFcn1(h_chiuso, mezzo,
                      STARPI_Legge_Controllo_U.k_corpo,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.Cd_tab
                      [0], 0.0065F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.M_tab
                      [0], 287.053F, 6.371E+6F, 0.017436625F,
                      &STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.delta_tab
                      [0], 9.80665F, 1.4F, 145.0F, b_x_0, P_T_suolo,
                      STARPI_Legge_Controllo_U.k_freno, &h[0], &x_0[0], &tmp[0]);
                    k1_0 = (((2.0F * k2[0]) + k1[0] + (2.0F * k3[0]) + tmp[0]) *
                            0.033333335F) + x[0];
                    k1[0] = k1_0;
                    f[0] = !std::isinf(k1_0);
                    g[0] = !std::isnan(k1_0);
                    k1_0 = (((2.0F * k2[1]) + k1[1] + (2.0F * k3[1]) + tmp[1]) *
                            0.033333335F) + x[1];
                    f[1] = !std::isinf(k1_0);
                    g[1] = !std::isnan(k1_0);
                    y = true;
                    b_k = 0;
                    while (b_k < static_cast<int8_t>(2)) {
                      if (!f[b_k] || !g[b_k]) {
                        y = false;
                        break;
                      } else {
                        b_k += static_cast<int32_t>(1);
                      }
                    }

                    if (!y) {
                      break;
                    } else if (k1_0 <= 0.0F) {
                      mezzo = x[1] / (x[1] - k1_0);
                      absx = (((3.0F - (2.0F * mezzo)) * (mezzo * mezzo)) * (k1
                               [0] - x[0])) + x[0] + ((((1.0F - mezzo) * x[1]) -
                        (mezzo * k1_0)) * ((0.2F * mezzo) * (1.0F - mezzo)));
                      break;
                    } else {
                      x[0] = k1[0];
                      x[1] = k1_0;
                      k += static_cast<int32_t>(1);
                    }
                  }
                }

                k1_0 = absx - STARPI_Legge_Controllo_U.missione.h_target_m;
                STARPI_Legge_Controllo_Y.iterazioni_brent = static_cast<uint16_t>
                  (static_cast<int32_t>(static_cast<int32_t>(i) +
                    static_cast<int32_t>(1)));
                if (std::isinf(k1_0) || std::isnan(k1_0)) {
                  exitg3 = 1;
                } else {
                  i = static_cast<uint16_t>(static_cast<int32_t>
                    (static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                }
              }
            } while (exitg3 == static_cast<int8_t>(0));

            if (!std::isinf(k1_0) && !std::isnan(k1_0)) {
              // Outport: '<Root>/delta_req'
              STARPI_Legge_Controllo_Y.delta_req = h_chiuso;
            }
          }
        }
      }
    }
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
