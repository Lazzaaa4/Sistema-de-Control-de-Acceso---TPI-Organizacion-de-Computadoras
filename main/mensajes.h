#ifndef MENSAJES_H
#define MENSAJES_H
void mensajes_inicio(void);
void mensajes_esperando_presencia(void);
void mensajes_esperando_clave(void);
void mensajes_acceso_concedido(void);
void mensajes_acceso_denegado(int intentos_restantes);
void mensajes_intento_cancelado(void);
void mensajes_clave_borrada(void);
void mensajes_bloqueo_iniciado(int segundos);
void mensajes_bloqueo_restante(int segundos);
void mensajes_bloqueo_finalizado(void);
#endif
