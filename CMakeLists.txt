idf_component_register(SRCS "dht11.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_driver_gpio
                       PRIV_REQUIRES esp_driver_rmt esp_timer)
