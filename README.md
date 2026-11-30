# Taller 1 de Autómatas - Cadenas, Lenguajes y Expresiones Regulares  

Autómatas y Lenguajes Formales - Ingeniería Civil en Informática  
Docente: Victor Saldivia Vera  
Universidad de Los Lagos, Sede Chiloé

El enunciado (contexto, partes, evaluación y condiciones) está en el PDF publicado en ULagos Virtual. Este README explica **cómo trabajar**: lean primero el flujo completo y luego sigan los pasos en orden.

## Flujo de ejemplo para trabajar este Taller

| Quién   | Qué hacen |
|---|---|
| Integrante 1 | Crea el repositorio del equipo desde esta plantilla (paso 1) |
| Integrante 1 | Agrega al compañero y al docente como colaboradores, y sube el enlace a ULagos Virtual (paso 2) |
| Integrante 2 | Acepta la invitación (paso 3) |
| Ambos | Clonan el repositorio y compilan (paso 4) |
| Ambos | Trabajan: editar, probar, `commit`, `pull`, `push` (pasos 5 y 6) |
| Ambos | Último `push` y revisión en GitHub (paso 7) |
| - | Cierre: se evalúa el último commit subido antes de esta hora |

---

## Paso 1 - Crear el repositorio del equipo (integrante 1)

1. En esta página, presionar el botón verde **Use this template** y luego **Create a new repository**.
2. Completar:
   - **Owner:** tu usuario.
   - **Repository name:** `taller1-apellido1-apellido2` (los apellidos de ambos, en minúsculas y sin tildes).
   - Visibilidad: **Private**. Es obligatorio: así otros equipos no ven su código.
3. Presionar **Create repository**.

> No hagan *fork* ni clonen esta plantilla directamente: trabajen siempre en el repositorio **del equipo**.

## Paso 2 - Agregar colaboradores (integrante 1)

1. En el repositorio nuevo: **Settings › Collaborators › Add people**.
2. Agregar al **integrante 2** (por su usuario de GitHub) y al **docente**: `Vikktor93`.
3. Copiar el enlace del repositorio (por ejemplo `https://github.com/usuario/taller1-perez-soto`) y subirlo a la tarea del taller en **ULagos Virtual**.

## Paso 3 - Aceptar la invitación (integrante 2)

La invitación llega al correo de GitHub y aparece en https://github.com/notifications. Presionar **Accept invitation**. Hasta aceptarla, `git push` falla con *Permission denied*.

## Paso 4 - Clonar y compilar (ambos)

En la terminal de Ubuntu:

```bash
cd ~
git clone https://github.com/<usuario-integrante-1>/taller1-apellido1-apellido2.git
cd taller1-apellido1-apellido2
code .            # abre la carpeta en VS Code
make              # compila
make probar       # corre las pruebas públicas
```

Al principio **casi todas las pruebas fallan**: es lo esperado, porque las funciones todavía no están hechas. El objetivo es ir dejándolas en `[ok]`.

## Paso 5 - Repartirse el trabajo

Trabajen en **archivos distintos** para no tener conflictos. Una forma es la siguiente:

| Integrante 1 | Integrante 2 |
|---|---|
| Parte A: `src/cadenas.c` | Parte F: `formatos/hora.er` y `formatos/muestra.er` |
| Parte C: `src/expresiones.c` | Parte B: `src/lenguajes.c` (cuando la Parte A esté subida) |
| | Informe: `informe/INFORME.md` |

**Qué modificar:** solo los `TODO` de `src/cadenas.c`, `src/lenguajes.c` y `src/expresiones.c`, la línea `TODO` de los archivos de `formatos/`, los archivos de `datos/` y el informe. No modifiquen `pruebas/`, `src/taller.c`, los `.h` ni las funciones marcadas como DADAS.

## Paso 6 - El ciclo de trabajo

Repitan este ciclo por cada función que terminen:

```bash
# 1. editar el archivo en VS Code y guardar
# 2. compilar y probar SOLO la parte en que trabajan
make probar PARTE=A

# 3. guardar el avance en git y subirlo
git add src/cadenas.c
git commit -m "Parte A: longitud y concatenar"
git pull          # trae lo que subió el compañero (SIEMPRE antes de push)
git push
```

- Si `git pull` abre un editor para un mensaje de *merge*, guárdenlo y ciérrenlo (en nano: `Ctrl + X`).
- Hagan commits **pequeños y frecuentes**: si algo sale mal por ejemplo a las 12:55 hrs, tendrán guardado lo anterior.

## Paso 7 - Antes de las 13:00 hrs

1. Hacer el último `git push`.
2. Abrir el repositorio en GitHub y revisar que el último commit está ahí (y su hora).
3. Revisar la pestaña **Actions**: debe haber cuatro checks (A, B, C y F). En verde, esa parte pasa todas sus pruebas públicas.

Lo que **no** esté en GitHub a las 13:00 hrs no se evalúa, aunque esté en su computador.


## Los comandos de `make`

| Comando | Qué hace |
|---|---|
| `make` | Compila los dos programas: `./taller` y `./pruebas_publicas` |
| `make probar` | Compila y corre **todas** las pruebas públicas |
| `make probar PARTE=A` | Solo una parte: `A`, `B`, `C` o `F` |
| `make estricto` | Compila tratando las advertencias como errores, igual que GitHub. Úsenlo antes del último push |
| `make clean` | Borra los ejecutables |

El `Makefile` compila con `-fsanitize=address,undefined`. Si un programa escribe fuera de un arreglo, se detiene y muestra la línea exacta del error: **lean ese mensaje** antes de buscar el problema a ciegas.

## Las pruebas: públicas y ocultas

| | Pruebas públicas | Pruebas ocultas |
|---|---|---|
| ¿Dónde están? | En `pruebas/pruebas.c` (no lo modifiquen) | Solo las tiene el docente |
| ¿Quién las corre? | Ustedes, con `make probar`, y GitHub en cada `push` (pestaña Actions) | El docente, después de las 13:00, sobre su último commit |
| ¿Qué revisan? | Los ejemplos principales de cada función | **Casos borde**: λ, ∅, n = 0, resultados que caben justo, etc. |
| Puntaje | 40 puntos | 15 puntos |

Pasar todas las públicas **no** garantiza pasar las ocultas. Para prepararse, prueben ustedes mismos casos borde con `./taller` (por ejemplo, `./taller cadenas ""` o `./taller lenguajes "a" "∅"`). Si escriben `make ocultas`, verán un recordatorio: ese comando solo funciona en el computador del docente.

## Probar a mano con `./taller`

```bash
./taller cadenas GATTACA                     # |w|, w^-1, w·w, palíndromo
./taller prefijo AC ACGT                     # ¿x es prefijo de w?
./taller lenguajes "a,ab" "b,λ"              # ∪, ·, reflejo, potencia, clausura
./taller generar "(a|b)*a" ab 3              # L(ER) hasta largo 3
./taller equivalentes "a*b*" "(ab)*" ab 6    # ¿son equivalentes?
./taller validar formatos/muestra.er datos/muestras.txt
```

Los lenguajes se escriben separados por comas; `λ` es la cadena vacía y `∅` el lenguaje vacío. La cadena vacía en la terminal se escribe `""`.

---

## Problemas comunes

| Problema | Solución |
|---|---|
| `git push` dice *Permission denied* o *403* | El integrante 2 no ha aceptado la invitación (paso 3). |
| `git push` dice *rejected ... fetch first* | El compañero subió cambios antes. Hagan `git pull` y luego `git push`. |
| `git pull` dice *CONFLICT* | Ambos editaron el mismo archivo. Abran el archivo en VS Code, elijan qué versión dejar (*Accept Current / Incoming*), guarden y hagan `git add`, `git commit` y `git push`. |
| `make: command not found` o `gcc: not found` | Están en PowerShell y no en Ubuntu. Abran la terminal de Ubuntu (WSL). |
| La prueba dice `[FALLA]` y muestra *esperado* y *obtenido* | Comparen los dos: es la pista de qué está mal. |
| `ERROR: AddressSanitizer` | Escribieron fuera de un arreglo o falta el `'\0'`. El mensaje indica el archivo y la línea. |
| En GitHub el check está en rojo pero en su computador pasa | Corran `make estricto`: en GitHub las advertencias cuentan como error. |

## Estructura del Taller

```
.
├── README.md
├── Makefile
├── src/
│   ├── cadenas.h / cadenas.c          Parte A: operaciones sobre cadenas
│   ├── lenguajes.h / lenguajes.c      Parte B: lenguajes finitos
│   ├── expresiones.h / expresiones.c  Parte C: expresiones regulares
│   └── taller.c                       programa para probar a mano (dado)
├── formatos/
│   ├── hora.er                        Parte F: ER que diseña el equipo
│   └── muestra.er
├── datos/                             archivos de ejemplo para ./taller validar
├── pruebas/
│   ├── pruebas.c                      pruebas públicas (no modificar)
│   └── casos/                         casos de las pruebas
├── informe/
│   └── INFORME.md                     plantilla del informe
└── .github/workflows/pruebas.yml      pruebas automáticas en GitHub
```

## Material permitido

- Las presentaciones y apuntes del curso.
- El repositorio de las cápsulas: https://github.com/Vikktor93/c-basico-automatas
- El manual de C en la terminal (`man strcmp`, `man 3 printf`).

**No se permite IA generativa** (ChatGPT, Gemini, Claude, GitHub Copilot u otras, incluidas las extensiones del editor). Su uso se evalúa con nota mínima. Si tienen Copilot instalado en VS Code, desactívenlo antes de empezar.

## Límites

- Un lenguaje tiene a lo más **1024 cadenas** de menos de **64 símbolos**.
- Por eso `generar` y `equivalentes` funcionan mientras |Σ^{≤n}| ≤ 1024. Con Σ = {a, b}, eso es n ≤ 9.
