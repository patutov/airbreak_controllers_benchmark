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
// C/C++ source code generated on : Fri Dec 11 03:34:15 2026
//
// Target selection: ert.tlc
// Embedded hardware selection: Generic->32-bit Embedded Processor
// Code generation objectives:
//    1. Execution efficiency
//    2. MISRA CPP:2023 guidelines
// Validation result: Not run
//
#include "STARPI_Legge_Controllo.h"
#include <stdint.h>
#include <cmath>
#include <array>
#include <stdbool.h>
#include <limits>

extern float rt_hypotf_snf(float u0, float u1);
extern float rt_powf_snf(float u0, float u1);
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

float rt_hypotf_snf(float u0, float u1)
{
  float a;
  float b;
  float y;
  a = std::abs(u0);
  b = std::abs(u1);
  if (a < b) {
    a /= b;
    y = std::sqrt((a * a) + 1.0F) * b;
  } else if (a > b) {
    b /= a;
    y = std::sqrt((b * b) + 1.0F) * a;
  } else if (std::isnan(b)) {
    y = (rtNaNF);
  } else {
    y = a * 1.4142135F;
  }

  return y;
}

float rt_powf_snf(float u0, float u1)
{
  float y;
  if (std::isnan(u0) || std::isnan(u1)) {
    y = (rtNaNF);
  } else {
    float tmp;
    float tmp_0;
    tmp = std::abs(u0);
    tmp_0 = std::abs(u1);
    if (std::isinf(u1)) {
      if (tmp == 1.0F) {
        y = 1.0F;
      } else if (tmp > 1.0F) {
        if (u1 > 0.0F) {
          y = (rtInfF);
        } else {
          y = 0.0F;
        }
      } else if (u1 > 0.0F) {
        y = 0.0F;
      } else {
        y = (rtInfF);
      }
    } else if (tmp_0 == 0.0F) {
      y = 1.0F;
    } else if (tmp_0 == 1.0F) {
      if (u1 > 0.0F) {
        y = u0;
      } else {
        y = 1.0F / u0;
      }
    } else if (u1 == 2.0F) {
      y = u0 * u0;
    } else if ((u1 == 0.5F) && (u0 >= 0.0F)) {
      y = std::sqrt(u0);
    } else if ((u0 < 0.0F) && (u1 > std::floor(u1))) {
      y = (rtNaNF);
    } else {
      y = std::pow(u0, u1);
    }
  }

  return y;
}

namespace Airbrake
{
  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::STARPI_Legge_Controll_e1_expint(float x)
  {
    std::array<float, 25> b_x;
    float E;
    if (x <= 0.0F) {
      E = (rtInfF);
    } else if (x <= 1.0F) {
      float b;
      for (int32_t k{0}; k < static_cast<int8_t>(25); k += static_cast<int32_t>
           (1)) {
        b_x[k] = -x / (static_cast<float>(k) + 1.0F);
      }

      for (int32_t k{0}; k < static_cast<int8_t>(24); k += static_cast<int32_t>
           (1)) {
        b_x[k + static_cast<int32_t>(1)] *= b_x[k];
      }

      for (int32_t k{0}; k < static_cast<int8_t>(25); k += static_cast<int32_t>
           (1)) {
        b_x[k] /= static_cast<float>(k) + 1.0F;
      }

      b = b_x[0];
      for (int32_t k{0}; k < static_cast<int8_t>(24); k += static_cast<int32_t>
           (1)) {
        b += b_x[k + static_cast<int32_t>(1)];
      }

      E = -0.5772157F - std::log(x) - b;
    } else {
      float b;
      float c;
      float d;
      float h;
      int32_t k;
      b = x + 1.0F;
      c = 1.0E+30F;
      d = 1.0F / (x + 1.0F);
      h = d;
      k = 1;
      while ((k - static_cast<int32_t>(1)) < static_cast<int8_t>(60)) {
        float del;
        int32_t an;
        an = -k * k;
        b += 2.0F;
        d = 1.0F / ((static_cast<float>(an) * d) + b);
        c = (static_cast<float>(an) / c) + b;
        del = c * d;
        h *= del;
        if (std::abs(del - 1.0F) < 1.0E-6) {
          break;
        } else {
          k += static_cast<int32_t>(1);
        }
      }

      E = h * std::exp(-x);
    }

    return E;
  }

  // Function for MATLAB Function: '<S2>/Calcola apertura'
  float Controllore::ST_starpi_legge_apogeo_anonFcn3(float
    predizione_workspace_nav_h, float predizione_workspace_nav_v_z, float
    predizione_workspace_nav_H, float predizione_workspace_nav_k_cd, uint16_t
    predizione_workspace_P_N_newton, float predizione_workspace_P_vz_min_p,
    float predizione_workspace_P_tol_newt, float predizione_workspace_k_freno,
    float predizione_workspace_dati_salit, const float
    predizione_workspace_dati_polar[3], float predizione_workspace_dati_scala,
    float obiettivo, float apertura)
  {
    float b_varargout_1;
    float ds;
    float termine;
    float x0;
    int32_t k;
    bool exitg1;
    b_varargout_1 = predizione_workspace_nav_h + predizione_workspace_dati_salit;
    if (!(predizione_workspace_nav_v_z < predizione_workspace_P_vz_min_p)) {
      x0 = ((((((apertura * predizione_workspace_dati_polar[2]) +
                predizione_workspace_dati_polar[1]) * apertura) *
              predizione_workspace_k_freno) + (predizione_workspace_nav_k_cd *
              predizione_workspace_dati_polar[0])) * (2.0F *
             predizione_workspace_dati_scala)) * predizione_workspace_nav_H;
      if (!(x0 < 1.0E-9)) {
        termine = (predizione_workspace_dati_salit / predizione_workspace_nav_H)
          * std::exp(-x0);
        b_varargout_1 = STARPI_Legge_Controll_e1_expint(x0) + termine;
        termine = std::fmax(x0 * std::exp(-termine), 1.0E-12F);
        k = 0;
        exitg1 = false;
        while (!exitg1 && (k <= (static_cast<int32_t>
                 (predizione_workspace_P_N_newton) - static_cast<int32_t>(1))))
        {
          ds = (STARPI_Legge_Controll_e1_expint(termine) - b_varargout_1) / std::
            exp(-termine);
          if ((std::abs(ds) * predizione_workspace_nav_H) <=
              predizione_workspace_P_tol_newt) {
            exitg1 = true;
          } else {
            ds = termine * std::exp(std::fmin(std::fmax(ds, -2.0F), 2.0F));
            if (ds == termine) {
              break;
            } else {
              termine = ds;
              k += static_cast<int32_t>(1);
            }
          }
        }

        b_varargout_1 = (std::log(x0 / termine) * predizione_workspace_nav_H) +
          predizione_workspace_nav_h;
      }
    }

    return b_varargout_1 - obiettivo;
  }
}

namespace Airbrake
{
  // Model step function
  void Controllore::step()
  {
    std::array<bool, 6> d;
    std::array<float, 3> dati_polare;
    std::array<bool, 6> e;
    std::array<float, 6> x;
    float A;
    float B;
    float a;
    float absx;
    float b;
    float b_p;
    float fa;
    float mezzo;
    float passo_precedente;
    float r;
    float rtb_delta_req;
    float s;
    float u1;
    float vh;
    float x_0;
    int32_t exitg2;
    int32_t exponent;
    int32_t i_0;
    int32_t k;
    uint16_t i;
    uint16_t iterazioni;
    bool b_y;
    bool guard1;

    // MATLAB Function: '<S2>/Calcola apertura' incorporates:
    //   UnitDelay: '<Root>/Apertura richiesta precedente'

    b = STARPI_Legge_Controllo_DW.Aperturarichiestaprecedente_DST;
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

    x[0] = STARPI_Legge_Controllo_U.stato.h;
    x[1] = STARPI_Legge_Controllo_U.stato.v_z;
    x[2] = STARPI_Legge_Controllo_U.stato.m;
    x[3] = STARPI_Legge_Controllo_U.missione.h_target_m;
    x[4] = STARPI_Legge_Controllo_U.k_corpo;
    x[5] = STARPI_Legge_Controllo_U.k_freno;
    for (k = 0; k < static_cast<int8_t>(6); k += static_cast<int32_t>(1)) {
      x_0 = x[k];
      d[k] = !std::isinf(x_0);
      e[k] = !std::isnan(x_0);
    }

    b_y = true;
    k = 0;
    while (k < static_cast<int8_t>(6)) {
      if (!d[k] || !e[k]) {
        b_y = false;
        break;
      } else {
        k += static_cast<int32_t>(1);
      }
    }

    if (b_y && !(STARPI_Legge_Controllo_U.stato.m <= 0.0F) &&
        !(STARPI_Legge_Controllo_U.k_corpo < 0.0F) &&
        !(STARPI_Legge_Controllo_U.k_freno < 0.0F)) {
      if (STARPI_Legge_Controllo_U.stato.v_z <= 0.0F) {
        rtb_delta_req = 0.0F;
      } else {
        x_0 = 6.371E+6F / (STARPI_Legge_Controllo_U.stato.h + 145.0F + 6.371E+6F);
        x_0 = (STARPI_Legge_Controllo_U.stato.v_z *
               STARPI_Legge_Controllo_U.stato.v_z) / (((x_0 * x_0) * 9.80665F) *
          2.0F);
        dati_polare[0] = 0.0F;
        dati_polare[1] = 0.0F;
        dati_polare[2] = 0.0F;
        vh = 0.0F;
        if (STARPI_Legge_Controllo_U.stato.v_z >= 8.0F) {
          vh = rt_hypotf_snf(STARPI_Legge_Controllo_U.stato.v_est,
                             STARPI_Legge_Controllo_U.stato.v_nord);
          A = STARPI_Legge_Controllo_U.stato.v_z /
            STARPI_Legge_Controllo_U.stato.a;
          B = vh / STARPI_Legge_Controllo_U.stato.a;
          A *= A;
          B *= B;
          if (A < 1.0E-10) {
            a = rt_powf_snf(B, 0.5F);
            fa = B;
            B = rt_powf_snf(B, 1.5F);
          } else {
            u1 = A + B;
            b_p = 2.0F / (A * A);
            passo_precedente = rt_powf_snf(u1, 2.5F);
            absx = rt_powf_snf(B, 2.5F);
            a = ((passo_precedente / 2.5F) - ((B * rt_powf_snf(u1, 1.5F)) / 1.5F)
                 - ((absx / 2.5F) - ((B * rt_powf_snf(B, 1.5F)) / 1.5F))) * b_p;
            fa = ((rt_powf_snf(u1, 3.0F) / 3.0F) - (((u1 * u1) * B) / 2.0F) -
                  ((rt_powf_snf(B, 3.0F) / 3.0F) - (((B * B) * B) / 2.0F))) *
              b_p;
            B = ((rt_powf_snf(u1, 3.5F) / 3.5F) - ((B * passo_precedente) / 2.5F)
                 - ((rt_powf_snf(B, 3.5F) / 3.5F) - ((B * absx) / 2.5F))) * b_p;
          }

          k = 0;
          for (i_0 = 0; i_0 < static_cast<int8_t>(3); i_0 += static_cast<int32_t>
               (1)) {
            dati_polare[i_0] =
              (STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
               [k + static_cast<int32_t>(1)] * a) +
              STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd[
              k] +
              (STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
               [k + static_cast<int32_t>(2)] * fa) +
              (STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa.a_Cd
               [k + static_cast<int32_t>(3)] * B);
            k += static_cast<int32_t>(4);
          }

          vh /= STARPI_Legge_Controllo_U.stato.v_z;
          vh *= vh;
          if (vh < 1.0E-10) {
            vh = 1.0F;
          } else {
            A = std::sqrt(vh + 1.0F);
            vh = (((vh + 2.0F) / 2.0F) * A) - (std::log((vh + 2.0F + (2.0F * A))
              / vh) * ((vh * vh) / 4.0F));
          }

          vh *= ((0.5F * STARPI_Legge_Controllo_U.stato.rho) * 0.017436625F) /
            STARPI_Legge_Controllo_U.stato.m;
          b_y = ((dati_polare[1] >= 0.0F) && (((2.0F * dati_polare[2]) +
                   dati_polare[1]) >= 0.0F));
        }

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
          A = ST_starpi_legge_apogeo_anonFcn3(STARPI_Legge_Controllo_U.stato.h,
            STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.H,
            STARPI_Legge_Controllo_U.k_corpo, 10, 8.0F, 0.001F,
            STARPI_Legge_Controllo_U.k_freno, x_0, &dati_polare[0], vh,
            STARPI_Legge_Controllo_U.missione.h_target_m, 0.0F);

          // Outport: '<Root>/predizioni_totali'
          STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>(1U);
          if (!std::isinf(A) && !std::isnan(A)) {
            rtb_delta_req = (A > 0.0F) ? 1.0F : 0.0F;
          }
        } else {
          guard1 = false;
          if (b_y) {
            A = ST_starpi_legge_apogeo_anonFcn3(STARPI_Legge_Controllo_U.stato.h,
              STARPI_Legge_Controllo_U.stato.v_z,
              STARPI_Legge_Controllo_U.stato.H, STARPI_Legge_Controllo_U.k_corpo,
              10, 8.0F, 0.001F, STARPI_Legge_Controllo_U.k_freno, x_0,
              &dati_polare[0], vh, STARPI_Legge_Controllo_U.missione.h_target_m,
              b);

            // Outport: '<Root>/predizioni_totali'
            STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>
              (1U);
            if (std::isinf(A) || std::isnan(A)) {
            } else if (((b == 0.0F) && (A <= 0.0F)) || ((b == 1.0F) && (A > 0.0F)))
            {
              rtb_delta_req = b;
            } else if ((b > 0.0F) && (b < 1.0F) && (std::abs(A) <= 0.1F)) {
              rtb_delta_req = b;
            } else {
              if (A > 0.0F) {
                a = b;
                fa = A;
                b = 1.0F;
                A = ST_starpi_legge_apogeo_anonFcn3
                  (STARPI_Legge_Controllo_U.stato.h,
                   STARPI_Legge_Controllo_U.stato.v_z,
                   STARPI_Legge_Controllo_U.stato.H,
                   STARPI_Legge_Controllo_U.k_corpo, 10, 8.0F, 0.001F,
                   STARPI_Legge_Controllo_U.k_freno, x_0, &dati_polare[0], vh,
                   STARPI_Legge_Controllo_U.missione.h_target_m, 1.0F);
              } else {
                a = 0.0F;
                fa = ST_starpi_legge_apogeo_anonFcn3
                  (STARPI_Legge_Controllo_U.stato.h,
                   STARPI_Legge_Controllo_U.stato.v_z,
                   STARPI_Legge_Controllo_U.stato.H,
                   STARPI_Legge_Controllo_U.k_corpo, 10, 8.0F, 0.001F,
                   STARPI_Legge_Controllo_U.k_freno, x_0, &dati_polare[0], vh,
                   STARPI_Legge_Controllo_U.missione.h_target_m, 0.0F);
              }

              guard1 = true;
            }
          } else {
            a = 0.0F;
            fa = ST_starpi_legge_apogeo_anonFcn3
              (STARPI_Legge_Controllo_U.stato.h,
               STARPI_Legge_Controllo_U.stato.v_z,
               STARPI_Legge_Controllo_U.stato.H,
               STARPI_Legge_Controllo_U.k_corpo, 10, 8.0F, 0.001F,
               STARPI_Legge_Controllo_U.k_freno, x_0, &dati_polare[0], vh,
               STARPI_Legge_Controllo_U.missione.h_target_m, 0.0F);
            b = 1.0F;
            A = ST_starpi_legge_apogeo_anonFcn3(STARPI_Legge_Controllo_U.stato.h,
              STARPI_Legge_Controllo_U.stato.v_z,
              STARPI_Legge_Controllo_U.stato.H, STARPI_Legge_Controllo_U.k_corpo,
              10, 8.0F, 0.001F, STARPI_Legge_Controllo_U.k_freno, x_0,
              &dati_polare[0], vh, STARPI_Legge_Controllo_U.missione.h_target_m,
              1.0F);
            guard1 = true;
          }

          if (guard1) {
            // Outport: '<Root>/predizioni_totali'
            STARPI_Legge_Controllo_Y.predizioni_totali = static_cast<uint16_t>
              (2U);
            if (!std::isinf(fa) && !std::isnan(fa) && (!std::isinf(A) && !std::
                 isnan(A)) && !(A > fa)) {
              if (fa <= 0.0F) {
                rtb_delta_req = 0.0F;
              } else if (A >= 0.0F) {
                rtb_delta_req = 1.0F;
              } else {
                B = a;
                b_p = fa;
                u1 = b - a;
                passo_precedente = u1;
                iterazioni = static_cast<uint16_t>(0U);
                i = static_cast<uint16_t>(0U);
                do {
                  exitg2 = 0;
                  if (((A > 0.0F) && (b_p > 0.0F)) || ((A < 0.0F) && (b_p < 0.0F)))
                  {
                    B = a;
                    b_p = fa;
                    u1 = b - a;
                    passo_precedente = u1;
                  }

                  if (std::abs(b_p) < std::abs(A)) {
                    a = b;
                    fa = A;
                    b = B;
                    A = b_p;
                    B = a;
                    b_p = fa;
                  }

                  mezzo = (B - b) / 2.0F;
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
                  s = std::abs(A);
                  if ((s <= 0.1F) || (std::abs(mezzo) <= absx) || (i ==
                       static_cast<uint8_t>(13))) {
                    exitg2 = 1;
                  } else {
                    if ((std::abs(passo_precedente) >= absx) && (std::abs(fa) >
                         s)) {
                      s = A / fa;
                      if (a == B) {
                        a = (2.0F * mezzo) * s;
                        fa = 1.0F - s;
                      } else {
                        fa /= b_p;
                        r = A / b_p;
                        a = ((((2.0F * mezzo) * fa) * (fa - r)) - ((b - a) * (r
                               - 1.0F))) * s;
                        fa = ((fa - 1.0F) * (r - 1.0F)) * (s - 1.0F);
                      }

                      if (a > 0.0F) {
                        fa = -fa;
                      }

                      a = std::abs(a);
                      if ((2.0F * a) < std::fmin(((3.0F * mezzo) * fa) - std::
                           abs(absx * fa), std::abs(passo_precedente * fa))) {
                        passo_precedente = u1;
                        u1 = a / fa;
                      } else {
                        u1 = mezzo;
                        passo_precedente = mezzo;
                      }
                    } else {
                      u1 = mezzo;
                      passo_precedente = mezzo;
                    }

                    a = b;
                    fa = A;
                    if (std::abs(u1) > absx) {
                      b += u1;
                    } else {
                      if (std::isnan(mezzo)) {
                        A = (rtNaNF);
                      } else if (mezzo < 0.0F) {
                        A = -1.0F;
                      } else {
                        A = (mezzo > 0.0F) ? 1.0F : 0.0F;
                      }

                      b += A * absx;
                    }

                    A = ST_starpi_legge_apogeo_anonFcn3
                      (STARPI_Legge_Controllo_U.stato.h,
                       STARPI_Legge_Controllo_U.stato.v_z,
                       STARPI_Legge_Controllo_U.stato.H,
                       STARPI_Legge_Controllo_U.k_corpo, 10, 8.0F, 0.001F,
                       STARPI_Legge_Controllo_U.k_freno, x_0, &dati_polare[0],
                       vh, STARPI_Legge_Controllo_U.missione.h_target_m, b);
                    iterazioni = static_cast<uint16_t>(static_cast<int32_t>(
                      static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                    if (std::isinf(A) || std::isnan(A)) {
                      exitg2 = 1;
                    } else {
                      i = static_cast<uint16_t>(static_cast<int32_t>(
                        static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                    }
                  }
                } while (exitg2 == static_cast<int8_t>(0));

                // Outport: '<Root>/predizioni_totali'
                STARPI_Legge_Controllo_Y.predizioni_totali =
                  static_cast<uint16_t>(static_cast<int32_t>(static_cast<int32_t>
                  (iterazioni) + static_cast<int32_t>(2)));
                if (!std::isinf(A) && !std::isnan(A)) {
                  rtb_delta_req = b;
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
