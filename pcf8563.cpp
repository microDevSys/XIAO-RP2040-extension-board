#include "pcf8563.h"
#include <stdio.h>
#include <cstring>

PCF8563::PCF8563(i2c_inst_t* i2c_instance) : i2c(i2c_instance) {
}

bool PCF8563::init() {
    // Clear the VL (Voltage Low) bit in the seconds register to enable the clock
    uint8_t seconds;
    if (!readRegister(PCF8563_SECONDS, seconds)) {
        return false;
    }
    
    // Clear VL bit (bit 7)
    seconds &= 0x7F;
    return writeRegister(PCF8563_SECONDS, seconds);
}

bool PCF8563::setDateTime(const DateTime& dt) {
    uint8_t data[7];
    
    data[0] = decToBcd(dt.seconds) & 0x7F;  // Clear VL bit
    data[1] = decToBcd(dt.minutes) & 0x7F;
    data[2] = decToBcd(dt.hours) & 0x3F;
    data[3] = decToBcd(dt.day) & 0x3F;
    data[4] = dt.weekday & 0x07;
    data[5] = decToBcd(dt.month) & 0x1F;
    data[6] = decToBcd(dt.year);
    
    // Write all time/date registers at once
    uint8_t write_data[8];
    write_data[0] = PCF8563_SECONDS;
    memcpy(&write_data[1], data, 7);
    
    return i2c_write_blocking(i2c, PCF8563_ADDR, write_data, 8, false) == 8;
}

bool PCF8563::getDateTime(DateTime& dt) {
    uint8_t data[7];
    
    // Read all time/date registers at once
    uint8_t reg = PCF8563_SECONDS;
    if (i2c_write_blocking(i2c, PCF8563_ADDR, &reg, 1, true) != 1) {
        return false;
    }
    
    if (i2c_read_blocking(i2c, PCF8563_ADDR, data, 7, false) != 7) {
        return false;
    }
    
    // Check VL (Voltage Low) bit
    if (data[0] & 0x80) {
        return false; // Clock integrity not guaranteed
    }
    
    dt.seconds = bcdToDec(data[0] & 0x7F);
    dt.minutes = bcdToDec(data[1] & 0x7F);
    dt.hours = bcdToDec(data[2] & 0x3F);
    dt.day = bcdToDec(data[3] & 0x3F);
    dt.weekday = data[4] & 0x07;
    dt.month = bcdToDec(data[5] & 0x1F);
    dt.year = bcdToDec(data[6]);
    
    return true;
}

bool PCF8563::setTime(uint8_t hours, uint8_t minutes, uint8_t seconds) {
    DateTime dt;
    if (!getDateTime(dt)) {
        return false;
    }
    
    dt.hours = hours;
    dt.minutes = minutes;
    dt.seconds = seconds;
    
    return setDateTime(dt);
}

bool PCF8563::setDate(uint8_t day, uint8_t month, uint8_t year) {
    DateTime dt;
    if (!getDateTime(dt)) {
        return false;
    }
    
    dt.day = day;
    dt.month = month;
    dt.year = year;
    
    return setDateTime(dt);
}

void PCF8563::formatTime(const DateTime& dt, char* buffer, size_t size) {
    snprintf(buffer, size, "%02d:%02d:%02d", dt.hours, dt.minutes, dt.seconds);
}

void PCF8563::formatDate(const DateTime& dt, char* buffer, size_t size) {
    snprintf(buffer, size, "%02d/%02d/20%02d", dt.day, dt.month, dt.year);
}

uint8_t PCF8563::decToBcd(uint8_t val) {
    return ((val / 10) << 4) | (val % 10);
}

uint8_t PCF8563::bcdToDec(uint8_t val) {
    return ((val >> 4) * 10) + (val & 0x0F);
}

bool PCF8563::writeRegister(uint8_t reg, uint8_t value) {
    uint8_t data[2] = {reg, value};
    return i2c_write_blocking(i2c, PCF8563_ADDR, data, 2, false) == 2;
}

bool PCF8563::readRegister(uint8_t reg, uint8_t& value) {
    if (i2c_write_blocking(i2c, PCF8563_ADDR, &reg, 1, true) != 1) {
        return false;
    }
    return i2c_read_blocking(i2c, PCF8563_ADDR, &value, 1, false) == 1;
}