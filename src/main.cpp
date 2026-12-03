
#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_GC9A01A.h>

// ======================================
// PIN CONFIGURATION
// ======================================

#define TFT_SCK  4
#define TFT_MOSI 38
#define TFT_DC   39
#define TFT_RST  42
#define TFT_CS   -1

#define TFT_SPI_HZ 100000

SPIClass tftSPI(HSPI);

Adafruit_GC9A01A tft(
    &tftSPI,
    TFT_DC,
    TFT_CS,
    TFT_RST
);

// ======================================
// INITIALIZATION
// ======================================

void setup()
{
    Serial.begin(115200);
    delay(2000);

    Serial.println("GC9A01 diagnostic test");

    // Manual hardware reset
    pinMode(TFT_RST, OUTPUT);

    digitalWrite(TFT_RST, HIGH);
    delay(100);

    digitalWrite(TFT_RST, LOW);
    delay(100);

    digitalWrite(TFT_RST, HIGH);
    delay(200);

    // Start SPI
    tftSPI.begin(
        TFT_SCK,
        -1,
        TFT_MOSI,
        TFT_CS
    );

    tft.begin(TFT_SPI_HZ);
    tft.setRotation(0);

    Serial.println("Initialization complete");
}

// ======================================
// REPEATING DIAGNOSTIC TESTS
// ======================================

void loop()
{
    Serial.println("SLEEP MODE");
    tft.sendCommand(0x10);
    delay(5000);

    Serial.println("WAKE UP");
    tft.sendCommand(0x11);
    delay(200);

    tft.sendCommand(0x13);
    tft.sendCommand(0x29);

    uint8_t format = 0x05;
    tft.sendCommand(0x3A, &format, 1);

    tft.invertDisplay(true);

    Serial.println("BLACK BACKGROUND");
    tft.fillScreen(0x0000);
    delay(3000);

    Serial.println("RED RECTANGLE");
    tft.fillRect(40, 80, 160, 80, 0xF800);
    delay(5000);

    Serial.println("GREEN RECTANGLE");
    tft.fillRect(40, 80, 160, 80, 0x07E0);
    delay(5000);

    Serial.println("BLUE RECTANGLE");
    tft.fillRect(40, 80, 160, 80, 0x001F);
    delay(5000);
}