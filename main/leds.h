#ifndef LEDS_H
#define LEDS_H
#include <stdbool.h>
#include "driver/gpio.h"
void leds_configurar(void);
void led_controlar(gpio_num_t led, bool encender);
void leds_apagar_todos(void);
void leds_patron_esperando_clave(void);
void leds_patron_acceso_concedido(void);
void leds_patron_acceso_denegado(void);
void leds_patron_bloqueo_un_segundo(void);
#endif
