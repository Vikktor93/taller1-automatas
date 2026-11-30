/*
 * lenguajes.h - Parte B: lenguajes finitos
 *
 * Un lenguaje finito se representa como un conjunto de cadenas: sin
 * repetidos y sin orden. λ se guarda como "".
 *
 * No necesitas conocer cómo está hecho por dentro un Lenguaje: usa las
 * funciones dadas. Para recorrer un lenguaje L:
 *
 *     for (int i = 0; i < lenguaje_tamano(L); i++) {
 *         const char *w = lenguaje_cadena(L, i);
 *         ...
 *     }
 *
 * Las operaciones retornan 0 si todo cabe y -1 si el resultado tendría
 * más de MAX_PALABRAS cadenas o alguna cadena de MAX_LARGO o más símbolos.
 */
#ifndef LENGUAJES_H
#define LENGUAJES_H

#include <stdbool.h>

#define MAX_PALABRAS 1024    /* cadenas por lenguaje             */
#define MAX_LARGO    64      /* bytes por cadena, con el '\0'    */

typedef struct {
    int  n;                                  /* cuántas cadenas hay */
    char palabras[MAX_PALABRAS][MAX_LARGO];  /* las cadenas         */
} Lenguaje;

/* ---------- Funciones DADAS (ya implementadas en lenguajes.c) ---------- */

/* L = ∅ */
void lenguaje_vacio(Lenguaje *L);

/* |L| : cuántas cadenas tiene L. */
int lenguaje_tamano(const Lenguaje *L);

/* La cadena número i de L, con 0 <= i < lenguaje_tamano(L). */
const char *lenguaje_cadena(const Lenguaje *L, int i);

/* ¿w ∈ L? */
bool lenguaje_contiene(const Lenguaje *L, const char *w);

/* Agrega w a L si no estaba. Retorna 0 si quedó en L (nueva o repetida)
 * y -1 si no cabe. */
int lenguaje_agregar(Lenguaje *L, const char *w);

/* Ordena L en orden canónico: primero por longitud, luego alfabético.
 * Ejemplo: {ab, b, λ, a} queda {λ, a, b, ab}. */
void lenguaje_ordenar(Lenguaje *L);

/* Imprime L ordenado, por ejemplo: {λ, a, b, ab}   (∅ se imprime como ∅). */
void lenguaje_imprimir(const Lenguaje *L);

/* Construye L desde un texto separado por comas: "a,ab,λ" -> {λ, a, ab}.
 * El texto "∅" o "" produce el lenguaje vacío. Retorna 0 o -1. */
int lenguaje_desde_texto(Lenguaje *L, const char *texto);

/* ¿L1 = L2 como conjuntos? */
bool lenguaje_iguales(const Lenguaje *L1, const Lenguaje *L2);

/* R = L^n.  L^0 = {λ},  L^n = L^(n-1) · L.   Usa tu lenguaje_concatenacion. */
int lenguaje_potencia(const Lenguaje *L, int n, Lenguaje *R);

/* R = L* truncado: las cadenas de L* con longitud <= k.  Usa tu concatenar. */
int lenguaje_clausura(const Lenguaje *L, int k, Lenguaje *R);

/* ---------- Funciones que DEBES implementar (TODO en lenguajes.c) ---------- */

/* B1. R = L1 ∪ L2 */
int lenguaje_union(const Lenguaje *L1, const Lenguaje *L2, Lenguaje *R);

/* B2. R = L1 · L2 = { xy : x ∈ L1, y ∈ L2 } */
int lenguaje_concatenacion(const Lenguaje *L1, const Lenguaje *L2, Lenguaje *R);

/* B3. R = L^-1 = { w^-1 : w ∈ L } */
int lenguaje_reflejo(const Lenguaje *L, Lenguaje *R);

#endif
