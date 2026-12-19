#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>

/* Return codes of dht22_read() */
#define DHT22_OK            0U
#define DHT22_ERR_NO_REPLY  1U
#define DHT22_ERR_TIMEOUT   2U
#define DHT22_ERR_CHECKSUM  3U

void    dht22_init(void);
uint8_t dht22_read(int16_t *temp_x10, int16_t *hum_x10);

#endif /* DHT22_H */
