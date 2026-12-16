# smartlight-xiao-samd21
Carte SmartLight (XIAO SAMD21) : contrôle d'éclairage (lampe 7V / WS2812B), capteurs de lumière, télécommande IR et tests en cours (BUT GEII).
# SmartLight — Système d'éclairage intelligent piloté par XIAO SAMD21

Conception électronique complète (schéma, routage PCB, dimensionnement matériel, validation électrique) et développement du firmware embarqué d'un contrôleur d'éclairage intelligent dans le cadre de la **SAÉ 1.01 (BUT GEII — IUT de Toulon)**.

Le système pilote de manière manuelle ou automatique soit une **lampe de bureau LED basse tension (7 V)**, soit une **bande de LEDs RGB adressables (WS2812B)**, en s'adaptant à la luminosité ambiante de la zone de travail.

---

## 1. Cahier des charges & Spécifications techniques

- **Alimentation d'entrée :** 9 V à 12 V DC non régulée (connecteur bornier `J1` ou Jack `J3`), protégée contre les inversions de polarité (`STTH4R02U`) et les surintensités (fusible réarmable `Polyfuse 2A`).
- **Régulation interne :**
  - Rail **5 V** (`NCP1117-5.0` + diode Schottky `B0540WS-7`) pour l'alimentation du microcontrôleur et de la bande WS2812B.
  - Rail **7 V réglable** (`LM317` avec pont `R3 = 1,1 kΩ` / `R5 = 240 Ω`) dimensionné pour alimenter une lampe LED jusqu'à 1,9 W.
- **Plage de mesure lumineuse :** 10 lux à 2000 lux (vision humaine), filtrage matériel passe-bas du 100 Hz ambiant (`τ ≈ 94 ms`).
- **Gradation lumineuse :** Variation de 0 à 100 % par pas ≤ 5 % via PWM à **1 kHz** (aucun scintillement perceptible).
- **Contrôle distant :** Télécommande infrarouge standard (protocole NEC / RC5 à 38 kHz, portée > 5 m).

---

## 2. Architecture matérielle & Brochage (Seeeduino XIAO SAMD21)

La carte mère accueille une carte fille **Seeeduino XIAO (ARM Cortex-M0+ 32 bits, 48 MHz)** interfacée avec les blocs fonctionnels suivants :

| Bloc fonctionnel | Signal | Broche XIAO | Composants clés | Rôle technique |
| :--- | :--- | :---: | :--- | :--- |
| **Capteur analogique** | `LIGHT1` | `A0` (`D0`) | Phototransistor `SFH3711` + `R1`/`C2` | Mesure de luminosité filtrée (0 – 3,3 V) |
| **Capteur numérique** | `SDA` / `SCL` | `D4` / `D5` | Capteur `VEML7700` (bus I²C 3,3 V) | Mesure de référence en lux et calibration |
| **Réception IR** | `IR` | `D1` | Démodulateur `TSOP4838` + filtre RC | Décodage des trames télécommande 38 kHz |
| **Boutons IHM** | `BP1` / `BP2` | `D2` / `D3` | Boutons poussoirs + pull-up `10 kΩ` | Contrôle local (+ / -) et changement de mode |
| **Indicateurs IHM** | `LED1` / `LED2` / `RGB` | `D6`, `D7`, `D8`, `D9` | LEDs discrètes + LED RGB CMS | Retour visuel du mode actif et configuration |
| **Puissance Lampe** | `RGB_B / PWM` | `D9` | MOSFET N `Q2` + diode roue libre `D6` | Commande PWM de la lampe 7 V (`J9`) |
| **Bande LEDs RGB** | `WS2812_DATA` | `D10` | Adaptation de niveau `FDV303N` (`Q3`) | Conversion logique 3,3 V → 5 V haute vitesse |

---

## 3. Modes de fonctionnement prévus (Firmware)

1. **Mode Manuel (LED verte) :** Réglage progressif de l'intensité (0 – 100 %) via `BP1`/`BP2` ou télécommande IR, et sélection de couleur RGB sur bande WS2812B.
2. **Mode Automatique (LED rouge) :** Allumage et régulation asservis sur la luminosité ambiante avec gestion d'hystérésis autour du seuil configuré en lux.
3. **Modes de Configuration au démarrage (LED RGB) :**
   - *Choix du luminaire* (appui `BP1` au boot) : sélection lampe 7 V ou bande WS2812B.
   - *Réglage du seuil* (appui `BP2` au boot) : ajustement par pas de 100 lux.
   - *Reset usine* (appui simultané `BP1 + BP2` au boot) : restauration des paramètres par défaut (300 lux, 50 %).
4. **Persistance :** Sauvegarde automatique de la configuration en mémoire flash non volatile du SAMD21.

---

## 4. Structure du dépôt

```text
smartlight-xiao-samd21/
├── firmware/
│   └── smartlight_tests.ino    # Initialisation matérielle et squelette des sous-programmes de test
├── docs/
│   ├── Analyse_fonctionnelle   # Diagrammes SysML et analyse des blocs système
│   └── Dimensionnement_carte   # Justifications composants et simulations SPICE (KiCad)
└── README.md
