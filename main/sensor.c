#include "sensor.h"
#include "config.h"
#include "asm_utils.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define CANTIDAD_LECTURAS_ESTABLES 5
#define TIEMPO_ENTRE_LECTURAS_MS 20
//Inicializa el pin del sensor IR
void sensor_configurar(void){
    configurar_sensor_ir_asm();
}
//Determina si hay presencia
bool sensor_hay_presencia(void){
    return leer_sensor_ir_asm() == SENSOR_NIVEL_ACTIVO;
}
//Realiza un muestreo del sensor para detectar presencia constante y no falsos positivos
static bool confirmar_estado(bool presencia_esperada){
    for (int i = 0; i < CANTIDAD_LECTURAS_ESTABLES; i++) {
        if (sensor_hay_presencia() != presencia_esperada) {
            return false;
        }
        vTaskDelay(pdMS_TO_TICKS(TIEMPO_ENTRE_LECTURAS_MS));
    }
    return true;
}
//Confirma la presencia
bool sensor_presencia_estable(void){
    return confirmar_estado(true);
}
//Rechaza la presencia
bool sensor_ausencia_estable(void){
    return confirmar_estado(false);
}
