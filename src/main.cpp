#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_freertos_hooks.h" 

void vTaskFunction(void *pvParameters);
bool my_vApplicationIdleHook(void);  

const char *pcTextForTask1 = "Task 1 is running\r\n";
const char *pcTextForTask2 = "Task 2 is running\r\n";

volatile unsigned long ulIdleCycleCount = 0UL;

void setup(void)
{
    Serial.begin(9600);
    esp_register_freertos_idle_hook(my_vApplicationIdleHook); //	Gọi my_vApplicationIdleHook() mỗi khi Idle Task được thực thi
    xTaskCreate(vTaskFunction, "Task 2", 2000, (void*)pcTextForTask2, 1, NULL);
    xTaskCreate(vTaskFunction, "Task 1", 2000, (void*)pcTextForTask1, 1, NULL);
    vTaskDelete(NULL);
}

void vTaskFunction(void *pvParameters)
{
    char *pcTaskName = (char *)pvParameters;
    const TickType_t xDelay250ms = pdMS_TO_TICKS(250);

    for (;;) {
        Serial.print(pcTaskName);
        Serial.print("ulIdleCycleCount = ");
        Serial.println(ulIdleCycleCount);
        vTaskDelay(xDelay250ms);
    }
}

bool my_vApplicationIdleHook(void)
{
    ulIdleCycleCount++;  
    return true;  //Tiếp tục giữ idle hook đã đăng ký, để nó tiếp tục được gọi trong tương lai.
}

void loop(void)
{
}
