#ifndef _TDISPLAYS3_H_
#define _TDISPLAYS3_H_

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <FS.h>
//#include "Audio.h"
#include <lvgl.h>
#include "M5Display.h"

#define SD_CS 		41
#define SD_MOSI 	40
#define SD_CLK 		39
#define SD_MISO 	38

// #define I2S_DOUT 37
// #define I2S_BCLK 36
// #define I2S_LRC  35

#define TXD			43
#define RXD			44
// #define RTS		2


typedef union{
	uint8_t Value;
	struct {
		uint8_t LCD:1;
		uint8_t Serial:1;
		uint8_t I2C:1;
		uint8_t LVGL:1;
		uint8_t SD:1;
		uint8_t unused:3;
	};
} INITMODE;

#define LCD_ON	    0x01
#define Serial_ON	0x02
#define I2C_ON      0x04
#define LVGL_ON     0x08
#define SD_ON		0x10

#define Base_Mode 	LCD_ON|Serial_ON|I2C_ON

typedef struct{
	int32_t X;
	int32_t Y;
	bool istouched;
} Touch;
	
class WT32SC01P {
   public:
    WT32SC01P(/* args */);
    ~WT32SC01P();

    M5Display Lcd = M5Display();	
	Touch touch;

    void begin(uint8_t M5Mode = Base_Mode);
    void update();
	void lv_setup();
	
	bool isLVGL = false;

};

extern WT32SC01P M5;
#define m5  M5
#define lcd Lcd

#endif
