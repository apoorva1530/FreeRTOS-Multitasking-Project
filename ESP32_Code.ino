/*
  Project: FreeRTOS Multitasking Visualisation System
  Board: ESP32 DevKit
  IDE: Arduino IDE with ESP32 board support

  Task 1: Toggle LED 1 on GPIO 18 every 500 ms
  Task 2: Toggle LED 2 on GPIO 19 every 1000 ms
  Task 3: Print a status message every 2000 ms

  Hardware connections:
    GPIO 18 -> 220 ohm resistor -> LED 1 anode (+)
    LED 1 cathode (-) -> GND
    GPIO 19 -> 220 ohm resistor -> LED 2 anode (+)
    LED 2 cathode (-) -> GND

  Use a common GND. Set Serial Monitor to 115200 baud.
*/
#include <Arduino.h>

const int LED1_PIN = 18;
const int LED2_PIN = 19;

void led1Task(void *parameter) {
  bool ledState = LOW;
  for (;;) {
    ledState = !ledState;
    digitalWrite(LED1_PIN, ledState);
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void led2Task(void *parameter) {
  bool ledState = LOW;
  for (;;) {
    ledState = !ledState;
    digitalWrite(LED2_PIN, ledState);
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}

void monitorTask(void *parameter) {
  unsigned long messageCount = 0;
  for (;;) {
    Serial.print("Task 3: System is running | Message: ");
    Serial.println(++messageCount);
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  digitalWrite(LED2_PIN, LOW);

  xTaskCreate(led1Task, "LED1_Task", 2048, NULL, 1, NULL);
  xTaskCreate(led2Task, "LED2_Task", 2048, NULL, 1, NULL);
  xTaskCreate(monitorTask, "Monitor_Task", 2048, NULL, 1, NULL);
}

void loop() {
  // Application activities are performed by the FreeRTOS tasks.
  vTaskDelay(pdMS_TO_TICKS(1000));
}
