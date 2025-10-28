#pragma once

#include "pico/stdlib.h"
#include "hardware/pwm.h"

class Buzzer {
public:
    /**
     * @brief Constructeur du buzzer
     * @param pin GPIO du buzzer (GPIO29 par défaut)
     */
    Buzzer(uint pin = 29);
    
    /**
     * @brief Initialise le buzzer
     */
    void init();
    
    /**
     * @brief Joue une tonalité
     * @param frequency Fréquence en Hz (ex: 440 pour un La)
     * @param duration_ms Durée en millisecondes (0 = continu)
     */
    void tone(uint16_t frequency, uint32_t duration_ms = 0);
    
    /**
     * @brief Arrête le son
     */
    void noTone();
    
    /**
     * @brief Joue un beep court
     * @param frequency Fréquence en Hz (2000 par défaut)
     * @param duration_ms Durée en ms (100 par défaut)
     */
    void beep(uint16_t frequency = 2000, uint32_t duration_ms = 100);
    
    /**
     * @brief Joue une mélodie simple
     * @param frequencies Tableau de fréquences
     * @param durations Tableau de durées en ms
     * @param length Nombre de notes
     */
    void playMelody(const uint16_t* frequencies, const uint32_t* durations, uint8_t length);
    
    /**
     * @brief Active/désactive le buzzer
     * @param enabled true pour activer, false pour désactiver
     */
    void setEnabled(bool enabled);
    
    /**
     * @brief Définit le volume (duty cycle)
     * @param volume Volume de 0 à 100 (%)
     */
    void setVolume(uint8_t volume);

private:
    uint m_pin;
    uint m_slice_num;
    uint m_channel;
    uint8_t m_volume;  // 0-100%
    bool m_enabled;
    
    void updatePWM(uint16_t frequency);
};

// Fréquences des notes musicales (en Hz)
namespace Notes {
    constexpr uint16_t C4  = 262;
    constexpr uint16_t CS4 = 277;
    constexpr uint16_t D4  = 294;
    constexpr uint16_t DS4 = 311;
    constexpr uint16_t E4  = 330;
    constexpr uint16_t F4  = 349;
    constexpr uint16_t FS4 = 370;
    constexpr uint16_t G4  = 392;
    constexpr uint16_t GS4 = 415;
    constexpr uint16_t A4  = 440;
    constexpr uint16_t AS4 = 466;
    constexpr uint16_t B4  = 494;
    constexpr uint16_t C5  = 523;
    constexpr uint16_t CS5 = 554;
    constexpr uint16_t D5  = 587;
    constexpr uint16_t DS5 = 622;
    constexpr uint16_t E5  = 659;
    constexpr uint16_t F5  = 698;
    constexpr uint16_t FS5 = 740;
    constexpr uint16_t G5  = 784;
    constexpr uint16_t GS5 = 831;
    constexpr uint16_t A5  = 880;
    constexpr uint16_t AS5 = 932;
    constexpr uint16_t B5  = 988;
    constexpr uint16_t C6  = 1047;
    
    constexpr uint16_t SILENCE = 0;
}
