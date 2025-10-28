#include "buzzer.h"

Buzzer::Buzzer(uint pin) 
    : m_pin(pin), m_volume(50), m_enabled(true) {
}

void Buzzer::init() {
    // Configure le GPIO en sortie PWM
    gpio_set_function(m_pin, GPIO_FUNC_PWM);
    
    // Récupère le slice PWM et le channel
    m_slice_num = pwm_gpio_to_slice_num(m_pin);
    m_channel = pwm_gpio_to_channel(m_pin);
    
    // Configuration PWM par défaut
    pwm_set_wrap(m_slice_num, 65535);
    pwm_set_chan_level(m_slice_num, m_channel, 0);
    pwm_set_enabled(m_slice_num, true);
}

void Buzzer::updatePWM(uint16_t frequency) {
    if (!m_enabled || frequency == 0) {
        pwm_set_chan_level(m_slice_num, m_channel, 0);
        return;
    }
    
    // Calcul du diviseur et du wrap pour obtenir la fréquence souhaitée
    // Horloge système = 125 MHz
    uint32_t clock_freq = 125000000;
    
    // Pour une bonne résolution, on vise un wrap d'au moins 1000
    uint32_t desired_wrap = 1000;
    uint32_t div256 = (clock_freq * 256) / (frequency * desired_wrap);
    
    // Ajuste le wrap si le diviseur est trop grand
    if (div256 > 255 * 256) {
        div256 = 255 * 256;
        desired_wrap = (clock_freq * 256) / (frequency * div256);
    }
    
    // Configure le PWM
    pwm_set_clkdiv_int_frac(m_slice_num, div256 / 256, div256 % 256);
    pwm_set_wrap(m_slice_num, desired_wrap - 1);
    
    // Définit le duty cycle en fonction du volume (50% duty cycle * volume)
    uint32_t level = (desired_wrap * m_volume) / 200;
    pwm_set_chan_level(m_slice_num, m_channel, level);
}

void Buzzer::tone(uint16_t frequency, uint32_t duration_ms) {
    updatePWM(frequency);
    
    if (duration_ms > 0) {
        sleep_ms(duration_ms);
        noTone();
    }
}

void Buzzer::noTone() {
    pwm_set_chan_level(m_slice_num, m_channel, 0);
}

void Buzzer::beep(uint16_t frequency, uint32_t duration_ms) {
    tone(frequency, duration_ms);
}

void Buzzer::playMelody(const uint16_t* frequencies, const uint32_t* durations, uint8_t length) {
    for (uint8_t i = 0; i < length; i++) {
        if (frequencies[i] == 0 || frequencies[i] == Notes::SILENCE) {
            noTone();
            sleep_ms(durations[i]);
        } else {
            tone(frequencies[i], durations[i]);
        }
        
        // Petite pause entre les notes
        sleep_ms(10);
    }
}

void Buzzer::setEnabled(bool enabled) {
    m_enabled = enabled;
    if (!enabled) {
        noTone();
    }
}

void Buzzer::setVolume(uint8_t volume) {
    if (volume > 100) {
        volume = 100;
    }
    m_volume = volume;
}
