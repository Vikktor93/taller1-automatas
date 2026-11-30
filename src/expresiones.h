/*
 * expresiones.h - Parte C: expresiones regulares
 *
 * Las ER se escriben en sintaxis POSIX extendida (como en el Laboratorio 1):
 *   unión: a|b    clausura: a*    una o más: a+    opcional: a?
 *   n veces: a{3}   clase: [0-9]   punto literal: \.
 * No escribas ^ ni $: er_pertenece ya ancla la ER a la cadena completa.
 */
#ifndef EXPRESIONES_H
#define EXPRESIONES_H

#include <stddef.h>
#include "lenguajes.h"

#define MAX_ER 1024

/* ---------- Funciones DADAS ---------- */

/* Retorna 1 si w ∈ L(er), 0 si no, y -1 si la ER tiene un error. */
int er_pertenece(const char *er, const char *w);

/* R = Σ^{<=n}: todas las cadenas sobre el alfabeto de largo <= n, en orden
 * canónico (de la más corta a la más larga). El alfabeto es un texto con
 * un símbolo por carácter, por ejemplo "ab" o "01".
 * Ejemplo: er_sigma_hasta("ab", 2, &R) -> {λ, a, b, aa, ab, ba, bb}
 * Retorna 0, o -1 si no cabe (con "ab", n <= 9). */
int er_sigma_hasta(const char *alfabeto, int n, Lenguaje *R);

/* Lee una ER desde un archivo .er: la primera línea que no esté vacía
 * ni empiece con '#'. Retorna 0 si la leyó y -1 si no. */
int er_leer_archivo(const char *ruta, char *er, size_t tam);

/* Lee el archivo de datos línea por línea e imprime cada cadena con
 * "✓ " si pertenece a L(er) o "✗ " si no. Al final imprime el total.
 * Retorna 0, o -1 si no pudo abrir el archivo o la ER tiene un error. */
int er_validar_archivo(const char *er, const char *ruta,
                       int *validas, int *invalidas);

/* ---------- Funciones que DEBES implementar ---------- */

/* C1. R = L(er) ∩ Σ^{<=n}: las cadenas sobre el alfabeto, de largo <= n,
 * que pertenecen a L(er).
 * Retorna 0, o -1 si la ER tiene un error o algo no cabe. */
int er_generar(const char *er, const char *alfabeto, int n, Lenguaje *R);

/* C2. Compara L(er1) y L(er2) en todas las cadenas de Σ^{<=n}.
 * Retorna 1 si coinciden en todas; 0 si hay una cadena en un lenguaje y
 * no en el otro, y escribe en contraejemplo la MÁS CORTA; -1 si alguna
 * ER tiene un error o algo no cabe. */
int er_equivalentes(const char *er1, const char *er2, const char *alfabeto,
                    int n, char *contraejemplo, size_t tam);

#endif
