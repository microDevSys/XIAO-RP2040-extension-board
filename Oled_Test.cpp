#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/i2c.h"
#include "hardware/dma.h"
#include "hardware/timer.h"
#include "hardware/clocks.h"
#include "hardware/uart.h"
#include "ssd1315.h"
#include "pcf8563.h"
#include "buzzer.h"
#include "melodies.h"

// SPI Defines
// We are going to use SPI 0, and allocate it to the following GPIO pins
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define SPI_PORT spi0
#define PIN_MISO 4
#define PIN_CS   6 // normalement 1 mais RX utilisé pour UART
#define PIN_SCK  2
#define PIN_MOSI 3

// I2C defines
#define I2C_PORT i2c1
#define I2C_SDA 6
#define I2C_SCL 7

// Data will be copied from src to dst
const char src[] = "Hello, world! (from DMA)";
char dst[count_of(src)];

int64_t alarm_callback(alarm_id_t id, void *user_data) {
    // Put your timeout handler code in here
    return 0;
}


// UART defines
// By default the stdout UART is `uart0`, so we will use the second one
#define UART_ID uart1
#define BAUD_RATE 115200

// Use pins 4 and 5 for UART1
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define UART_TX_PIN 0
#define UART_RX_PIN 1





int main()
{
    stdio_init_all();

    // I2C Initialisation. Using it at 400Khz.
    i2c_init(I2C_PORT, 400*1000);
    
    gpio_set_function(I2C_SDA, GPIO_FUNC_I2C);
    gpio_set_function(I2C_SCL, GPIO_FUNC_I2C);
    gpio_pull_up(I2C_SDA);
    gpio_pull_up(I2C_SCL);

    // Initialize OLED display
    SSD1315 oled(I2C_PORT, I2C_SDA, I2C_SCL);
    oled.init();
    Buzzer buzzer(29);  // GPIO29
    buzzer.init();
    buzzer.setVolume(50);
    buzzer.beep();
    
    // Initialize PCF8563 RTC
    PCF8563 rtc(I2C_PORT);
    if (!rtc.init()) {
        printf("Erreur: Impossible d'initialiser le PCF8563\n");
        oled.clear();
        oled.drawStringCentered(20, "RTC Error!");
        oled.display();
        while (true) {
            tight_loop_contents();
        }
    }
    
    // Set initial date/time if needed (comment out after first run)
    DateTime initial_time;
    initial_time.hours = 14;
    initial_time.minutes = 30;
    initial_time.seconds = 0;
    initial_time.day = 28;
    initial_time.month = 10;
    initial_time.year = 25; // 2025
    initial_time.weekday = 2; // Tuesday
    
    // Uncomment the next line to set the initial time (do this only once)
    rtc.setDateTime(initial_time);
    
    printf("PCF8563 RTC et OLED initialisés avec succès\n");

    // Affichage statique initial (titre et footer)
    oled.clear();
    oled.drawStringCentered(0, "RTC PCF8563");
    oled.drawString(0, 56, "I2C1 0X3C");
    oled.display();

    // Main loop avec mises à jour partielles pour éviter le scintillement
    char time_buffer[16] = "";
    char date_buffer[16] = "";
    char prev_time_buffer[16] = "";
    char prev_date_buffer[16] = "";
    DateTime current_time;
    // Imperial March
    printf("Playing Imperial March...\n");
    buzzer.playMelody(ImperialMarch::notes, ImperialMarch::durations, ImperialMarch::length);

    while (true) {
        if (rtc.getDateTime(current_time)) {
            // Formater l'heure et la date
            rtc.formatTime(current_time, time_buffer, sizeof(time_buffer));
            rtc.formatDate(current_time, date_buffer, sizeof(date_buffer));

            bool time_changed = strcmp(time_buffer, prev_time_buffer) != 0;
            bool date_changed = strcmp(date_buffer, prev_date_buffer) != 0;

            if (time_changed || date_changed) {
                // Effacer seulement les zones dynamiques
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

                // Pousser l'affichage seulement si modifié
                oled.display();

                // Log série
                printf("Heure: %s, Date: %s\n", time_buffer, date_buffer);
            }
        } else {
            printf("Erreur: Impossible de lire l'heure du PCF8563\n");
            // message d'erreur minimal sans clear complet
            oled.clearRect(0, 16, 128, 32);
            oled.drawStringCentered(24, "Erreur RTC");
            oled.display();
        }

        sleep_ms(200);
    }
}
