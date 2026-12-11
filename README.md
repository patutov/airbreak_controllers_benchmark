# Benchmark della legge di controllo StarPi

<!-- StarPi benchmark report -->

Questo progetto misura il tempo di calcolo di un aggiornamento della legge di controllo dell’aerofreno su ESP32. Il banco passa a ogni controllore la stessa sequenza di 879 stati di salita, a partire da 1.503,1 m sopra la rampa. Ogni stato contiene anche le condizioni di missione e i fattori di correzione del Cd.

Il replay rappresenta campioni di volo distanziati di 20 ms. Il programma li esegue in sequenza e misura la durata di `step()` con `micros()`. L’inizializzazione, il passaggio degli ingressi, la lettura delle uscite e la stampa delle righe sono fuori dall’intervallo misurato. Il riferimento per la latenza del singolo aggiornamento è 20.000 µs.

## Configurazione

| Libreria | Predittore | Versione del modello |
|---|---|---:|
| `M3DOF` | RK4 nel tempo a 0,5 s | 1.6 |
| `M3DOF_vz` | RK4 in velocità verticale con passo massimo di 8 m/s | 1.6 |
| `M1DOF` | Integrazione verticale a densità variabile con passo di 0,2 s | 1.2 |
| `Chiusa` | Formula a densità esponenziale | 1.6 |
| `Semplificata` | Formula a densità costante | 1.2 |

Il progetto PlatformIO usa `esp32dev`, framework Arduino, C++17 e ottimizzazione `-O3`. La porta seriale del banco è configurata a 115.200 baud.

`M3DOF`, `M3DOF_vz` e `Chiusa` esportano `predizioni_totali`. `M1DOF` e `Semplificata` esportano `iterazioni_brent` e valutano entrambi gli estremi per ogni stato valido del replay. Per queste due librerie il conteggio totale si ricava aggiungendo 2 alle iterazioni riportate. Il confronto include quindi sia il predittore sia la versione della ricerca dell’apertura.

## Misure sulla scheda

Hardware rilevato dal firmware **ESP32-D0WD-V3 a 240 MHz**.

L’acquisizione usa una copia del banco che stampa tutti i campioni al termine di ogni replay. I dati includono i replay completi acquisiti da ciascun firmware. Il valore p95 è il campione di rango `ceil(0,95 × N)` dopo l’ordinamento per durata. La colonna µs per predizione è il tempo totale diviso per le chiamate complessive e comprende il lavoro del controllore attorno alle predizioni.

| Libreria | Replay | Step | Media µs | Mediana µs | p95 µs | Max µs | Oltre 20 ms |
|---|---:|---:|---:|---:|---:|---:|---:|
| `M3DOF` | 5 | 4 395 | 1 128,4 | 871,0 | 4 122 | 10 593 | 0 |
| `M3DOF_vz` | 5 | 4 395 | 789,1 | 572,0 | 2 971 | 8 255 | 0 |
| `M1DOF` | 5 | 4 395 | 8 581,9 | 6 887,0 | 20 626 | 22 705 | 355 |
| `Chiusa` | 5 | 4 395 | 222,2 | 198,0 | 426 | 1 592 | 0 |
| `Semplificata` | 5 | 4 395 | 44,8 | 45,0 | 76 | 642 | 0 |

| Libreria | Predizioni per step | Step con una predizione | µs per predizione | Comandi non finiti |
|---|---:|---:|---:|---:|
| `M3DOF` | 1,25 | 3 870 | 900,9 | 0 |
| `M3DOF_vz` | 1,25 | 3 880 | 632,3 | 0 |
| `M1DOF` | 3,96 | 0 | 2 165,8 | 10 |
| `Chiusa` | 3,05 | 1 045 | 72,9 | 0 |
| `Semplificata` | 3,92 | 0 | 11,4 | 0 |

`Semplificata` ha la mediana più bassa, pari a 45,0 µs. Il massimo osservato è 22 705 µs per `M1DOF`.

## Compilazione

Le dimensioni comprendono il firmware Arduino, il replay e il banco.

| Libreria | Flash, byte | RAM statica, byte |
|---|---:|---:|
| `M3DOF` | 330 533 | 32 020 |
| `M3DOF_vz` | 332 993 | 32 020 |
| `M1DOF` | 329 097 | 32 020 |
| `Chiusa` | 334 869 | 32 020 |
| `Semplificata` | 325 421 | 32 020 |
