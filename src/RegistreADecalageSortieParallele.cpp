/*
 Fichier RegistreADecalageSortieParallele.cpp
 
 Cette librairie permet de commander des registres à décalage avec entrée série et sortie parallèle(74HC595, 74HCS594 ou 74HC164N).
 
 Written by Thierry MARTIN
 LGPL License, all text above must be included in any redistribution
*/

//#define DEBUG_SERIE

#include <Arduino.h>

#include "RegistreADecalageSortieParallele.h"

// Début de l'utilisation du RAD
void RegistreADecalageSortieParallele::begin() {
    // Création et initialisation de la mémoire de l'état des sorties du RAD
    _nombre_octets = (_longueur + 7) / 8;
    _etats = new uint8_t[_nombre_octets];
    memset(_etats, 0, _nombre_octets);

    // Initialisation des sorties de l'Arduino
    if(_pin_oe != UINT8_MAX) {  // Activation sorties
        digitalWrite(_pin_oe, HIGH);  // OE maintenu à haut pour laisser les sorties du RAD désactivées
        pinMode(_pin_oe, OUTPUT);
    }
    pinMode(_pin_ser, OUTPUT);    // Données série
    digitalWrite(_pin_ser, LOW);
    pinMode(_pin_srclk, OUTPUT);  // Horloge série
    digitalWrite(_pin_srclk, LOW);
    // Initialisation de RCLK (transfert dans le registre de sortie)
    if(_pin_rclk != UINT8_MAX) {
        pinMode(_pin_rclk, OUTPUT);
    }
    // Réinitialisation des sorties à l'état bas
    if(_pin_srclr == UINT8_MAX) {
        // S'il n'y a pas de connexion vers RCLR, on envoi simplement les 0
        serialUpate();
    }
    else {
        pinMode(_pin_srclr, OUTPUT);
        if(_pin_rclk != UINT8_MAX) {
            digitalWrite(_pin_rclk, LOW);   // Signal de transfert à l'état bas avant la mise à jour de données
        }
        digitalWrite(_pin_srclr, LOW);  // Réinitialisation pendant l'état bas
        digitalWrite(_pin_srclr, HIGH);
        // Mise à jour du registre de sortie
        if(_pin_rclk != UINT8_MAX) {
            digitalWrite(_pin_rclk, HIGH);  // Transfert de la réinitialisation dans le registre de sortie
        }
    }
    if(_pin_oe != UINT8_MAX) {
        digitalWrite(_pin_oe, LOW);  // Activation des sorties du RAD(à 0 suite à la réinitialisation)
    }
}

// Envoi des données au RAD via la connexion série
void RegistreADecalageSortieParallele::serialUpate()
{
    if(_pin_rclk != UINT8_MAX) {
        digitalWrite(_pin_rclk, LOW);
    }
    for(int16_t numero_octet = _nombre_octets - 1 ; numero_octet >= 0 ; --numero_octet) {  // Commence par le dernier RAD qui doit être chargé avec les permières données envoyées
        shiftOut(_pin_ser, _pin_srclk, MSBFIRST, _etats[numero_octet]); // Commence par le bit de poids fort (charge QH à QA)
    }
    if(_pin_rclk != UINT8_MAX) {
        digitalWrite(_pin_rclk, HIGH);  // Mise à jour du registre de sortie
    }
}

// Mise à jour de l'état d'une sortie
void RegistreADecalageSortieParallele::write (int16_t position, bool etat)
{
    if (position >= 0 and position < _longueur) {
        uint8_t masque = (1 << (position & 0b00000111));
        int16_t octet_a_ecrire = (position >> 3);
        if (etat) {
            _etats[octet_a_ecrire] |= masque;
        } else {
            _etats[octet_a_ecrire] &= ~masque;
        }
    }
    if (!_batch_mode) {
        serialUpate();
    }
}

// La longueur est un entier signé, afin que la boucle rétrograde puisse continuer jusqu'à 0
