# Informe - Taller 1 de Programación

**Integrantes:**

- Nombre Apellido - usuario de GitHub
- Nombre Apellido - usuario de GitHub

> Respondan cada pregunta con argumentos del curso y pegando la salida de `./taller` en un bloque de código. Bastan unas pocas líneas por pregunta.

---

## P1. λ y ∅ en la concatenación (Parte B)

Ejecuten:

```bash
./taller lenguajes "a,ab" "λ"
./taller lenguajes "a,ab" "∅"
./taller lenguajes "a,ab" "b,λ"
```

a) ¿Qué resultado da L · {λ}? ¿Y L · ∅? ¿Es lo mismo {λ} que ∅? Expliquen con la definición de concatenación de lenguajes.

b) Comparen L1 · L2 con L2 · L1 en el tercer comando. ¿La concatenación de lenguajes es conmutativa?

*Respuesta:*

---

## P2. ¿Qué puede demostrar el comparador? (Parte C)

Usen `./taller equivalentes` con Σ = {a, b} y n = 8, y completen la tabla:

| ER 1 | ER 2 | ¿Coinciden hasta largo 8? | Contraejemplo |
|---|---|---|---|
| `(a\|b)*` | `(a*b*)*` | | |
| `(ab)*a` | `a(ba)*` | | |
| `(a\|b)*b` | `b(a\|b)*` | | |

a) Si el programa responde «Coinciden en todas las cadenas de largo <= 8», ¿quedó **demostrado** que L(α) = L(β)? ¿Por qué?

b) Y si responde con un contraejemplo, ¿quedó demostrado que L(α) ≠ L(β)?

*Respuesta:*

---

## P3. Diseño de las ER de formatos (Parte F)

Para cada formato (`hora` y `muestra`):

1. La ER en **notación del curso** (unión con +, abreviaturas como D para un dígito).
2. Su traducción a **POSIX**, la que quedó en el archivo `.er`.
3. **Dos casos borde** que agregaron al archivo correspondiente de `datos/`, y por qué los eligieron.

*Respuesta:*
