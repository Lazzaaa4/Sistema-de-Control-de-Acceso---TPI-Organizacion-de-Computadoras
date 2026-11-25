.section .text
.align 2
/* REGISTROS DEL ESP32-C3*/
/* Registro para deshabilitar la salida de un GPIO.
  Se escribe un 1 en el bit del GPIO que se quiere deshabilitar.*/
.equ GPIO_ENABLE_W1TC_REG, 0x60004028
/*Registro que contiene el estado lógico de todos los GPIO.*/
.equ GPIO_IN_REG,          0x6000403C
/* Registro IO_MUX correspondiente al GPIO0.
  El sensor IR de nuestro proyecto está conectado al GPIO0.*/
.equ IO_MUX_GPIO0_REG,     0x60009004
/* CONFIGURACIÓN DEL SENSOR IR*/
/* Número del GPIO utilizado por el sensor */
.equ SENSOR_GPIO,          0
/* Máscara correspondiente al GPIO0 */
.equ SENSOR_MASK,          (1 << SENSOR_GPIO)
/* BITS DEL REGISTRO IO_MUX*/
/* Habilitación de resistencia pull-down */
.equ FUN_WPD_BIT,          7
/* Habilitación de resistencia pull-up */
.equ FUN_WPU_BIT,          8
/* Habilitación del circuito de entrada */
.equ FUN_IE_BIT,           9
/* Campo de selección de función del pin */
.equ MCU_SEL_SHIFT,        12
.equ MCU_SEL_MASK,         0x7
/* Valor 1 en MCU_SEL selecciona la función GPIO.*/
.equ MCU_SEL_GPIO,         1
/* CONFIGURACIÓN DEL SENSOR IR MEDIANTE REGISTROS */
.align 2
.global configurar_sensor_ir_asm
.type configurar_sensor_ir_asm, @function
/* void configurar_sensor_ir_asm(void);
  Configura directamente el GPIO0 como:
  - función GPIO
  - entrada habilitada
  - pull-up habilitado
  - pull-down deshabilitado
  - salida deshabilitada
  No recibe parámetros.
  No devuelve ningún valor.
 */
configurar_sensor_ir_asm:
    /* Leer el registro IO_MUX del GPIO0*/
    li t0, IO_MUX_GPIO0_REG
    lw t1, 0(t0)
    /* Borrar el valor anterior de MCU_SEL
       MCU_SEL ocupa los bits 12, 13 y 14*/
    addi t2, zero, MCU_SEL_MASK
    slli t2, t2, MCU_SEL_SHIFT
    /* Invertimos la máscara para poder borrar
     solamente los bits correspondientes a MCU_SEL.*/
    not t2, t2
    and t1, t1, t2
    /* Seleccionar la función GPIO  MCU_SEL = 1*/
    addi t2, zero, MCU_SEL_GPIO
    slli t2, t2, MCU_SEL_SHIFT
    or t1, t1, t2
    /* Habilitar el circuito de entrada   FUN_IE = 1*/
    addi t2, zero, 1
    slli t2, t2, FUN_IE_BIT
    or t1, t1, t2
    /* Habilitar resistencia pull-up   FUN_WPU = 1*/
    addi t2, zero, 1
    slli t2, t2, FUN_WPU_BIT
    or t1, t1, t2
    /* Deshabilitar resistencia pull-down FUN_WPD = 0*/
    addi t2, zero, 1
    slli t2, t2, FUN_WPD_BIT
    /*Invertir máscara para borrar solamente el bit de pull-down.*/
    not t2, t2
    and t1, t1, t2
    /* Guardar la nueva configuración en IO_MUX*/
    sw t1, 0(t0)
    /* Deshabilitar la salida del GPIO0*/
    li t0, GPIO_ENABLE_W1TC_REG
    addi t1, zero, SENSOR_MASK
    /*Escribir un 1 en el bit 0 deshabilitala salida del GPIO0 sin modificar otros GPIO.*/
    sw t1, 0(t0)
    /*Asegura que los accesos a los registros del periférico hayan terminado.*/
    fence iorw, iorw
    ret
.size configurar_sensor_ir_asm, .-configurar_sensor_ir_asm
/* LECTURA DIRECTA DEL SENSOR IR*/
.align 2
.global leer_sensor_ir_asm
.type leer_sensor_ir_asm, @function
/* int leer_sensor_ir_asm(void);
   Lee directamente el estado eléctrico del GPIO0.
   Devuelve:
   a0 = 0 cuando el GPIO0 está en nivel bajo
   a0 = 1 cuando el GPIO0 está en nivel alto
   En el circuito:
   0 = presencia detectada
   1 = sin presencia*/
leer_sensor_ir_asm:
    /* Dirección del registro de entrada GPIO */
    li t0, GPIO_IN_REG
    /* Leer el estado de todos los GPIO */
    lw t1, 0(t0)
    /* Desplazar el bit del sensor hasta la posición 0. Como SENSOR_GPIO vale 0, no cambia el número,
       pero queda preparado para entender cómo se selecciona un GPIO determinado.*/
    srli t1, t1, SENSOR_GPIO
    /* Conservar solamente el bit menos significativo.*/
    andi a0, t1, 1
    ret
.size leer_sensor_ir_asm, .-leer_sensor_ir_asm
/* FUNCIONES AUXILIARES INTERNAS */
/* comparar_bytes_asm
   a0 = dirección del primer texto
   a1 = dirección del segundo texto
   a2 = cantidad de bytes a comparar
   Devuelve: a0 = 1 si todos los bytes son iguales y a0 = 0 si encuentra una diferencia
   Esta función es interna. No se llama directamente desde C.*/
.align 2
.type comparar_bytes_asm, @function
comparar_bytes_asm:
    /* Una cantidad negativa de bytes no es válida.*/
    blt a2, zero, bytes_diferentes
    /* t0 funciona como índice.*/
    add t0, zero, zero
comparar_bytes_bucle:
    /* Si el índice llegó a la cantidad de bytes, todos los caracteres fueron iguales.*/
    beq t0, a2, bytes_iguales
    /* Leer primer_texto[t0].*/
    add t1, a0, t0
    lbu t2, 0(t1)
    /* Leer segundo_texto[t0].*/
    add t1, a1, t0
    lbu t3, 0(t1)
    /* Si los bytes son diferentes, terminar inmediatamente.*/
    bne t2, t3, bytes_diferentes
    /* Avanzar al siguiente byte.*/
    addi t0, t0, 1
    jal zero, comparar_bytes_bucle
bytes_iguales:
    addi a0,zero, 1
    ret
bytes_diferentes:
    li a0, 0
    ret
.size comparar_bytes_asm, .-comparar_bytes_asm
/* VALIDACIÓN COMPLETA DE CLAVE */
.align 2
.global validar_clave_asm
.type validar_clave_asm, @function
/* int validar_clave_asm(const char *clave_ingresada,const char *clave_guardada,int longitud_ingresada,int longitud_correcta);
   Argumentos:
   a0 = dirección de la clave ingresada
   a1 = dirección de la clave guardada
   a2 = longitud ingresada
   a3 = longitud correcta
   Devuelve:
   a0 = 1 si las claves son iguales
   a0 = 0 si son diferentes*/
validar_clave_asm:
    /* Rechazar longitudes negativas.*/
    blt a2, zero, clave_invalida
    blt a3, zero, clave_invalida
    /* Antes de comparar los caracteres, las longitudes deben coincidir.*/
    bne a2, a3, clave_invalida
    /* Las longitudes coinciden.
       comparar_bytes_asm ya necesita:
       a0 = clave ingresada
       a1 = clave guardada
       a2 = cantidad de caracteres
       Por eso podemos saltar directamente.*/
    jal zero, comparar_bytes_asm
clave_invalida:
    add a0,zero, zero
    ret
.size validar_clave_asm, .-validar_clave_asm
/* COMPROBACIÓN DE TECLA NUMÉRICA */
.align 2
.global tecla_es_numero_asm
.type tecla_es_numero_asm, @function
/* int tecla_es_numero_asm(char tecla);
   Argumento:
   a0 = carácter recibido
   Devuelve:
   a0 = 1 si el carácter está entre '0' y '9'
   a0 = 0 si no es un número*/
tecla_es_numero_asm:
    /* Si tecla < '0', no es un número.*/
    addi t0, zero, '0'
    blt a0, t0, tecla_no_numerica
    /* Si tecla > '9', no es un número. */
    addi t0, zero, '9'
    blt t0, a0, tecla_no_numerica
    /* Está entre '0' y '9'.*/
    addi a0,zero,1
    ret
tecla_no_numerica:
    add a0,zero,zero
    ret
.size tecla_es_numero_asm, .-tecla_es_numero_asm