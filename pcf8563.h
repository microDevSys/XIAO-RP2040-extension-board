#ifndef PCF8563_H
#define PCF8563_H

#include "pico/stdlib.h"
#include "hardware/i2c.h"
#include <cstdint>

// PCF8563 I2C address
#define PCF8563_ADDR 0x51

// PCF8563 Register addresses
#define PCF8563_CONTROL_STATUS_1    0x00
#define PCF8563_CONTROL_STATUS_2    0x01
#define PCF8563_SECONDS             0x02
#define PCF8563_MINUTES             0x03
#define PCF8563_HOURS               0x04
#define PCF8563_DAYS                0x05
#define PCF8563_WEEKDAYS            0x06
#define PCF8563_CENTURY_MONTHS      0x07
#define PCF8563_YEARS               0x08

struct DateTime {
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t day;
    uint8_t weekday;
    uint8_t month;
    uint8_t year;
};

class PCF8563 {
public:
    PCF8563(i2c_inst_t* i2c_instance);
    
    bool init();
    bool setDateTime(const DateTime& dt);
    bool getDateTime(DateTime& dt);
    
    // Convenience functions
    bool setTime(uint8_t hours, uint8_t minutes, uint8_t seconds);
    bool setDate(uint8_t day, uint8_t month, uint8_t year);
    
    // Format date and time as strings
    void formatTime(const DateTime& dt, char* buffer, size_t size);
    void formatDate(const DateTime& dt, char* buffer, size_t size);

private:
    i2c_inst_t* i2c;
    
    uint8_t decToBcd(uint8_t val);
    uint8_t bcdToDec(uint8_t val);
    bool writeRegister(uint8_t reg, uint8_t value);
    bool readRegister(uint8_t reg, uint8_t& value);
};

#endif // PCF8563_H