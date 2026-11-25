#ifndef ACCESO_H
#define ACCESO_H
#include <stdbool.h>
#include <stddef.h>
bool acceso_clave_correcta(const char *clave_ingresada,size_t cantidad_digitos);
void acceso_limpiar_clave(char *clave,size_t *cantidad_digitos);
bool acceso_agregar_digito(char *clave,size_t *cantidad_digitos,char tecla);
#endif
