#ifndef SENSOR_H
#define SENSOR_H
#include <stdbool.h>
void sensor_configurar(void);
bool sensor_hay_presencia(void);
bool sensor_presencia_estable(void);
bool sensor_ausencia_estable(void);
#endif
