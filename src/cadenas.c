/*
 * cadenas.c - Parte A: operaciones sobre cadenas
 *
 * Regla: en este archivo NO se puede usar <string.h> (strlen, strcpy,
 * strcat...). Recorre las cadenas con índices o punteros, como en las
 * cápsulas 05 y 06.
 *
 * Completa los TODO. Pruebas de esta parte: make probar PARTE=A
 */
#include "cadenas.h"

size_t longitud(const char *w)
{
    /* TODO A1: cuenta los caracteres hasta encontrar '\0'.
     * Ejemplos: longitud("ACGT") = 4, longitud("") = 0
     */
    (void)w;
    return 0;
}

int concatenar(const char *x, const char *y, char *dst, size_t tam)
{
    /* TODO A2: dst = x·y
     * 1. Si |x| + |y| + 1 > tam, deja dst = "" (si tam > 0) y retorna -1.
     *    El +1 es el espacio del '\0'.
     * 2. Copia x, luego y, y termina con '\0'. Retorna 0.
     * Ejemplos: "ab"·"cd" = "abcd",  "x"·"" = "x"
     */
    (void)x; (void)y; (void)dst; (void)tam;
    return -1;
}

int reflejo(const char *w, char *dst, size_t tam)
{
    /* TODO A3: escribe w al revés en dst.
     * Ejemplo: reflejo("abc") = "cba". Revisa la capacidad igual que en A2.
     */
    (void)w; (void)dst; (void)tam;
    return -1;
}

bool es_prefijo(const char *x, const char *w)
{
    /* TODO A4: x es prefijo de w si w empieza con x.
     * Ejemplos: es_prefijo("ab", "abc") = true,  es_prefijo("", "abc") = true,
     *           es_prefijo("abcd", "abc") = false
     */
    (void)x; (void)w;
    return false;
}

bool es_palindromo(const char *w)
{
    /* TODO A5: w es palíndromo si se lee igual en ambos sentidos (w = w^-1).
     * λ y las cadenas de un símbolo son palíndromos.
     * Ejemplos: "reconocer" sí, "abba" sí, "ab" no
     */
    (void)w;
    return false;
}
