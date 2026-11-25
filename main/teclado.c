#include "teclado.h"
#include "config.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_rom_sys.h"
static const gpio_num_t columnas[4] = {L1, L2, L3, L4};
static const gpio_num_t filas[4] = {R1, R2, R3, R4};
static const char mapa_teclado[4][4] = {
    {'A', '3', '2', '1'},
    {'B', '6', '5', '4'},
    {'C', '9', '8', '7'},
    {'D', '#', '0', '*'}
};
//Hace reset a las columnas
static void desactivar_columnas(void){
    for (int i = 0; i < 4; i++) {
        gpio_set_level(columnas[i], 1);
    }
}
//Configura los gpios conectados a las columnas y a las filas
void teclado_configurar(void){
    gpio_config_t configuracion_columnas = {
        .pin_bit_mask =
            (1ULL << L1) |
            (1ULL << L2) |
            (1ULL << L3) |
            (1ULL << L4),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&configuracion_columnas));
    desactivar_columnas();
    gpio_config_t configuracion_filas = {
        .pin_bit_mask =
            (1ULL << R1) |
            (1ULL << R2) |
            (1ULL << R3) |
            (1ULL << R4),

        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    ESP_ERROR_CHECK(gpio_config(&configuracion_filas));
}
//Hace lectura de un caracter presionado, poniendo en 0 una columna y lee todas las filas para ver si hay un 0.
static char leer_crudo(void){
    desactivar_columnas();
    for (int columna = 0; columna < 4; columna++) {
        gpio_set_level(columnas[columna], 0);
        esp_rom_delay_us(100);
        for (int fila = 0; fila < 4; fila++) {
            if (gpio_get_level(filas[fila]) == 0) {
                char tecla = mapa_teclado[fila][columna];
                gpio_set_level(columnas[columna], 1);
                return tecla;
            }
        }
        gpio_set_level(columnas[columna], 1);
    }
    return '\0';
}
//Asegura que una tecla se presiono o no
char teclado_leer_tecla(void){
    char tecla = leer_crudo();
    if (tecla == '\0') {
        return '\0';
    }
    vTaskDelay(pdMS_TO_TICKS(30));
    if (leer_crudo() != tecla) {
        return '\0';
    }
    while (leer_crudo() != '\0') {
        vTaskDelay(pdMS_TO_TICKS(10));
    }
    return tecla;
}
