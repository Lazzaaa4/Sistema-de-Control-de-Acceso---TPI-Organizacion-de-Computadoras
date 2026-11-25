#include "mensajes.h"
#include <stdio.h>
void mensajes_inicio(void){
    printf("\n\n");
    printf("========================================\n");
    printf("CONTROL DE ACCESO INICIADO\n");
    printf("Sensor IR conectado en GPIO0\n");
    printf("Sensor configurado y leido desde assembler RISC-V\n");
    printf("Clave y teclas validadas mediante assembler RISC-V\n");
    printf("========================================\n");
}
void mensajes_esperando_presencia(void){
    printf("\n");
    printf("========================================\n");
    printf("PUNTO DE CONTROL OPERATIVO\n");
    printf("Esperando presencia frente al sensor IR\n");
    printf("========================================\n");
}
void mensajes_esperando_clave(void){
    printf("\n");
    printf("Presencia detectada.\n");
    printf("Ingrese la clave con el teclado.\n");
    printf("# = confirmar\n");
    printf("* = borrar la clave completa\n");
    printf("Clave: ");
    fflush(stdout);
}
void mensajes_acceso_concedido(void){
    printf("\n\n");
    printf("========================\n");
    printf("    ACCESO CONCEDIDO\n");
    printf("========================\n");
}
void mensajes_acceso_denegado(int intentos_restantes){
    printf("\n\n");
    printf("========================\n");
    printf("     ACCESO DENEGADO\n");
    printf("========================\n");
    printf("Intentos restantes: %d\n", intentos_restantes);
}
void mensajes_intento_cancelado(void){
    printf("\n\n");
    printf("La persona se retiro.\n");
    printf("Intento cancelado automaticamente.\n");
}
void mensajes_clave_borrada(void){
    printf("\n");
    printf("Clave borrada.\n");
    printf("Clave: ");
    fflush(stdout);
}
void mensajes_bloqueo_iniciado(int segundos){
    printf("\n");
    printf("Demasiados intentos incorrectos.\n");
    printf("Sistema bloqueado durante %d segundos.\n", segundos);
}
void mensajes_bloqueo_restante(int segundos){
    printf("Bloqueo: %d segundos restantes\n", segundos);
}
void mensajes_bloqueo_finalizado(void){
    printf("Bloqueo finalizado.\n");
}
