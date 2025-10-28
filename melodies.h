#pragma once

#include "buzzer.h"

// ============================================================================
// SUPER MARIO BROS - Thème principal
// ============================================================================
namespace MarioTheme {
    const uint16_t notes[] = {
        Notes::E5, Notes::E5, Notes::SILENCE, Notes::E5,
        Notes::SILENCE, Notes::C5, Notes::E5, Notes::SILENCE,
        Notes::G5, Notes::SILENCE, Notes::SILENCE, Notes::SILENCE,
        Notes::G4, Notes::SILENCE, Notes::SILENCE, Notes::SILENCE,
        
        Notes::C5, Notes::SILENCE, Notes::SILENCE, Notes::G4,
        Notes::SILENCE, Notes::SILENCE, Notes::E4, Notes::SILENCE,
        Notes::SILENCE, Notes::A4, Notes::SILENCE, Notes::B4,
        Notes::SILENCE, Notes::AS4, Notes::A4, Notes::SILENCE,
        
        Notes::G4, Notes::E5, Notes::G5,
        Notes::A5, Notes::SILENCE, Notes::F5, Notes::G5,
        Notes::SILENCE, Notes::E5, Notes::SILENCE, Notes::C5,
        Notes::D5, Notes::B4, Notes::SILENCE, Notes::SILENCE
    };
    
    const uint32_t durations[] = {
        150, 150, 150, 150,
        150, 150, 150, 150,
        150, 150, 150, 150,
        150, 150, 150, 150,
        
        150, 150, 150, 150,
        150, 150, 150, 150,
        150, 150, 150, 150,
        150, 150, 150, 150,
        
        200, 200, 200,
        150, 150, 150, 150,
        150, 150, 150, 150,
        150, 150, 150, 150
    };
    
    const uint8_t length = 44;
}

// ============================================================================
// JOYEUX ANNIVERSAIRE
// ============================================================================
namespace HappyBirthday {
    const uint16_t notes[] = {
        Notes::C4, Notes::C4, Notes::D4, Notes::C4, Notes::F4, Notes::E4,
        Notes::C4, Notes::C4, Notes::D4, Notes::C4, Notes::G4, Notes::F4,
        Notes::C4, Notes::C4, Notes::C5, Notes::A4, Notes::F4, Notes::E4, Notes::D4,
        Notes::AS4, Notes::AS4, Notes::A4, Notes::F4, Notes::G4, Notes::F4
    };
    
    const uint32_t durations[] = {
        250, 250, 500, 500, 500, 1000,
        250, 250, 500, 500, 500, 1000,
        250, 250, 500, 500, 500, 500, 1000,
        250, 250, 500, 500, 500, 1000
    };
    
    const uint8_t length = 25;
}

// ============================================================================
// STAR WARS - Marche impériale
// ============================================================================
namespace ImperialMarch {
    const uint16_t notes[] = {
        Notes::A4, Notes::A4, Notes::A4,
        Notes::F4, Notes::C5,
        Notes::A4, Notes::F4, Notes::C5, Notes::A4,
        Notes::SILENCE,
        Notes::E5, Notes::E5, Notes::E5,
        Notes::F5, Notes::C5,
        Notes::GS4, Notes::F4, Notes::C5, Notes::A4
    };
    
    const uint32_t durations[] = {
        500, 500, 500,
        350, 150,
        500, 350, 150, 650,
        500,
        500, 500, 500,
        350, 150,
        500, 350, 150, 650
    };
    
    const uint8_t length = 19;
}

// ============================================================================
// NOKIA RINGTONE
// ============================================================================
namespace NokiaTune {
    const uint16_t notes[] = {
        Notes::E5, Notes::D5, Notes::FS4, Notes::GS4,
        Notes::CS5, Notes::B4, Notes::D4, Notes::E4,
        Notes::B4, Notes::A4, Notes::CS4, Notes::E4,
        Notes::A4
    };
    
    const uint32_t durations[] = {
        125, 125, 250, 250,
        125, 125, 250, 250,
        125, 125, 250, 250,
        500
    };
    
    const uint8_t length = 13;
}

// ============================================================================
// TETRIS - Thème A
// ============================================================================
namespace TetrisTheme {
    const uint16_t notes[] = {
        Notes::E5, Notes::B4, Notes::C5, Notes::D5, Notes::C5, Notes::B4,
        Notes::A4, Notes::A4, Notes::C5, Notes::E5, Notes::D5, Notes::C5,
        Notes::B4, Notes::C5, Notes::D5, Notes::E5,
        Notes::C5, Notes::A4, Notes::A4, Notes::SILENCE,
        
        Notes::D5, Notes::F5, Notes::A5, Notes::G5, Notes::F5,
        Notes::E5, Notes::C5, Notes::E5, Notes::D5, Notes::C5,
        Notes::B4, Notes::B4, Notes::C5, Notes::D5, Notes::E5,
        Notes::C5, Notes::A4, Notes::A4
    };
    
    const uint32_t durations[] = {
        400, 200, 200, 400, 200, 200,
        400, 200, 200, 400, 200, 200,
        600, 200, 400, 400,
        400, 400, 400, 400,
        
        600, 200, 400, 200, 200,
        600, 200, 400, 200, 200,
        400, 200, 200, 400, 400,
        400, 400, 400
    };
    
    const uint8_t length = 38;
}

// ============================================================================
// PINK PANTHER
// ============================================================================
namespace PinkPanther {
    const uint16_t notes[] = {
        Notes::SILENCE, Notes::DS4, Notes::E4, Notes::SILENCE,
        Notes::FS4, Notes::G4, Notes::SILENCE,
        Notes::DS5, Notes::SILENCE, Notes::SILENCE,
        Notes::E5, Notes::SILENCE, Notes::SILENCE,
        Notes::FS5, Notes::G5, Notes::SILENCE,
        Notes::C5, Notes::B4, Notes::E5, Notes::G4,
        Notes::B4, Notes::A5, Notes::FS5, Notes::DS5,
        Notes::E5, Notes::DS5
    };
    
    const uint32_t durations[] = {
        200, 250, 250, 250,
        250, 250, 500,
        250, 500, 250,
        250, 500, 250,
        250, 250, 250,
        500, 250, 250, 250,
        250, 250, 250, 250,
        250, 1000
    };
    
    const uint8_t length = 26;
}

// ============================================================================
// THE LEGEND OF ZELDA - Thème principal
// ============================================================================
namespace ZeldaTheme {
    const uint16_t notes[] = {
        Notes::AS4, Notes::SILENCE, Notes::AS4, Notes::SILENCE,
        Notes::AS4, Notes::GS4, Notes::AS4, Notes::SILENCE,
        Notes::AS4, Notes::GS4, Notes::AS4, Notes::SILENCE
    };
    
    const uint32_t durations[] = {
        150, 150, 150, 150,
        300, 150, 600, 150,
        150, 150, 900, 300
    };
    
    const uint8_t length = 12;
}

// ============================================================================
// SONS SYSTÈME
// ============================================================================
namespace SystemSounds {
    // Son de démarrage
    const uint16_t startup_notes[] = {
        Notes::C5, Notes::E5, Notes::G5, Notes::C6
    };
    const uint32_t startup_durations[] = {
        100, 100, 100, 200
    };
    const uint8_t startup_length = 4;
    
    // Son d'erreur
    const uint16_t error_notes[] = {
        Notes::C5, Notes::C4, Notes::C5, Notes::C4
    };
    const uint32_t error_durations[] = {
        150, 150, 150, 150
    };
    const uint8_t error_length = 4;
    
    // Son de succès
    const uint16_t success_notes[] = {
        Notes::C5, Notes::E5, Notes::G5
    };
    const uint32_t success_durations[] = {
        100, 100, 200
    };
    const uint8_t success_length = 3;
    
    // Alarme
    const uint16_t alarm_notes[] = {
        Notes::A5, Notes::SILENCE, Notes::A5, Notes::SILENCE,
        Notes::A5, Notes::SILENCE, Notes::A5, Notes::SILENCE
    };
    const uint32_t alarm_durations[] = {
        200, 100, 200, 100,
        200, 100, 200, 100
    };
    const uint8_t alarm_length = 8;
}

// ============================================================================
// GAMME CHROMATIQUE (pour test)
// ============================================================================
namespace ChromaticScale {
    const uint16_t notes[] = {
        Notes::C4, Notes::CS4, Notes::D4, Notes::DS4,
        Notes::E4, Notes::F4, Notes::FS4, Notes::G4,
        Notes::GS4, Notes::A4, Notes::AS4, Notes::B4,
        Notes::C5
    };
    
    const uint32_t durations[] = {
        200, 200, 200, 200,
        200, 200, 200, 200,
        200, 200, 200, 200,
        400
    };
    
    const uint8_t length = 13;
}
