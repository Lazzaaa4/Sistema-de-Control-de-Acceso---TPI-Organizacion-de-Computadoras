idf_component_register(
    SRCS
        "hello_world_main.c"
        "sistema.c"
        "sensor.c"
        "teclado.c"
        "leds.c"
        "acceso.c"
        "mensajes.c"
        "mi_asm.S"
    INCLUDE_DIRS "."
    REQUIRES driver
)
