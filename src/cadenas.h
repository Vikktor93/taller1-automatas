/*
 * cadenas.h - Parte A: operaciones sobre cadenas
 *
 * Convenciones:
 *   - La cadena vacía λ se representa con "" (un arreglo que solo tiene '\0').
 *   - Las funciones que PRODUCEN una cadena no la retornan: la escriben en
 *     dst, un arreglo que declara quien llama, de capacidad tam bytes
 *     (contando el '\0' final). Retornan 0 si el resultado cabe y -1 si no
 *     cabe; en ese caso dejan dst = "".
 *
 *     Ejemplo de uso:
 *         char res[64];
 *         if (concatenar("ab", "cd", res, sizeof res) == 0)
 *             printf("%s\n", res);          // abcd
 */
#ifndef CADENAS_H
#define CADENAS_H

#include <stdbool.h>
#include <stddef.h>

/* A1. |w| : número de símbolos de w. */
size_t longitud(const char *w);

/* A2. dst = x·y */
int concatenar(const char *x, const char *y, char *dst, size_t tam);

/* A3. dst = w^-1 (w al revés). */
int reflejo(const char *w, char *dst, size_t tam);

/* A4. ¿x es prefijo de w?  (λ es prefijo de toda cadena) */
bool es_prefijo(const char *x, const char *w);

/* A5. ¿w = w^-1? */
bool es_palindromo(const char *w);

#endif
