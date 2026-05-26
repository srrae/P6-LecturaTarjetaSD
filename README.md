# Informe Pràctica 6: Bus SPI i Targeta SD

**Autors:** Joel Serrano i Ana Jimenez

**Microcontrolador:** ESP32-S3-DevKitC-1

---

## 1. Objectiu de la pràctica

L’objectiu d’aquesta pràctica és comprendre el funcionament del bus de comunicació SPI utilitzant una targeta SD connectada a la placa ESP32-S3.

Per aconseguir-ho, hem desenvolupat un programa capaç d’inicialitzar la targeta SD, obrir un fitxer de text i mostrar el seu contingut pel monitor sèrie.

## 2. Desenvolupament de la pràctica

Per realitzar aquesta pràctica hem utilitzat la llibreria `SPI.h` per configurar la comunicació SPI i la llibreria `SD.h` per gestionar la lectura de la targeta SD.

El programa inicialitza el bus SPI utilitzant els pins corresponents de l’ESP32-S3 i intenta establir la comunicació amb la targeta SD.

Una vegada inicialitzada correctament, el programa obre un fitxer de text anomenat `archivo.txt` i mostra el seu contingut pel monitor sèrie byte a byte.

## 3. Codi principal (`main.cpp`)

El següent codi inicialitza la comunicació SPI amb una targeta SD i llegeix el contingut d’un fitxer de text.

```cpp
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

File elMeuFitxer;

void setup() {

    Serial.begin(9600);
    delay(1500);

    Serial.println("Iniciant targeta SD...");

    // Configuració SPI3 de l'ESP32-S3
    SPI.begin(12, 13, 11, 10);

    // Inicialització de la targeta SD
    if (!SD.begin(10)) {

        Serial.println("No s'ha pogut inicialitzar la SD");

        return;
    }

    Serial.println("Inicialització reeixida!");

    // Obrim el fitxer
    elMeuFitxer = SD.open("/archivo.txt");

    if (elMeuFitxer) {

        Serial.println("Contingut de archivo.txt:");

        while (elMeuFitxer.available()) {

            Serial.write(elMeuFitxer.read());
        }

        elMeuFitxer.close();

    } else {

        Serial.println("Error en obrir el fitxer");
    }
}

void loop() {

}
```

## 4. Funcionament del codi

Primer inicialitzem la comunicació sèrie i el bus SPI utilitzant la funció `SPI.begin()` amb els pins corresponents de l’ESP32-S3.

Posteriorment, el programa intenta inicialitzar la targeta SD mitjançant `SD.begin()`. Si la inicialització falla, es mostra un missatge d’error pel monitor sèrie i el programa finalitza.

Quan la targeta SD s’inicialitza correctament, obrim el fitxer `archivo.txt` utilitzant la funció `SD.open()`.

A continuació, el programa llegeix el contingut del fitxer byte a byte utilitzant `read()` mentre hi hagi dades disponibles. Cada caràcter llegit s’envia directament al monitor sèrie.

Finalment, el fitxer es tanca correctament amb `close()` una vegada finalitzada la lectura.

## 5. Sortida pel monitor sèrie

Quan executem el programa, el monitor sèrie mostra l’estat de la inicialització de la targeta SD i el contingut del fitxer llegit.

```text
Iniciant targeta SD...

Inicialització reeixida!

Contingut de archivo.txt:

Hola des de la targeta SD!
Prova de comunicació SPI.
```

## 6. Diagrama de flux del programa

```mermaid
flowchart TD

    A[Inici programa] --> B[Inicialitzar monitor sèrie]

    B --> C[Inicialitzar bus SPI]

    C --> D{SD detectada?}

    D -- No --> E[Mostrar error]

    E --> F[Finalitzar programa]

    D -- Sí --> G[Obrir archivo.txt]

    G --> H{Fitxer obert correctament?}

    H -- No --> I[Mostrar error fitxer]

    H -- Sí --> J[Llegir contingut]

    J --> K[Mostrar dades pel monitor sèrie]

    K --> L[Tancar fitxer]

    L --> M[Finalitzar]
```

## 7. Conclusions

Amb aquesta pràctica hem après el funcionament bàsic del bus SPI utilitzant una targeta SD connectada a la placa ESP32-S3.

També hem practicat la inicialització de dispositius SPI i la lectura de fitxers emmagatzemats dins una memòria SD.

Finalment, aquesta pràctica ens ha ajudat a entendre millor la comunicació entre perifèrics utilitzant protocols sèrie d’alta velocitat com l’SPI.


