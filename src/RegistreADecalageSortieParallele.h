/*
 Fichier RegistreADecalageSortieParallele.cpp
 
 Cette librairie permet de commander des registres à décalage avec entrée série et sortie parallèle(74HC595, 74HCS594 ou 74HC164N).
 
 Written by Thierry MARTIN
 LGPL License, all text above must be included in any redistribution
*/

#ifndef RegistreADecalageSortieParallele_h
#define RegistreADecalageSortieParallele_h

class RegistreADecalageSortieParallele {
    public:
        RegistreADecalageSortieParallele(uint8_t pin_oe, uint8_t pin_ser, uint8_t pin_srclk, uint8_t pin_srclr, uint8_t pin_rclk, int16_t longueur)
            : _pin_oe(pin_oe), _pin_ser(pin_ser), _pin_srclk(pin_srclk), _pin_srclr(pin_srclr), _pin_rclk(pin_rclk), _longueur(longueur)
        {
        }
        void begin();
        void write(int16_t position, bool etat);
        void batchWriteStart() {
            _batch_mode = true;
        }
        void batchWriteApply() {
            if (_batch_mode) {
                serialUpate();
            }
        }
    protected:
        void serialUpate();
    private:
        uint8_t _pin_oe;           // Activation des sorties du RAD
        uint8_t _pin_ser;          // Données série
        uint8_t _pin_srclk;        // Horloge des données
        uint8_t _pin_srclr;        // Mise à 0 des données
        uint8_t _pin_rclk;         // Mise à jour du registre de sortie
        int16_t _longueur;         // Nombre de bornes de sortie des RAD
        int16_t _nombre_octets;    // Nombre d'octets pour mettre à jour les RAD
        bool _batch_mode = false;  // Mode batch actif
        uint8_t* _etats = NULL;    // Octets d'état des sorties à transmettre
};

#endif
