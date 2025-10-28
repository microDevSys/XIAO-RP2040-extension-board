#include <stdio.h>
#include <cstring>
#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include "ssd1315.h"
#include "pcf8563.h"

// I2C defines
#define I2C_PORT i2c1
#define I2C_SDA 6
#define I2C_SCL 7

int main()
{
    stdio_init_all();
    sleep_ms(2000);
    printf("=== TEST ZJY096-2864KSWPG01 avec PCF8563 RTC ===\n");

    // I2C Initialisation
    i2c_init(I2C_PORT, 400*1000);
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    sleep_ms(100);  // Laisser l'I2C s'initialiser

    // Initialize OLED display
    SSD1315 oled(I2C_PORT, I2C_SDA, I2C_SCL);
    
    oled.init();
    
    // Test d'affichage initial
    oled.clear();
    oled.drawStringCentered(8, "ZJY096 TEST");
    oled.drawStringCentered(40, "ADDR: 0x3C");
    
    oled.display();
    
    sleep_ms(3000);  // Afficher le message de test pendant 3 secondes
    
    // Initialize PCF8563 RTC
    PCF8563 rtc(I2C_PORT);
    if (!rtc.init()) {
        printf("Avertissement: PCF8563 RTC non détecté\n");
        oled.clear();
        oled.drawStringCentered(16, "Pas de RTC");
        oled.drawStringCentered(32, "Mode horloge");
        oled.drawStringCentered(48, "désactivé");
        oled.display();
        
        // Mode test sans RTC - afficher juste un compteur
        int counter = 0;
        while (true) {
            char counter_str[32];
            snprintf(counter_str, sizeof(counter_str), "Compteur: %d", counter);
            
            oled.clear();
            oled.drawStringCentered(8, "ZJY096 TEST");
            oled.drawStringCentered(24, counter_str);
            oled.drawStringCentered(48, "RTC ABSENT");
            oled.display();
            
            counter++;
            sleep_ms(1000);
        }
    }
    
    // Set initial date/time if needed (décommentez pour régler l'heure)
    DateTime initial_time;
    initial_time.hours = 15;
    initial_time.minutes = 0;
    initial_time.seconds = 0;
    initial_time.day = 28;
    initial_time.month = 10;
    initial_time.year = 25; // 2025
    initial_time.weekday = 2; // Tuesday
    
    // Réglage de l'heure initiale
    rtc.setDateTime(initial_time);
    printf("Heure réglée: 28/10/2025 15:00:00\n");
    
    printf("ZJY096-2864KSWPG01 et PCF8563 RTC initialisés avec succès\n");

    // Affichage initial du titre (ne change jamais)
    oled.clear();
    oled.drawStringCentered(0, "ZJY096 RTC");
    
    // Afficher info I2C en bas (ne change jamais)
    oled.drawString(0, 56, "I2C1 0X3C");
    oled.display();

    // Main loop: Display time and date on OLED
    char time_buffer[16] = "";
    char date_buffer[16] = "";
    char prev_time_buffer[16] = "";
    char prev_date_buffer[16] = "";
    DateTime current_time;
    
    while (true) {
        if (rtc.getDateTime(current_time)) {
            // Format time and date strings
            rtc.formatTime(current_time, time_buffer, sizeof(time_buffer));
            rtc.formatDate(current_time, date_buffer, sizeof(date_buffer));
            
            // Ne mettre à jour que si les valeurs ont changé
            bool time_changed = strcmp(time_buffer, prev_time_buffer) != 0;
            bool date_changed = strcmp(date_buffer, prev_date_buffer) != 0;
            
            if (time_changed || date_changed) {
                // Effacer uniquement les zones qui changent (pas tout l'écran)
                if (time_changed) {
                    // Effacer la zone de l'heure (y ~ 16..31)
                    oled.clearRect(0, 16, 128, 16);
                    oled.drawStringCentered(20, time_buffer);
                    strcpy(prev_time_buffer, time_buffer);
                }
                
                if (date_changed) {
                    // Effacer la zone de la date (y ~ 32..47)
                    oled.clearRect(0, 32, 128, 16);
                    oled.drawStringCentered(36, date_buffer);
                    strcpy(prev_date_buffer, date_buffer);
                }
                
                // Update display seulement si quelque chose a changé
                oled.display();
                
                // Print to serial as well
                printf("Heure: %s, Date: %s\n", time_buffer, date_buffer);
            }
        } else {
            printf("Erreur: Impossible de lire l'heure du PCF8563\n");
            oled.clear();
            oled.drawStringCentered(16, "Erreur RTC");
            oled.drawStringCentered(32, "Vérifier");
            oled.drawStringCentered(48, "connexions");
            oled.display();
        }
        
        sleep_ms(200); 
    }
}