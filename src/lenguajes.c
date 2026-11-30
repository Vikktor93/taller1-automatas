/*
 * lenguajes.c - Parte B: lenguajes finitos
 *
 * La primera mitad del archivo está DADA: no necesitas modificarla.
 * Completa los TODO del final. Pruebas de esta parte: make probar PARTE=B
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cadenas.h"
#include "lenguajes.h"

/* =====================================================================
 * FUNCIONES DADAS
 * ===================================================================== */

void lenguaje_vacio(Lenguaje *L)
{
    L->n = 0;
}

int lenguaje_tamano(const Lenguaje *L)
{
    return L->n;
}

const char *lenguaje_cadena(const Lenguaje *L, int i)
{
    return L->palabras[i];
}

bool lenguaje_contiene(const Lenguaje *L, const char *w)
{
    for (int i = 0; i < L->n; i++)
        if (strcmp(L->palabras[i], w) == 0)
            return true;
    return false;
}

int lenguaje_agregar(Lenguaje *L, const char *w)
{
    if (lenguaje_contiene(L, w))
        return 0;
    if (L->n >= MAX_PALABRAS || strlen(w) >= MAX_LARGO)
        return -1;
    strcpy(L->palabras[L->n], w);
    L->n++;
    return 0;
}

/* Orden canónico: primero las más cortas; a igual largo, alfabético. */
static int comparar_canonico(const void *a, const void *b)
{
    const char *x = a, *y = b;
    size_t lx = strlen(x), ly = strlen(y);
    if (lx != ly)
        return lx < ly ? -1 : 1;
    return strcmp(x, y);
}

void lenguaje_ordenar(Lenguaje *L)
{
    qsort(L->palabras, (size_t)L->n, MAX_LARGO, comparar_canonico);
}

void lenguaje_imprimir(const Lenguaje *L)
{
    static Lenguaje copia;              /* static: 64 KB fuera del stack */
    copia = *L;
    lenguaje_ordenar(&copia);

    if (copia.n == 0) {
        printf("∅\n");
        return;
    }
    printf("{");
    for (int i = 0; i < copia.n; i++)
        printf("%s%s", i ? ", " : "", copia.palabras[i][0] ? copia.palabras[i] : "λ");
    printf("}\n");
}

int lenguaje_desde_texto(Lenguaje *L, const char *texto)
{
    lenguaje_vacio(L);
    if (strcmp(texto, "") == 0 || strcmp(texto, "∅") == 0)
        return 0;

    char palabra[MAX_LARGO];
    size_t j = 0;
    for (const char *p = texto; ; p++) {
        if (*p == ',' || *p == '\0') {
            palabra[j] = '\0';
            const char *w = strcmp(palabra, "λ") == 0 ? "" : palabra;
            if (lenguaje_agregar(L, w) != 0)
                return -1;
            j = 0;
            if (*p == '\0')
                break;
        } else if (*p != ' ') {
            if (j + 1 >= MAX_LARGO)
                return -1;
            palabra[j++] = *p;
        }
    }
    return 0;
}

bool lenguaje_iguales(const Lenguaje *L1, const Lenguaje *L2)
{
    if (L1->n != L2->n)
        return false;
    for (int i = 0; i < L1->n; i++)
        if (!lenguaje_contiene(L2, L1->palabras[i]))
            return false;
    return true;
}

int lenguaje_potencia(const Lenguaje *L, int n, Lenguaje *R)
{
    static Lenguaje aux;
    lenguaje_vacio(R);
    if (n < 0)
        return -1;
    lenguaje_agregar(R, "");                 /* L^0 = {λ} */
    for (int i = 0; i < n; i++) {
        if (lenguaje_concatenacion(R, L, &aux) != 0)
            return -1;
        *R = aux;
    }
    return 0;
}

int lenguaje_clausura(const Lenguaje *L, int k, Lenguaje *R)
{
    char wx[MAX_LARGO];
    lenguaje_vacio(R);
    lenguaje_agregar(R, "");                 /* λ ∈ L* */
    int antes;
    do {
        antes = R->n;
        for (int i = 0; i < R->n; i++)
            for (int j = 0; j < L->n; j++) {
                if (strlen(R->palabras[i]) + strlen(L->palabras[j]) > (size_t)k)
                    continue;
                if (concatenar(R->palabras[i], L->palabras[j], wx, sizeof wx) != 0)
                    return -1;
                if (lenguaje_agregar(R, wx) != 0)
                    return -1;
            }
    } while (R->n != antes);
    return 0;
}

/* =====================================================================
 * FUNCIONES QUE DEBES IMPLEMENTAR
 *
 * En todas: primero deja R vacío con lenguaje_vacio(R) y luego agrega las
 * cadenas con lenguaje_agregar(R, w), que ya evita los repetidos.
 * Recorre los lenguajes con lenguaje_tamano y lenguaje_cadena (ver
 * lenguajes.h). Si lenguaje_agregar, concatenar o reflejo retornan -1,
 * retorna -1.
 * ===================================================================== */

int lenguaje_union(const Lenguaje *L1, const Lenguaje *L2, Lenguaje *R)
{
    /* TODO B1: R = L1 ∪ L2.
     * Ejemplo: {a, ab} ∪ {b, λ} = {λ, a, b, ab}
     */
    (void)L1; (void)L2;
    lenguaje_vacio(R);
    return -1;
}

int lenguaje_concatenacion(const Lenguaje *L1, const Lenguaje *L2, Lenguaje *R)
{
    /* TODO B2: R = L1 · L2 = { xy : x ∈ L1, y ∈ L2 }.
     * Recorre cada x de L1 y, para cada una, cada y de L2 (dos ciclos).
     * Usa concatenar() de la Parte A con un arreglo char xy[MAX_LARGO].
     *
     * Ejemplo: {a, ab} · {b, λ} = {a, ab, abb}
     * Casos que debes pensar: ¿qué da L · ∅?  ¿y L · {λ}?
     */
    (void)L1; (void)L2;
    lenguaje_vacio(R);
    return -1;
}

int lenguaje_reflejo(const Lenguaje *L, Lenguaje *R)
{
    /* TODO B3: R = { w^-1 : w ∈ L }. Usa reflejo() de la Parte A.
     * Ejemplo: {a, ab, abc}^-1 = {a, ba, cba}
     */
    (void)L;
    lenguaje_vacio(R);
    return -1;
}
