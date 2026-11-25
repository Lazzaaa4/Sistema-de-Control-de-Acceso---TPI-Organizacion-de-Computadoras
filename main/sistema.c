#include "sistema.h"
#include <stdio.h>
#include <stddef.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "config.h"
#include "sensor.h"
#include "teclado.h"
#include "leds.h"
#include "acceso.h"
#include "mensajes.h"
//Se definen los estados del sistema y se agrupan todas las variables
typedef enum {ESTADO_ESPERANDO_PRESENCIA,ESTADO_ESPERANDO_CLAVE,ESTADO_ACCESO_CONCEDIDO,ESTADO_ACCESO_DENEGADO,ESTADO_BLOQUEADO} estado_sistema_t;
typedef struct {
    estado_sistema_t estado;
    char clave[LONGITUD_MAXIMA_CLAVE + 1];
    size_t cantidad_digitos;
    int intentos_fallidos;
} sistema_t;
//Configura el sensor, los leds y el teclado
static void hardware_configurar(void){
    sensor_configurar();
    leds_configurar();
    teclado_configurar();
}
//Limpia la clave ingresada
static void sistema_reiniciar_clave(sistema_t *sistema){
    acceso_limpiar_clave(sistema->clave, &sistema->cantidad_digitos);
}
//Define el estado donde se espera la presencia
static void estado_esperando_presencia(sistema_t *sistema){
    leds_apagar_todos();
    mensajes_esperando_presencia();
    while (!sensor_presencia_estable()) {
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    sistema_reiniciar_clave(sistema);
    sistema->estado = ESTADO_ESPERANDO_CLAVE;
}
//Llama a la validacion de la clave
static void procesar_confirmacion(sistema_t *sistema){
    if (sistema->cantidad_digitos == 0) {
        printf("\nNo ingreso ningun numero.\n");
        printf("Clave: ");
        fflush(stdout);
        return;
    }
    if (acceso_clave_correcta(
            sistema->clave,
            sistema->cantidad_digitos
        )) {
        sistema->intentos_fallidos = 0;
        sistema->estado = ESTADO_ACCESO_CONCEDIDO;
        return;
    }
    sistema->intentos_fallidos++;
    if (sistema->intentos_fallidos >= MAX_INTENTOS) {
        sistema->estado = ESTADO_BLOQUEADO;
    } else {
        sistema->estado = ESTADO_ACCESO_DENEGADO;
    }
}
//Procesa un digito ingresado
static void procesar_tecla(sistema_t *sistema,char tecla){
    if (tecla == '#') {
        procesar_confirmacion(sistema);
        return;
    }
    if (tecla == '*') {
        sistema_reiniciar_clave(sistema);
        mensajes_clave_borrada();
        return;
    }
    if (acceso_agregar_digito(sistema->clave,&sistema->cantidad_digitos,tecla)) {
        printf("*");
        fflush(stdout);
        return;
    }
    if (sistema->cantidad_digitos >= LONGITUD_MAXIMA_CLAVE) {
        printf("\nLongitud maxima alcanzada.\n");
        printf("# = confirmar | * = borrar\n");
    }
}
//Define el estado donde se espera que el usuario ingrese la clave
static void estado_esperando_clave(sistema_t *sistema){
    leds_patron_esperando_clave();
    mensajes_esperando_clave();
    while (sistema->estado == ESTADO_ESPERANDO_CLAVE) {
        if (sensor_ausencia_estable()) {
            mensajes_intento_cancelado();
            sistema_reiniciar_clave(sistema);
            sistema->estado = ESTADO_ESPERANDO_PRESENCIA;
            return;
        }
        char tecla = teclado_leer_tecla();
        if (tecla == '\0') {
            vTaskDelay(pdMS_TO_TICKS(20));
            continue;
        }
        procesar_tecla(sistema, tecla);
    }
}
//Define el estado donde el usuario puso la clave correcta
static void estado_acceso_concedido(sistema_t *sistema){
    mensajes_acceso_concedido();
    leds_patron_acceso_concedido();
    sistema_reiniciar_clave(sistema);
    printf("Esperando que la persona se retire...\n");
    while (sensor_hay_presencia()) {
        vTaskDelay(pdMS_TO_TICKS(100));
    }
    sistema->estado = ESTADO_ESPERANDO_PRESENCIA;
}
//Define el estado donde el usuario puso una clave incorrecta
static void estado_acceso_denegado(sistema_t *sistema){
    mensajes_acceso_denegado(MAX_INTENTOS - sistema->intentos_fallidos);
    leds_patron_acceso_denegado();
    sistema_reiniciar_clave(sistema);
    sistema->estado = sensor_hay_presencia();
    if (sensor_hay_presencia()) {
        sistema->estado = ESTADO_ESPERANDO_CLAVE;
    } else {
        sistema->estado = ESTADO_ESPERANDO_PRESENCIA;
}
}
//Estado de espera cuando el usuario tuvo demasiados intentos incorrectos
static void estado_bloqueado(sistema_t *sistema){
    leds_apagar_todos();
    int segundos = TIEMPO_BLOQUEO_MS / 1000;
    mensajes_bloqueo_iniciado(segundos);
    while (segundos > 0) {
        if (sensor_ausencia_estable()) {
            printf("La persona se retiro durante el bloqueo.\n");
            break;
        }
        mensajes_bloqueo_restante(segundos);
        leds_patron_bloqueo_un_segundo();
        segundos--;
    }
    leds_apagar_todos();
    mensajes_bloqueo_finalizado();
    sistema->intentos_fallidos = 0;
    sistema_reiniciar_clave(sistema);
    sistema->estado = sensor_hay_presencia()
        ? ESTADO_ESPERANDO_CLAVE
        : ESTADO_ESPERANDO_PRESENCIA;
}
//Ejecuta los distintos estados
static void ejecutar_estado(sistema_t *sistema){
    switch (sistema->estado) {
        case ESTADO_ESPERANDO_PRESENCIA:
            estado_esperando_presencia(sistema);
            break;
        case ESTADO_ESPERANDO_CLAVE:
            estado_esperando_clave(sistema);
            break;
        case ESTADO_ACCESO_CONCEDIDO:
            estado_acceso_concedido(sistema);
            break;
        case ESTADO_ACCESO_DENEGADO:
            estado_acceso_denegado(sistema);
            break;
        case ESTADO_BLOQUEADO:
            estado_bloqueado(sistema);
            break;
        default:
            leds_apagar_todos();
            sistema->estado = ESTADO_ESPERANDO_PRESENCIA;
            break;
    }
}
//Ejecucion del inicio del sistema
void sistema_ejecutar(void){
    hardware_configurar();
    sistema_t sistema = {
        .estado = ESTADO_ESPERANDO_PRESENCIA,
        .clave = {0},
        .cantidad_digitos = 0,
        .intentos_fallidos = 0
    };
    mensajes_inicio();
    while (true) {
        ejecutar_estado(&sistema);
        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
