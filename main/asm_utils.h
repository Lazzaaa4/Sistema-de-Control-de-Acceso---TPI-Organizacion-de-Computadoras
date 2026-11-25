#ifndef ASM_UTILS_H
#define ASM_UTILS_H
int validar_clave_asm(const char *clave_ingresada,const char *clave_guardada,int longitud_ingresada,int longitud_correcta);
int tecla_es_numero_asm(char tecla);
void configurar_sensor_ir_asm(void);
int leer_sensor_ir_asm(void);
#endif
