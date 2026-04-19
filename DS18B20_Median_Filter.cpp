#include <OneWire.h>             // Library for 1-Wire protocol
#include <DallasTemperature.h>   // Library for DS18B20

#define ONE_WIRE_BUS 15          // DS18B20 data pin
#define NUM_SAMPLES 100          // Number of samples
#define DELAY_MS 2000            // Delay between readings
#define WINDOW_SIZE 3            // Median filter window size

OneWire oneWire(ONE_WIRE_BUS);   // 1-Wire bus object
DallasTemperature sensors(&oneWire);

float rawData[NUM_SAMPLES];      // Array for raw temperature data
float filteredData[NUM_SAMPLES]; // Array for filtered temperature data

// Sort a small array for median calculation
void sortArray(float arr[], int size) {
  for (int i = 0; i < size - 1; i++) {
    for (int j = 0; j < size - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        float temp = arr[j];
        arr[j] = arr[j + 1];
        arr[j + 1] = temp;
      }
    }
  }
}

// Return median value from a small window
float getMedian(float arr[], int size) {
  float temp[WINDOW_SIZE];

  for (int i = 0; i < size; i++) {
    temp[i] = arr[i];
  }

  sortArray(temp, size);
  return temp[size / 2];
}

// Apply median filter to full data array
void applyMedianFilter(float input[], float output[], int length) {
  int halfWindow = WINDOW_SIZE / 2;

  for (int i = 0; i < length; i++) {
    // Keep edge values unchanged
    if (i < halfWindow || i >= length - halfWindow) {
      output[i] = input[i];
    } else {
      float window[WINDOW_SIZE];

      // Fill local window around current sample
      for (int j = 0; j < WINDOW_SIZE; j++) {
        window[j] = input[i - halfWindow + j];
      }

      // Save median value for current sample
      output[i] = getMedian(window, WINDOW_SIZE);
    }
  }
}

// Print one data array
void printArray(const char *label, float arr[], int size) {
  Serial.println(label);

  for (int i = 0; i < size; i++) {
    Serial.print(i + 1);
    Serial.print(" | T: ");
    Serial.print(arr[i], 2);
    Serial.println(" C");
  }

  Serial.println();
}

// Print raw and filtered values together
void printComparison() {
  for (int i = 0; i < NUM_SAMPLES; i++) {
    Serial.print(i + 1);
    Serial.print(" | Raw: ");
    Serial.print(rawData[i], 2);
    Serial.print(" C | Median: ");
    Serial.print(filteredData[i], 2);
    Serial.println(" C");
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize DS18B20 sensor
  sensors.begin();
}

void loop() {
  // Collect temperature samples
  for (int i = 0; i < NUM_SAMPLES; i++) {
    sensors.requestTemperatures();           // Start measurement
    rawData[i] = sensors.getTempCByIndex(0); // Read temperature

    Serial.print("T");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(rawData[i], 2);
    Serial.println(" C");

    delay(DELAY_MS);
  }

  // Apply median filter to collected data
  applyMedianFilter(rawData, filteredData, NUM_SAMPLES);

  // Print results
  printArray("Raw values:", rawData, NUM_SAMPLES);
  printArray("Filtered values:", filteredData, NUM_SAMPLES);
  printComparison();

  // Stop after one full test cycle
  while (1) {
    delay(1000);
  }
}
