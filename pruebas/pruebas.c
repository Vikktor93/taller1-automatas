/*
 * pruebas.c - Pruebas públicas del Taller 1 de Programación
 *
 * NO modifiques este archivo. Úsalo con:
 *   make probar            todas las partes
 *   make probar PARTE=A    solo la Parte A (también B, C o F)
 *
 * Además de estas pruebas públicas, el docente corre pruebas ocultas con
 * otros casos. Pasar las públicas no garantiza pasar las ocultas.
 */
#include <stdio.h>
#include <string.h>

#include "cadenas.h"
#include "lenguajes.h"
#include "expresiones.h"

static int total = 0, fallas = 0;

static void prueba(int ok, const char *desc)
{
    total++;
    if (ok) {
        printf("  [ok]    %s\n", desc);
    } else {
        printf("  [FALLA] %s\n", desc);
        fallas++;
    }
}

/* Compara una cadena producida con la esperada. */
static void prueba_cadena(int r, const char *obtenida, const char *esperada, const char *desc)
{
    int ok = (r == 0 && strcmp(obtenida, esperada) == 0);
    prueba(ok, desc);
    if (!ok)
        printf("          esperado \"%s\" (retorno 0), obtenido \"%s\" (retorno %d)\n",
               esperada, obtenida, r);
}

/* Compara un lenguaje producido con el esperado, escrito como texto. */
static void prueba_lenguaje(int r, const Lenguaje *obtenido, const char *esperado, const char *desc)
{
    static Lenguaje E;
    lenguaje_desde_texto(&E, esperado);
    int ok = (r == 0 && lenguaje_iguales(obtenido, &E));
    prueba(ok, desc);
    if (!ok) {
        printf("          esperado: "); lenguaje_imprimir(&E);
        printf("          obtenido: "); lenguaje_imprimir(obtenido);
        printf("          retorno : %d\n", r);
    }
}

static void parte_a(void)
{
    char buf[64];
    printf("\nParte A - Operaciones sobre cadenas\n");

    prueba(longitud("") == 0 && longitud("ab") == 2, "A1 |λ| = 0");
    prueba(longitud("ACGT") == 4, "A1 |ACGT| = 4");
    prueba(longitud("GATTACAGATTAC") == 13, "A1 |GATTACAGATTAC| = 13");

    prueba_cadena(concatenar("ab", "cd", buf, sizeof buf), buf, "abcd", "A2 ab·cd = abcd");
    prueba_cadena(concatenar("x", "", buf, sizeof buf), buf, "x", "A2 x·λ = x");
    prueba_cadena(concatenar("", "", buf, sizeof buf), buf, "", "A2 λ·λ = λ");
    prueba(concatenar("abc", "def", buf, 6) == -1 && concatenar("a", "b", buf, sizeof buf) == 0,
           "A2 abc·def no cabe en 6 bytes -> -1");
    prueba_cadena(concatenar("abc", "def", buf, 7), buf, "abcdef", "A2 abc·def cabe justo en 7 bytes");

    prueba_cadena(reflejo("abc", buf, sizeof buf), buf, "cba", "A3 abc^-1 = cba");
    prueba_cadena(reflejo("", buf, sizeof buf), buf, "", "A3 λ^-1 = λ");
    prueba(reflejo("abc", buf, 3) == -1 && reflejo("a", buf, sizeof buf) == 0,
           "A3 abc^-1 no cabe en 3 bytes -> -1");

    prueba(es_prefijo("ab", "abc"), "A4 ab es prefijo de abc");
    prueba(es_prefijo("", "abc"), "A4 λ es prefijo de abc");
    prueba(!es_prefijo("bc", "abc") && es_prefijo("a", "abc"), "A4 bc no es prefijo de abc");
    prueba(!es_prefijo("abcd", "abc") && es_prefijo("abc", "abc"), "A4 abcd no es prefijo de abc");

    prueba(es_palindromo("reconocer"), "A5 reconocer es palíndromo");
    prueba(es_palindromo(""), "A5 λ es palíndromo");
    prueba(es_palindromo("a"), "A5 a es palíndromo");
    prueba(!es_palindromo("ab") && es_palindromo("aba"), "A5 ab no es palíndromo");
}

static void parte_b(void)
{
    static Lenguaje L1, L2, R;
    printf("\nParte B - Operaciones sobre lenguajes finitos\n");

    lenguaje_desde_texto(&L1, "a,ab");
    lenguaje_desde_texto(&L2, "b,λ");
    prueba_lenguaje(lenguaje_union(&L1, &L2, &R), &R, "λ,a,b,ab", "B1 {a,ab} ∪ {b,λ}");
    lenguaje_desde_texto(&L2, "∅");
    prueba_lenguaje(lenguaje_union(&L1, &L2, &R), &R, "a,ab", "B1 L ∪ ∅ = L");
    lenguaje_desde_texto(&L2, "a,b");
    prueba_lenguaje(lenguaje_union(&L1, &L2, &R), &R, "a,b,ab", "B1 unión sin repetidos");

    lenguaje_desde_texto(&L2, "b,λ");
    prueba_lenguaje(lenguaje_concatenacion(&L1, &L2, &R), &R, "a,ab,abb", "B2 {a,ab} · {b,λ}");
    prueba_lenguaje(lenguaje_concatenacion(&L2, &L1, &R), &R, "a,ab,ba,bab", "B2 {b,λ} · {a,ab}");
    lenguaje_desde_texto(&L2, "λ");
    prueba_lenguaje(lenguaje_concatenacion(&L1, &L2, &R), &R, "a,ab", "B2 L · {λ} = L");
    lenguaje_desde_texto(&L2, "∅");
    prueba_lenguaje(lenguaje_concatenacion(&L1, &L2, &R), &R, "∅", "B2 L · ∅ = ∅");

    lenguaje_desde_texto(&L1, "a,ab,abc");
    prueba_lenguaje(lenguaje_reflejo(&L1, &R), &R, "a,ba,cba", "B3 {a,ab,abc}^-1");
    lenguaje_desde_texto(&L1, "λ,aba");
    prueba_lenguaje(lenguaje_reflejo(&L1, &R), &R, "λ,aba", "B3 {λ,aba}^-1");
}

static void parte_c(void)
{
    static Lenguaje R;
    char ce[MAX_LARGO];
    int r;
    printf("\nParte C - Expresiones regulares\n");

    prueba_lenguaje(er_generar("(a|b)*a", "ab", 3, &R), &R,
                    "a,aa,ba,aaa,aba,baa,bba", "C1 L((a|b)*a) con largo <= 3");
    prueba_lenguaje(er_generar("a*b", "ab", 3, &R), &R, "b,ab,aab", "C1 L(a*b) con largo <= 3");
    prueba_lenguaje(er_generar("(00)*", "01", 4, &R), &R, "λ,00,0000", "C1 L((00)*) con largo <= 4");
    prueba(er_generar("a(b", "ab", 3, &R) == -1 && er_generar("a", "ab", 1, &R) == 0,
           "C1 ER con error de sintaxis -> -1");

    r = er_equivalentes("(a|b)*", "(a*b*)*", "ab", 6, ce, sizeof ce);
    prueba(r == 1, "C2 (a|b)* y (a*b*)* coinciden hasta largo 6");
    r = er_equivalentes("a*b*", "(ab)*", "ab", 6, ce, sizeof ce);
    prueba(r == 0 && strcmp(ce, "a") == 0, "C2 a*b* y (ab)* difieren; contraejemplo más corto: a");
    if (!(r == 0 && strcmp(ce, "a") == 0))
        printf("          retorno %d, contraejemplo \"%s\"\n", r, ce);
    r = er_equivalentes("(a|b)+", "(a|b)*", "ab", 6, ce, sizeof ce);
    prueba(r == 0 && strcmp(ce, "") == 0, "C2 (a|b)+ y (a|b)* difieren; contraejemplo: λ");
    prueba(er_equivalentes("a(", "a", "ab", 3, ce, sizeof ce) == -1 &&
           er_equivalentes("a", "a", "ab", 2, ce, sizeof ce) == 1, "C2 ER con error -> -1");
}

/* Prueba una ER de formatos/ con los casos de pruebas/casos/ (S/N por línea)
 * o, si casos es NULL, con la lista de casos fijos que se entrega. */
static void probar_formato(const char *nombre, const char *casos_fijos[], int n_fijos)
{
    char ruta_er[128], ruta_casos[128], er[MAX_ER], linea[MAX_LARGO];
    snprintf(ruta_er, sizeof ruta_er, "formatos/%s.er", nombre);
    snprintf(ruta_casos, sizeof ruta_casos, "pruebas/casos/%s.casos", nombre);

    if (er_leer_archivo(ruta_er, er, sizeof er) != 0) {
        prueba(0, ruta_er);
        return;
    }
    int bien = 0, casos = 0;
    FILE *f = NULL;
    if (casos_fijos == NULL && (f = fopen(ruta_casos, "r")) == NULL) {
        prueba(0, ruta_casos);
        return;
    }
    for (int k = 0; ; k++) {
        if (casos_fijos == NULL) {
            if (fgets(linea, sizeof linea, f) == NULL)
                break;
            linea[strcspn(linea, "\r\n")] = '\0';
        } else {
            if (k >= n_fijos)
                break;
            snprintf(linea, sizeof linea, "%s", casos_fijos[k]);
        }
        if (linea[0] != 'S' && linea[0] != 'N')
            continue;
        const char *w = linea + 2;
        int esperado = linea[0] == 'S';
        int r = er_pertenece(er, w);
        casos++;
        if (r == esperado)
            bien++;
        else
            printf("          %s: \"%s\" debería %s\n", nombre, w,
                   esperado ? "ACEPTARSE" : "RECHAZARSE");
    }
    if (f != NULL)
        fclose(f);
    char desc[160];
    snprintf(desc, sizeof desc, "F  %s.er: %d de %d casos", nombre, bien, casos);
    prueba(casos > 0 && bien == casos, desc);
}

static void parte_f(void)
{
    printf("\nParte F - Formatos (formatos/*.er)\n");
    probar_formato("hora", NULL, 0);
    probar_formato("muestra", NULL, 0);
}

int main(int argc, char *argv[])
{
    const char *parte = argc > 1 ? argv[1] : "ABCF";
    if (strchr(parte, 'A')) parte_a();
    if (strchr(parte, 'B')) parte_b();
    if (strchr(parte, 'C')) parte_c();
    if (strchr(parte, 'F')) parte_f();

    printf("\n%s: %d de %d pruebas correctas\n",
           fallas ? "HAY FALLAS" : "TODO OK", total - fallas, total);
    return fallas ? 1 : 0;
}
