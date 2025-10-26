#include <Arduino.h>
#include <SD.h>
#include <SPI.h>

#define SD_CLK 4
#define SD_MISO 5
#define SD_MOSI 6
#define SD_CS 7

void setup() {
    Serial.begin(115200);
    Serial.println("\n--- ESP32 SuperMini SD Test ---");
    Serial.printf("Pins: CLK=%d MISO=%d MOSI=%d CS=%d\n", SD_CLK, SD_MISO, SD_MOSI, SD_CS);
    delay(1000);
    Serial.println("Initializing SPI...");
    SPI.begin(SD_CLK, SD_MISO, SD_MOSI, SD_CS);
    Serial.println("SPI initialized, trying SD.begin()...");
    bool ok = SD.begin(SD_CS, SPI, 4000000);
    Serial.printf("SD.begin() returned: %s\n", ok ? "OK" : "FAIL");
    if (!ok) {
        Serial.println("SD init failed. Check wiring, power, and card format.");
        return;
    }
    uint8_t type = SD.cardType();
    Serial.printf("cardType() returned: %u\n", type);
    if (type == CARD_NONE) {
        Serial.println("No SD card detected.");
        return;
    }
    Serial.print("Card type: ");
    if (type == CARD_MMC)
        Serial.println("MMC");
    else if (type == CARD_SD)
        Serial.println("SDSC");
    else if (type == CARD_SDHC)
        Serial.println("SDHC");
    else
        Serial.println("Unknown");
    uint64_t sizeMB = SD.cardSize() / (1024 * 1024);
    Serial.printf("Card size: %llu MB\n", sizeMB);
    Serial.println("Opening file for write...");
    File f = SD.open("/iotest.txt", FILE_WRITE);
    if (!f) {
        Serial.println("Failed to open file for writing.");
        return;
    }
    Serial.println("Writing test line...");
    f.println("ESP32 SuperMini SD I/O test line");
    f.close();
    Serial.println("Write complete. Reopening for read...");
    f = SD.open("/iotest.txt", FILE_READ);
    if (!f) {
        Serial.println("Failed to open file for reading.");
        return;
    }
    Serial.println("Reading back content:");
    while (f.available()) Serial.write(f.read());
    f.close();
    Serial.println("\nRead complete. Test finished successfully.");
}

void loop() {}
