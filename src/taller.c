/*
 * taller.c - Programa principal del Taller 1 de Programación
 *
 * Este archivo está DADO: no necesitas modificarlo. Sirve para probar a
 * mano las funciones que implementas en las partes A, B y C.
 *
 *   ./taller cadenas abc                 operaciones sobre una cadena
 *   ./taller prefijo ab abc              ¿x es prefijo de w?
 *   ./taller lenguajes "a,ab" "b,λ"      operaciones sobre dos lenguajes
 *   ./taller generar "(a|b)*a" ab 3      L(ER) hasta largo 3
 *   ./taller equivalentes "a*b*" "(ab)*" ab 6
 *   ./taller validar formatos/hora.er datos/horas.txt
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cadenas.h"
#include "lenguajes.h"
#include "expresiones.h"

#define TAM 256

static const char *mostrar(const char *w)
{
    return w[0] ? w : "λ";
}

static int modo_cadenas(const char *w)
{
    char buf[TAM];
    printf("w          = %s\n", mostrar(w));
    printf("|w|        = %zu\n", longitud(w));
    if (reflejo(w, buf, sizeof buf) == 0)
        printf("w^-1       = %s\n", mostrar(buf));
    else
        printf("w^-1       = (error)\n");
    if (concatenar(w, w, buf, sizeof buf) == 0)
        printf("w·w        = %s\n", mostrar(buf));
    else
        printf("w·w        = (error)\n");
    printf("palíndromo = %s\n", es_palindromo(w) ? "sí" : "no");
    return 0;
}

static int modo_prefijo(const char *x, const char *w)
{
    printf("¿%s es prefijo de %s? %s\n", mostrar(x), mostrar(w),
           es_prefijo(x, w) ? "sí" : "no");
    return 0;
}

static void imprimir_resultado(const char *nombre, int r, const Lenguaje *R)
{
    printf("%s= ", nombre);          /* nombre ya viene con espacios */
    if (r == 0)
        lenguaje_imprimir(R);
    else
        printf("(error)\n");
}

static int modo_lenguajes(const char *t1, const char *t2)
{
    static Lenguaje L1, L2, R;
    if (lenguaje_desde_texto(&L1, t1) != 0 || lenguaje_desde_texto(&L2, t2) != 0) {
        fprintf(stderr, "No se pudo leer algún lenguaje\n");
        return 1;
    }
    printf("L1        = "); lenguaje_imprimir(&L1);
    printf("L2        = "); lenguaje_imprimir(&L2);
    imprimir_resultado("L1 ∪ L2   ",   lenguaje_union(&L1, &L2, &R), &R);
    imprimir_resultado("L1 · L2   ",   lenguaje_concatenacion(&L1, &L2, &R), &R);
    imprimir_resultado("L2 · L1   ",   lenguaje_concatenacion(&L2, &L1, &R), &R);
    imprimir_resultado("L1^-1     ",     lenguaje_reflejo(&L1, &R), &R);
    imprimir_resultado("L1^2      ",      lenguaje_potencia(&L1, 2, &R), &R);
    imprimir_resultado("L1* (<=4) ", lenguaje_clausura(&L1, 4, &R), &R);
    return 0;
}

static int modo_generar(const char *er, const char *alfabeto, int n)
{
    static Lenguaje R;
    if (er_generar(er, alfabeto, n, &R) != 0) {
        fprintf(stderr, "No se pudo generar (¿ER inválida o n muy grande?)\n");
        return 1;
    }
    printf("L(%s) con largo <= %d sobre {%s}:\n", er, n, alfabeto);
    lenguaje_imprimir(&R);
    printf("%d cadenas\n", lenguaje_tamano(&R));
    return 0;
}

static int modo_equivalentes(const char *er1, const char *er2,
                             const char *alfabeto, int n)
{
    char ce[MAX_LARGO];
    int r = er_equivalentes(er1, er2, alfabeto, n, ce, sizeof ce);
    if (r < 0) {
        fprintf(stderr, "No se pudo comparar (¿ER inválida o n muy grande?)\n");
        return 1;
    }
    if (r == 1)
        printf("Coinciden en todas las cadenas de largo <= %d\n", n);
    else
        printf("NO son equivalentes. Contraejemplo: %s\n", mostrar(ce));
    return 0;
}

static int modo_validar(const char *ruta_er, const char *ruta_datos)
{
    char er[MAX_ER];
    if (er_leer_archivo(ruta_er, er, sizeof er) != 0) {
        fprintf(stderr, "No se pudo leer la ER de %s\n", ruta_er);
        return 1;
    }
    printf("ER: %s\n", er);
    int v = 0, i = 0;
    if (er_validar_archivo(er, ruta_datos, &v, &i) != 0) {
        fprintf(stderr, "No se pudo validar %s (¿archivo o ER inválida?)\n", ruta_datos);
        return 1;
    }
    return 0;
}

static void uso(void)
{
    fprintf(stderr,
        "Uso:\n"
        "  ./taller cadenas <w>\n"
        "  ./taller prefijo <x> <w>\n"
        "  ./taller lenguajes \"<L1>\" \"<L2>\"       ej: \"a,ab\" \"b,λ\"\n"
        "  ./taller generar \"<ER>\" <alfabeto> <n>\n"
        "  ./taller equivalentes \"<ER1>\" \"<ER2>\" <alfabeto> <n>\n"
        "  ./taller validar <archivo.er> <datos.txt>\n");
}

int main(int argc, char *argv[])
{
    if (argc == 3 && strcmp(argv[1], "cadenas") == 0)
        return modo_cadenas(argv[2]);
    if (argc == 4 && strcmp(argv[1], "prefijo") == 0)
        return modo_prefijo(argv[2], argv[3]);
    if (argc == 4 && strcmp(argv[1], "lenguajes") == 0)
        return modo_lenguajes(argv[2], argv[3]);
    if (argc == 5 && strcmp(argv[1], "generar") == 0)
        return modo_generar(argv[2], argv[3], atoi(argv[4]));
    if (argc == 6 && strcmp(argv[1], "equivalentes") == 0)
        return modo_equivalentes(argv[2], argv[3], argv[4], atoi(argv[5]));
    if (argc == 4 && strcmp(argv[1], "validar") == 0)
        return modo_validar(argv[2], argv[3]);
    uso();
    return 1;
}
