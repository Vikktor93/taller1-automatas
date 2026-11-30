/*
 * expresiones.c - Parte C: expresiones regulares
 *
 * La primera mitad está DADA. Completa los TODO del final.
 * Pruebas de esta parte: make probar PARTE=C
 */
#define _POSIX_C_SOURCE 200809L

#include <stdio.h>
#include <string.h>
#include <regex.h>

#include "cadenas.h"
#include "lenguajes.h"
#include "expresiones.h"

/* =====================================================================
 * FUNCIONES DADAS
 * ===================================================================== */

int er_pertenece(const char *er, const char *w)
{
    char anclada[MAX_ER + 8];
    int n = snprintf(anclada, sizeof anclada, "^(%s)$", er);
    if (n < 0 || (size_t)n >= sizeof anclada)
        return -1;

    regex_t re;
    if (regcomp(&re, anclada, REG_EXTENDED | REG_NOSUB) != 0)
        return -1;                       /* la ER tiene un error de sintaxis */
    int r = regexec(&re, w, 0, NULL, 0);
    regfree(&re);
    return r == 0 ? 1 : 0;
}

int er_sigma_hasta(const char *alfabeto, int n, Lenguaje *R)
{
    static Lenguaje sigma;
    lenguaje_vacio(&sigma);
    for (const char *c = alfabeto; *c; c++) {
        char s[2] = { *c, '\0' };
        if (lenguaje_agregar(&sigma, s) != 0)
            return -1;
    }
    if (n < 0 || lenguaje_clausura(&sigma, n, R) != 0)
        return -1;
    lenguaje_ordenar(R);
    return 0;
}

/* Quita el "\n" (o "\r\n") que deja fgets al final de una línea. */
static void quitar_salto(char *s)
{
    size_t n = strlen(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r'))
        s[--n] = '\0';
}

int er_leer_archivo(const char *ruta, char *er, size_t tam)
{
    FILE *f = fopen(ruta, "r");
    if (f == NULL)
        return -1;
    char linea[MAX_ER];
    int r = -1;
    while (fgets(linea, sizeof linea, f) != NULL) {
        quitar_salto(linea);
        if (linea[0] == '\0' || linea[0] == '#')
            continue;
        if (strlen(linea) < tam) {
            strcpy(er, linea);
            r = 0;
        }
        break;
    }
    fclose(f);
    return r;
}

int er_validar_archivo(const char *er, const char *ruta,
                       int *validas, int *invalidas)
{
    *validas = 0;
    *invalidas = 0;
    FILE *f = fopen(ruta, "r");
    if (f == NULL)
        return -1;
    char linea[MAX_LARGO];
    while (fgets(linea, sizeof linea, f) != NULL) {
        quitar_salto(linea);
        if (linea[0] == '\0')
            continue;
        int r = er_pertenece(er, linea);
        if (r < 0) {
            fclose(f);
            return -1;
        }
        printf("%s %s\n", r == 1 ? "✓" : "✗", linea);
        if (r == 1)
            (*validas)++;
        else
            (*invalidas)++;
    }
    fclose(f);
    printf("Total: %d válidas, %d inválidas\n", *validas, *invalidas);
    return 0;
}

/* =====================================================================
 * FUNCIONES QUE DEBES IMPLEMENTAR
 * ===================================================================== */

int er_generar(const char *er, const char *alfabeto, int n, Lenguaje *R)
{
    /* TODO C1: R = L(er) ∩ Σ^{<=n}.
     *
     *   1. Construye Σ^{<=n} con la función dada:
     *          static Lenguaje todas;
     *          er_sigma_hasta(alfabeto, n, &todas)     (si retorna -1, retorna -1)
     *   2. Deja R vacío. Para cada cadena w de todas: si er_pertenece(er, w)
     *      retorna 1, agrégala a R. Si retorna -1, retorna -1.
     *
     * Ejemplo: er_generar("(a|b)*a", "ab", 3, &R)
     *          R = {a, aa, ba, aaa, aba, baa, bba}
     */
    (void)er; (void)alfabeto; (void)n;
    lenguaje_vacio(R);
    return -1;
}

int er_equivalentes(const char *er1, const char *er2, const char *alfabeto,
                    int n, char *contraejemplo, size_t tam)
{
    /* TODO C2: compara L(er1) y L(er2) en todas las cadenas de Σ^{<=n}.
     *
     *   1. Construye Σ^{<=n} igual que en C1. er_sigma_hasta ya la entrega
     *      ordenada de la cadena más corta a la más larga: por eso el primer
     *      contraejemplo que encuentres será el más corto.
     *   2. Para cada w, compara er_pertenece(er1, w) con er_pertenece(er2, w).
     *      - Si alguno retorna -1: retorna -1.
     *      - Si son distintos: copia w en contraejemplo (si cabe en tam bytes)
     *        y retorna 0.
     *   3. Si recorriste todas sin diferencias, retorna 1.
     *
     * Ejemplos con alfabeto "ab" y n = 6:
     *   "(a|b)*"  vs "(a*b*)*"  -> 1
     *   "a*b*"    vs "(ab)*"    -> 0, contraejemplo "a"
     */
    (void)er1; (void)er2; (void)alfabeto; (void)n;
    if (tam > 0)
        contraejemplo[0] = '\0';
    return -1;
}
