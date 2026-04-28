#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

File elMeuFitxer;

void setup() {
    Serial.begin(9600);
    delay(1500); // Temps de cortesia per al monitor sèrie
    
    Serial.println("Iniciant targeta SD...");
    
    // SPI3 per defecte a l'ESP32-S3: SCK=12, MISO=13, MOSI=11, SS=10 [cite: 230]
    // Forcem la inicialització del bus SPI amb aquests pins
    SPI.begin(12, 13, 11, 10); 

    // Intentem inicialitzar la SD amb el pin 10 com a CS [cite: 230]
    if (!SD.begin(10)) {
        Serial.println("No s'ha pogut inicialitzar la SD [cite: 293]");
        return;
    }
    
    Serial.println("Inicialització reeixida! [cite: 297]");
    
    // Obrim el fitxer. Recorda que ha d'estar a l'arrel de la SD [cite: 298]
    elMeuFitxer = SD.open("/archivo.txt"); 
    
    if (elMeuFitxer) {
        Serial.println("Contingut de archivo.txt:");
        
        // Llegim el fitxer byte a byte fins que no quedi res [cite: 300, 301]
        while (elMeuFitxer.available()) {
            Serial.write(elMeuFitxer.read());
        }
        
        // Tanquem el fitxer en acabar [cite: 303]
        elMeuFitxer.close();
    } else {
        Serial.println("Error en obrir el fitxer [cite: 305]");
    }
}

void loop() {
    // No fem res al bucle principal
}