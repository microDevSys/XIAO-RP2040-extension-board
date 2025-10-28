#include "pico/stdlib.h"
#include "buzzer.h"
#include "melodies.h"

// Exemple d'utilisation du buzzer LET5020CS-03L avec mélodies

void example_simple_beeps() {
    Buzzer buzzer(29);  // GPIO29
    buzzer.init();
    
    // Beep simple
    buzzer.beep();
    sleep_ms(500);
    
    // Beep avec fréquence personnalisée
    buzzer.beep(1000, 200);  // 1kHz pendant 200ms
    sleep_ms(500);
    
    // Ton continu
    buzzer.tone(440);  // La (A4)
    sleep_ms(1000);
    buzzer.noTone();
}

void example_melody() {
    Buzzer buzzer(29);
    buzzer.init();
    
    // Mélodie simple (Do, Ré, Mi, Fa, Sol, La, Si, Do)
    const uint16_t melody[] = {
        Notes::C4, Notes::D4, Notes::E4, Notes::F4,
        Notes::G4, Notes::A4, Notes::B4, Notes::C5
    };
    
    const uint32_t durations[] = {
        250, 250, 250, 250, 250, 250, 250, 500
    };
    
    buzzer.playMelody(melody, durations, 8);
}

void example_startup_sound() {
    Buzzer buzzer(29);
    buzzer.init();
    buzzer.setVolume(70);  // Volume à 70%
    
    // Son de démarrage
    buzzer.tone(800, 100);
    sleep_ms(50);
    buzzer.tone(1200, 150);
    sleep_ms(50);
    buzzer.tone(1600, 200);
}

void example_alarm() {
    Buzzer buzzer(29);
    buzzer.init();
    
    // Alarme alternée
    for (int i = 0; i < 5; i++) {
        buzzer.tone(2000, 200);
        sleep_ms(100);
        buzzer.tone(1500, 200);
        sleep_ms(100);
    }
    buzzer.noTone();
}

void example_volume_control() {
    Buzzer buzzer(29);
    buzzer.init();
    
    // Test de différents volumes
    for (uint8_t vol = 10; vol <= 100; vol += 10) {
        buzzer.setVolume(vol);
        buzzer.tone(1000, 200);
        sleep_ms(300);
    }
    buzzer.noTone();
}

void example_mario_theme() {
    Buzzer buzzer(29);
    buzzer.init();
    buzzer.setVolume(60);
    
    // Utilisation de la mélodie prédéfinie
    buzzer.playMelody(MarioTheme::notes, MarioTheme::durations, MarioTheme::length);
}

void example_all_melodies() {
    Buzzer buzzer(29);
    buzzer.init();
    buzzer.setVolume(70);
    
    // Super Mario
    printf("Playing Super Mario...\n");
    buzzer.playMelody(MarioTheme::notes, MarioTheme::durations, MarioTheme::length);
    sleep_ms(1000);
    
    // Joyeux anniversaire
    printf("Playing Happy Birthday...\n");
    buzzer.playMelody(HappyBirthday::notes, HappyBirthday::durations, HappyBirthday::length);
    sleep_ms(1000);
    
    // Nokia Tune
    printf("Playing Nokia Tune...\n");
    buzzer.playMelody(NokiaTune::notes, NokiaTune::durations, NokiaTune::length);
    sleep_ms(1000);
    
    // Tetris
    printf("Playing Tetris...\n");
    buzzer.playMelody(TetrisTheme::notes, TetrisTheme::durations, TetrisTheme::length);
    sleep_ms(1000);
    
    // Pink Panther
    printf("Playing Pink Panther...\n");
    buzzer.playMelody(PinkPanther::notes, PinkPanther::durations, PinkPanther::length);
    sleep_ms(1000);
    
    // Imperial March
    printf("Playing Imperial March...\n");
    buzzer.playMelody(ImperialMarch::notes, ImperialMarch::durations, ImperialMarch::length);
}

void example_system_sounds() {
    Buzzer buzzer(29);
    buzzer.init();
    buzzer.setVolume(80);
    
    // Son de démarrage
    printf("Startup sound...\n");
    buzzer.playMelody(SystemSounds::startup_notes, SystemSounds::startup_durations, SystemSounds::startup_length);
    sleep_ms(1000);
    
    // Son de succès
    printf("Success sound...\n");
    buzzer.playMelody(SystemSounds::success_notes, SystemSounds::success_durations, SystemSounds::success_length);
    sleep_ms(1000);
    
    // Son d'erreur
    printf("Error sound...\n");
    buzzer.playMelody(SystemSounds::error_notes, SystemSounds::error_durations, SystemSounds::error_length);
    sleep_ms(1000);
    
    // Alarme
    printf("Alarm sound...\n");
    buzzer.playMelody(SystemSounds::alarm_notes, SystemSounds::alarm_durations, SystemSounds::alarm_length);
}

int main() {
    stdio_init_all();
    
    // Attendre un peu au démarrage
    sleep_ms(2000);
    
    printf("Buzzer Test Program\n");
    printf("===================\n\n");
    
    // Décommenter l'exemple que vous voulez tester
    
    // example_simple_beeps();
    // example_melody();
    // example_startup_sound();
    // example_alarm();
    // example_volume_control();
    // example_mario_theme();
    // example_system_sounds();
    example_all_melodies();  // Joue toutes les mélodies
    
    printf("\nTest completed!\n");
    
    while (true) {
        sleep_ms(1000);
    }
    
    return 0;
}
