#include <Arduino.h>

/***************SCELTA DEL CONTROLLORE***************/

// #include <M3DOF/STARPI_Legge_Controllo.h>
// #include <M3DOF_vz/STARPI_Legge_Controllo.h>
// #include <M1DOF/STARPI_Legge_Controllo.h>
#include <Chiusa/STARPI_Legge_Controllo.h>
// #include <Semplificata/STARPI_Legge_Controllo.h>

/***************************************************/

#include <STARPI_Legge_Controllo_Replay.hpp>

#include <array>
#include <cstdint>
#include <iterator>

static_assert(__cplusplus >= 201703L, "Serve almeno C++17");


namespace Replay {
  Airbrake::Controllore::ExtU_STARPI_Legge_Controllo_T ingressi(const Campione& campione) {
    return {
        {campione.stato.h, campione.stato.v_est, campione.stato.v_nord, campione.stato.v_z, campione.stato.rho, campione.stato.a, campione.stato.H, campione.stato.alfa_t, campione.stato.m},
        {campione.missione.p_suolo_Pa, campione.missione.T_suolo_K, campione.missione.h_target_m},
        campione.k_corpo, campione.k_freno
    };
  }
}


void setup() {

  Serial.begin(115200);
  

  Serial.println("\n*************Inizio benchmark***************\n");

}

void loop() {

  static uint16_t prova;

  // Serial.println("----------------------------------------");
  // Serial.print("Prova: ");
  // Serial.println(++prova);
  // Serial.println("----------------------------------------");

  Serial.printf("\n=== INIZIO PROVA %u ===\n", static_cast<unsigned>(++prova));


  Airbrake::Controllore controllore;
  controllore.initialize();

  constexpr auto n_campioni = std::size(Replay::campioni);

  static std::array<uint32_t, n_campioni> tempi;
  static std::array<Airbrake::Controllore::ExtY_STARPI_Legge_Controllo_T, n_campioni> uscite;

  uint32_t counter = 0;
  for (const auto& campione : Replay::campioni) {
    

    auto ingresso = Replay::ingressi(campione);
    ingresso.passo_rk4_s  = 0.5f;  // M3DOF, secondi
    ingresso.passo_vz_m_s = 8.0f;  // M3DOF_vz, m/s

    controllore.setExternalInputs(&ingresso);
    
    uint32_t start_time = micros();

    controllore.step();
    
    uint32_t end_time = micros();

    const auto& out = controllore.getExternalOutputs();
  
    uscite[counter] = out;
    tempi[counter++] = end_time - start_time; 

  }  
  controllore.terminate();

  

Serial.printf("%8s %12s %12s %12s\n", "Camp.", "Step [us]", "Iter.", "us/iter");

for (std::size_t i = 0; i < n_campioni; i += 20) {
    const auto iterazioni = uscite[i].predizioni_totali; 

    Serial.printf("%8zu %12lu %12u ",
                  i + 1,
                  static_cast<unsigned long>(tempi[i]),
                  static_cast<unsigned>(iterazioni));

    Serial.printf("%12.2f\n", static_cast<double>(tempi[i]) / iterazioni);
    
}

  Serial.printf("=== FINE PROVA %u ===\n", static_cast<unsigned>(prova));
  

  delay(6000);




}
