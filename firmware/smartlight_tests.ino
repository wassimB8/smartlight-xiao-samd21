/*
 * Projet SmartLight - Carte à base de Seeeduino XIAO SAMD21
 * SAÉ 1.01 - BUT GEII
 * Squelette matériel et initialisation des entrées/sorties
 */

// Entrées capteurs et IHM
#define PIN_LIGHT1   A0   // Phototransistor SFH3711
#define PIN_IR       1    // Récepteur infrarouge TSOP4838
#define PIN_BP1      2    // Bouton poussoir 1 (pull-up externe)
#define PIN_BP2      3    // Bouton poussoir 2 (pull-up externe)

// Sorties LEDs et puissance
#define PIN_LED_WS   10   // Commande bande WS2812B (via adaptation 3.3V -> 5V)
#define PIN_LED2     8    // LED de statut
#define PIN_RGB_R    6    // LED RGB - Rouge
#define PIN_RGB_G    7    // LED RGB - Vert
#define PIN_RGB_B    9    // LED RGB - Bleu / PWM MOSFET lampe 7V

void setup() {
  Serial.begin(9600);

  pinMode(PIN_BP1, INPUT);
  pinMode(PIN_BP2, INPUT);

  pinMode(PIN_LED_WS, OUTPUT);
  pinMode(PIN_LED2, OUTPUT);
  pinMode(PIN_RGB_R, OUTPUT);
  pinMode(PIN_RGB_G, OUTPUT);
  pinMode(PIN_RGB_B, OUTPUT);
}

void loop() {
  // En cours de développement :
  // - Lecture analogique (phototransistor) et I2C (VEML7700)
  // - Décodage télécommande IR (IRremote)
  // - Machine à états (modes manuel, automatique, configuration)
}
