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
// C/C++ source code generated on : Fri Dec 11 00:13:35 2026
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
  float Controllore::ST_starpi_legge_apogeo_anonFcn1(float nav_h, float
    nav_v_est, float nav_v_nord, float nav_v_z, float nav_m, float nav_rho,
    float nav_a, float nav_k_cd, const struct_D3wTRYi4RzstBDEDiZb7uF *P, float
    k_freno, float apertura)
  {
    std::array<float, 3> c_x;
    float B;
    float absxk;
    float scale;
    float t;
    float varargout_1;
    int32_t exitg1;
    int32_t k;
    varargout_1 = nav_h;
    if (!(nav_v_z <= 0.0F)) {
      scale = 1.2924697E-26F;
      absxk = nav_v_est - STARPI_Legge_Contro_interp1_lin(&P->vento_quote[0],
        &P->vento_x[0], nav_h);
      c_x[0] = absxk;
      absxk = std::abs(absxk);
      if (absxk > 1.2924697E-26F) {
        B = 1.0F;
        scale = absxk;
      } else {
        t = absxk / 1.2924697E-26F;
        B = t * t;
      }

      absxk = nav_v_nord - STARPI_Legge_Contro_interp1_lin(&P->vento_quote[0],
        &P->vento_y[0], nav_h);
      c_x[1] = absxk;
      absxk = std::abs(absxk);
      if (absxk > scale) {
        t = scale / absxk;
        B = ((B * t) * t) + 1.0F;
        scale = absxk;
      } else {
        t = absxk / scale;
        B += t * t;
      }

      c_x[2] = nav_v_z;
      if (nav_v_z > scale) {
        t = scale / nav_v_z;
        B = ((B * t) * t) + 1.0F;
        scale = nav_v_z;
      } else {
        t = nav_v_z / scale;
        B += t * t;
      }

      B = scale * std::sqrt(B);
      if (std::isnan(B)) {
        k = 0;
        do {
          exitg1 = 0;
          if (k < static_cast<int8_t>(3)) {
            if (std::isnan(c_x[k])) {
              exitg1 = 1;
            } else {
              k += static_cast<int32_t>(1);
            }
          } else {
            B = (rtInfF);
            exitg1 = 1;
          }
        } while (exitg1 == static_cast<int8_t>(0));
      }

      B /= nav_a;
      if (nav_k_cd == k_freno) {
        B = nav_k_cd * STARPI_Legge_Control_cd_tabella(B, apertura, &P->Cd_tab[0],
          &P->M_tab[0], &P->delta_tab[0]);
      } else {
        scale = STARPI_Legge_Control_cd_tabella(B, 0.0F, &P->Cd_tab[0],
          &P->M_tab[0], &P->delta_tab[0]);
        B = ((STARPI_Legge_Control_cd_tabella(B, apertura, &P->Cd_tab[0],
               &P->M_tab[0], &P->delta_tab[0]) - scale) * k_freno) + (nav_k_cd *
          scale);
      }

      B = ((nav_rho * B) * P->S) / (2.0F * nav_m);
      scale = P->R_terra / (P->h_sito + nav_h + P->R_terra);
      scale = (scale * scale) * P->g0;
      if (B == 0.0F) {
        varargout_1 = ((nav_v_z * nav_v_z) / (2.0F * scale)) + nav_h;
      } else {
        scale = ((nav_v_z * nav_v_z) * B) / scale;
        absxk = std::abs(scale);
        if ((absxk > 8.388608E+6F) || (std::isinf(scale) || std::isnan(scale)))
        {
          scale = std::log(scale + 1.0F);
        } else if (!(absxk < 1.1920929E-7F)) {
          scale = (scale / (scale + 1.0F - 1.0F)) * std::log(scale + 1.0F);
        } else {
          // no actions
        }

        varargout_1 = (scale / (2.0F * B)) + nav_h;
      }
    }

    return varargout_1;
  }
}

namespace Airbrake
{
  // Model step function
  void Controllore::step()
  {
    std::array<bool, 6> d;
    std::array<bool, 6> e;
    std::array<float, 6> x;
    struct_D3wTRYi4RzstBDEDiZb7uF P;
    float a;
    float absx;
    float c;
    float fa;
    float fc;
    float h_aperto;
    float h_chiuso;
    float mezzo;
    float passo;
    float passo_precedente;
    float r;
    float s;
    int32_t exitg2;
    int32_t exponent;
    int32_t k;
    uint16_t i;
    bool y;

    // MATLAB Function: '<S2>/Calcola apertura'
    P = STARPI_Legge_Controllo_ConstP.Calcolaapertura_STARPI_Legge_Pa;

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

    x[0] = STARPI_Legge_Controllo_U.stato.h;
    x[1] = STARPI_Legge_Controllo_U.stato.v_z;
    x[2] = STARPI_Legge_Controllo_U.stato.m;
    x[3] = STARPI_Legge_Controllo_U.missione.h_target_m;
    x[4] = STARPI_Legge_Controllo_U.k_corpo;
    x[5] = STARPI_Legge_Controllo_U.k_freno;
    for (k = 0; k < static_cast<int8_t>(6); k += static_cast<int32_t>(1)) {
      h_chiuso = x[k];
      d[k] = !std::isinf(h_chiuso);
      e[k] = !std::isnan(h_chiuso);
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
        P.p_suolo = STARPI_Legge_Controllo_U.missione.p_suolo_Pa;
        P.T_suolo = STARPI_Legge_Controllo_U.missione.T_suolo_K;
        h_chiuso = ST_starpi_legge_apogeo_anonFcn1
          (STARPI_Legge_Controllo_U.stato.h,
           STARPI_Legge_Controllo_U.stato.v_est,
           STARPI_Legge_Controllo_U.stato.v_nord,
           STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.m,
           STARPI_Legge_Controllo_U.stato.rho, STARPI_Legge_Controllo_U.stato.a,
           STARPI_Legge_Controllo_U.k_corpo, &P,
           STARPI_Legge_Controllo_U.k_freno, 0.0F);
        h_aperto = ST_starpi_legge_apogeo_anonFcn1
          (STARPI_Legge_Controllo_U.stato.h,
           STARPI_Legge_Controllo_U.stato.v_est,
           STARPI_Legge_Controllo_U.stato.v_nord,
           STARPI_Legge_Controllo_U.stato.v_z, STARPI_Legge_Controllo_U.stato.m,
           STARPI_Legge_Controllo_U.stato.rho, STARPI_Legge_Controllo_U.stato.a,
           STARPI_Legge_Controllo_U.k_corpo, &P,
           STARPI_Legge_Controllo_U.k_freno, 1.0F);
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
            h_aperto -= STARPI_Legge_Controllo_U.missione.h_target_m;
            a = 0.0F;
            h_chiuso = 1.0F;
            c = 0.0F;
            fc = fa;
            passo = 1.0F;
            passo_precedente = 1.0F;
            i = static_cast<uint16_t>(0U);
            do {
              exitg2 = 0;
              if (((h_aperto > 0.0F) && (fc > 0.0F)) || ((h_aperto < 0.0F) &&
                   (fc < 0.0F))) {
                c = a;
                fc = fa;
                passo = h_chiuso - a;
                passo_precedente = passo;
              }

              if (std::abs(fc) < std::abs(h_aperto)) {
                a = h_chiuso;
                fa = h_aperto;
                h_chiuso = c;
                h_aperto = fc;
                c = a;
                fc = fa;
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
              s = std::abs(h_aperto);
              if ((s <= 0.1F) || (std::abs(mezzo) <= absx) || (i ==
                   static_cast<uint8_t>(13))) {
                exitg2 = 1;
              } else {
                if ((std::abs(passo_precedente) >= absx) && (std::abs(fa) > s))
                {
                  s = h_aperto / fa;
                  if (a == c) {
                    a = (2.0F * mezzo) * s;
                    fa = 1.0F - s;
                  } else {
                    fa /= fc;
                    r = h_aperto / fc;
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
                fa = h_aperto;
                if (std::abs(passo) > absx) {
                  h_chiuso += passo;
                } else {
                  if (std::isnan(mezzo)) {
                    h_aperto = (rtNaNF);
                  } else if (mezzo < 0.0F) {
                    h_aperto = -1.0F;
                  } else {
                    h_aperto = (mezzo > 0.0F) ? 1.0F : 0.0F;
                  }

                  h_chiuso += h_aperto * absx;
                }

                h_aperto = ST_starpi_legge_apogeo_anonFcn1
                  (STARPI_Legge_Controllo_U.stato.h,
                   STARPI_Legge_Controllo_U.stato.v_est,
                   STARPI_Legge_Controllo_U.stato.v_nord,
                   STARPI_Legge_Controllo_U.stato.v_z,
                   STARPI_Legge_Controllo_U.stato.m,
                   STARPI_Legge_Controllo_U.stato.rho,
                   STARPI_Legge_Controllo_U.stato.a,
                   STARPI_Legge_Controllo_U.k_corpo, &P,
                   STARPI_Legge_Controllo_U.k_freno, h_chiuso) -
                  STARPI_Legge_Controllo_U.missione.h_target_m;
                STARPI_Legge_Controllo_Y.iterazioni_brent = static_cast<uint16_t>
                  (static_cast<int32_t>(static_cast<int32_t>(i) +
                    static_cast<int32_t>(1)));
                if (std::isinf(h_aperto) || std::isnan(h_aperto)) {
                  exitg2 = 1;
                } else {
                  i = static_cast<uint16_t>(static_cast<int32_t>
                    (static_cast<int32_t>(i) + static_cast<int32_t>(1)));
                }
              }
            } while (exitg2 == static_cast<int8_t>(0));

            if (!std::isinf(h_aperto) && !std::isnan(h_aperto)) {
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
