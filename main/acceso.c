#include "acceso.h"
#include <string.h>
#include "config.h"
#include "asm_utils.h"
//Verifica que la clave ingresada coincida con la clave correcta
bool acceso_clave_correcta(const char *clave_ingresada,size_t cantidad_digitos){
    const int longitud_correcta =(int)(sizeof(CLAVE_CORRECTA) - 1);
    return validar_clave_asm(clave_ingresada, CLAVE_CORRECTA, (int)cantidad_digitos, longitud_correcta ) == 1;
}
//Vacia el contenido ingresado actualmente (Como un reset)
void acceso_limpiar_clave(char *clave,size_t *cantidad_digitos){
    *cantidad_digitos = 0;
    memset(clave, 0, LONGITUD_MAXIMA_CLAVE+1);
}
//Valida que la tecla presionada sea un digito permitido y la añade a la clave que se esta ingresando
bool acceso_agregar_digito(char *clave,size_t *cantidad_digitos,char tecla){
    if (!tecla_es_numero_asm(tecla)) {
        return false;
    }
    if (*cantidad_digitos >= LONGITUD_MAXIMA_CLAVE) {
        return false;
    }
    clave[*cantidad_digitos] = tecla;
    (*cantidad_digitos)++;
    clave[*cantidad_digitos] = '\0';
    return true;
}
