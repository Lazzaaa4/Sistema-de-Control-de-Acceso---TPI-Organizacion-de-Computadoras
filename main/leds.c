#include "leds.h"
#include "config.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
//Hace que el sistema espere
static void esperar_ms(int tiempo_ms){
    vTaskDelay(pdMS_TO_TICKS(tiempo_ms));
}
//Inicializa los leds
void leds_configurar(void){
    gpio_config_t configuracion = {
        .pin_bit_mask =
            (1ULL << LED_ESPERANDO) |
            (1ULL << LED_CONCEDIDO) |
            (1ULL << LED_DENEGADO) |
            (1ULL << LED_BLOQUEO),
        .mode = GPIO_MODE_OUTPUT_OD,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&configuracion));
    leds_apagar_todos();
}
//Enciende o apaga un led especifico
void led_controlar(gpio_num_t led, bool encender){
    gpio_set_level(led,encender ? LED_ENCENDIDO : LED_APAGADO);
}
//Enciente todos los leds
static void encender_todos(void){
    led_controlar(LED_ESPERANDO, true);
    led_controlar(LED_CONCEDIDO, true);
    led_controlar(LED_DENEGADO, true);
    led_controlar(LED_BLOQUEO, true);
}
//Apaga todos los leds
void leds_apagar_todos(void){
    led_controlar(LED_ESPERANDO, false);
    led_controlar(LED_CONCEDIDO, false);
    led_controlar(LED_DENEGADO, false);
    led_controlar(LED_BLOQUEO, false);
}
//Enciende un led por un tiempo especifico y luego lo apaga
static void destello_individual(gpio_num_t led, int tiempo_ms){
    led_controlar(led, true);
    esperar_ms(tiempo_ms);
    led_controlar(led, false);
}
//Las funciones restantes invocan los distintos patrones de leds para los estados del sistema
void leds_patron_esperando_clave(void){
    leds_apagar_todos();
    destello_individual(LED_ESPERANDO, 150);
    destello_individual(LED_CONCEDIDO, 150);
    destello_individual(LED_DENEGADO, 150);
    destello_individual(LED_BLOQUEO, 150);
    led_controlar(LED_ESPERANDO, true);
}
void leds_patron_acceso_concedido(void){
    leds_apagar_todos();
    for (int i = 0; i < 3; i++) {
        encender_todos();
        esperar_ms(250);
        leds_apagar_todos();
        esperar_ms(200);
    }
    led_controlar(LED_CONCEDIDO, true);
    esperar_ms(500);
    leds_apagar_todos();
}
void leds_patron_acceso_denegado(void){
    leds_apagar_todos();
    for (int i = 0; i < 4; i++) {
        led_controlar(LED_ESPERANDO, true);
        led_controlar(LED_DENEGADO, true);
        led_controlar(LED_CONCEDIDO, false);
        led_controlar(LED_BLOQUEO, false);
        esperar_ms(180);
        led_controlar(LED_ESPERANDO, false);
        led_controlar(LED_DENEGADO, false);
        led_controlar(LED_CONCEDIDO, true);
        led_controlar(LED_BLOQUEO, true);
        esperar_ms(180);
    }
    leds_apagar_todos();
    destello_individual(LED_DENEGADO, 400);
}
void leds_patron_bloqueo_un_segundo(void){
    destello_individual(LED_ESPERANDO, 100);
    destello_individual(LED_CONCEDIDO, 100);
    destello_individual(LED_DENEGADO, 100);
    destello_individual(LED_BLOQUEO, 200);
    destello_individual(LED_DENEGADO, 100);
    destello_individual(LED_CONCEDIDO, 100);
    destello_individual(LED_ESPERANDO, 100);
    esperar_ms(100);
}
