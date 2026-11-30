# Makefile - Taller 1 de Programación
#
#   make                    compila ./taller y ./pruebas_publicas
#   make probar             corre todas las pruebas públicas
#   make probar PARTE=A     solo una parte: A, B, C o F
#   make estricto           compila con -Werror, igual que GitHub
#   make ocultas            (solo el docente) pruebas ocultas
#   make clean              borra los ejecutables

CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -Isrc
PARTE  ?= ABCF

SRC = src/cadenas.c src/lenguajes.c src/expresiones.c
HDR = src/cadenas.h src/lenguajes.h src/expresiones.h

all: taller pruebas_publicas

taller: $(SRC) src/taller.c $(HDR)
	$(CC) $(CFLAGS) $(SRC) src/taller.c -o $@

pruebas_publicas: $(SRC) pruebas/pruebas.c $(HDR)
	$(CC) $(CFLAGS) $(SRC) pruebas/pruebas.c -o $@

probar: pruebas_publicas
	./pruebas_publicas $(PARTE)

estricto:
	@$(MAKE) --no-print-directory clean
	@$(MAKE) --no-print-directory all CFLAGS="$(CFLAGS) -Werror"

# Pruebas ocultas: NO están en el repositorio de los equipos. El docente
# copia pruebas_ocultas.c en pruebas/ después de las 13:00 y ejecuta make ocultas.
ocultas:
	@if [ -f pruebas/pruebas_ocultas.c ]; then \
	    $(CC) $(CFLAGS) $(SRC) pruebas/pruebas_ocultas.c -o pruebas_ocultas && ./pruebas_ocultas; \
	else \
	    echo "Las pruebas ocultas no están en tu repositorio: las corre el docente después del cierre."; \
	    echo "Para prepararte, prueba casos borde: λ (\"\"), ∅, n = 0 y resultados que caben justo."; \
	fi

clean:
	rm -f taller pruebas_publicas pruebas_ocultas

.PHONY: all probar estricto ocultas clean
