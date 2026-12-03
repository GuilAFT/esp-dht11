#include "dht11.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static void on_reading(esp_err_t err, const dht11_reading_t *r, void *arg) {
  if (r)
    ESP_LOGI("example", "%d C, %u %%", r->temp, r->hum);
}

void app_main(void) {
  dht11_handle_t dht;
  ESP_ERROR_CHECK(dht11_new(GPIO_NUM_4, &dht));

  while (1) {
    dht11_read(dht, on_reading, NULL);
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
