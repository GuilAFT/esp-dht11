# esp-dht11

Non-blocking DHT11 driver for ESP-IDF. The RMT peripheral times the pulses, so
there's no bit-banging and no interrupts get turned off.

Written for the ESP32 on ESP-IDF 6.1.

## Wiring

DATA goes to any GPIO that can be both input and output. The internal pull-up
is enabled, but on longer wires add a 4.7k to 10k resistor to 3.3V.

## Usage

In your project's `main/idf_component.yml`:

```yaml
dependencies:
  dht11:
    git: git@github.com:GuilAFT/esp-dht11.git
```

```c
#include "dht11.h"

static void on_reading(esp_err_t err, const dht11_reading_t *r, void *arg) {
  if (r)
    printf("%d C, %u %%\n", r->temp, r->hum);
}

dht11_handle_t dht;
ESP_ERROR_CHECK(dht11_new(GPIO_NUM_4, &dht));
dht11_read(dht, on_reading, NULL);
```

`dht11_read()` doesn't block: it pulls the line low and returns. An `esp_timer`
releases the line 30 ms later and arms the RMT, which captures the frame on its
own. 10 ms after that the same timer decodes it and calls your callback from
the esp_timer task, so keep the callback short (notify a task, push to a queue,
that kind of thing).

When a read fails the callback gets a NULL `reading` and one of
`ESP_ERR_TIMEOUT` (sensor didn't answer), `ESP_ERR_INVALID_SIZE` (incomplete
frame) or `ESP_ERR_INVALID_CRC`. One read at a time per sensor, and the DHT11
needs at least 1 s between reads.

The RMT channel is only enabled during a read, so the driver doesn't keep the
chip out of automatic light sleep when `CONFIG_PM_ENABLE` is on.

Full example in `examples/basic`.
