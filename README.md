# Advent of Code 2026 - PRA

Somos **Jordi Sánchez Canet, Nicolás Estarlich Cuquerella y Hugo García Álvarez** y este es nuestro repositorio para el **Advent of Code 2026** de la asignatura de **Programación (PRA)**.

> **Sobre esta entrega (Entrega 1/2):** Hemos seleccionado **5 problemas** de días distintos (todos con Parte 1 y Parte 2 resueltas y probadas en C++) para cubrir las **5 técnicas obligatorias** de la asignatura: Árboles, Tablas Hash, Programación Dinámica, Grafos y Divide y Vencerás.

---

## 1. Días seleccionados y qué técnica usamos en cada uno

| Día | Archivo | Qué técnica usamos | Bloque de PRA | Quién lo hizo | Estado |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Día 1** | `dia1/dia1.cpp` | Árbol Binario de Búsqueda (`ABB`) hecho por nosotros + inorden | **Árboles** | Jordi | Parte 1 y 2 |
| **Día 3** | `dia3/dia3.cpp` | `unordered_set` con función hash propia para coordenadas 2D | **Tablas Hash** | Nico | Parte 1 y 2 |
| **Día 5** | `dia5/dia5.cpp` | Tabla iterativa de estados (`dp[pasos][estado]`) | **Prog. Dinámica** | Nico | Parte 1 y 2 |
| **Día 6** | `dia6/dia6.cpp` | Reconstrucción de grafo mirando grados y vecinos | **Grafos** | Jordi | Parte 1 y 2 |
| **Día 8** | `dia8/dia8.cpp` | Búsqueda binaria del paso $k$ y recursión hacia atrás | **Divide y Vencerás** | Hugo | Parte 1 y 2 |

---

## 2. Cómo compilar y ejecutar

Como piden las normas del AoC y de la asignatura, **no hemos subido ningún `input.txt`**. Todos los programas leen el fichero que les pases como argumento por terminal (y si no les pasas nada, buscan `input.txt` en la carpeta donde estés).

### Compilar los 5 días de golpe
Desde la raíz del repo:

    make

### Ejecutar cada día

    ./dia1/dia1 ruta/al/input1.txt
    ./dia3/dia3 ruta/al/input3.txt
    ./dia5/dia5 ruta/al/input5.txt
    ./dia6/dia6 ruta/al/input6.txt
    ./dia8/dia8 ruta/al/input8.txt

Para limpiar los ejecutables:

    make clean

---

## 3. Explicación técnica de cada problema

### 1. Árboles — Día 1 (`dia1/dia1.cpp`, Jordi)
* **Qué hicimos y por qué:** Montamos un Árbol Binario de Búsqueda (`ABB`) desde cero con nodos dinámicos y punteros `esq` y `dret` (parecido al de las prácticas de laboratorio). Cada nodo guarda el ID y un contador de veces que aparece, y luego sacamos los elementos ordenados haciendo un recorrido inorden.
* **Eficiencia:** En tiempo es $O(n \log n)$ de media al insertar los $n$ datos (si vinieran ya ordenados de golpe sería $O(n^2)$ en el peor caso) y $O(k)$ para recorrer los $k$ nodos distintos en inorden. En memoria ocupa $O(k)$.
* **Otras ideas que descartamos:** Hacer un array gigante usando el ID como índice para contar directo en $O(1)$, pero si los IDs son números muy altos o vienen muy sueltos desperdiciabas demasiada memoria. También miramos meterlo todo en un `vector` y hacer `sort`, pero con el ABB practicábamos justo el bloque de árboles.
* **Fallos que tuvimos:** Al principio si entraba un ID repetido nos creaba otro nodo igual en vez de sumarle 1 al contador del que ya estaba, y también tuvimos que revisar la función recursiva `esborrar` para no dejarnos memoria sin liberar.

### 2. Tablas Hash — Día 3 (`dia3/dia3.cpp`, Nico)
* **Qué hicimos y por qué:** Guardamos todas las posiciones donde hay un `#` dentro de un `std::unordered_set` usando una función hash propia (`PuntoHash`) que junta fila y columna en un único entero de 64 bits. Así, cuando probamos dos puntos como lado de un posible cuadrado (tanto recto en Parte 1 como girado en Parte 2), podemos comprobar en tiempo constante si existen las otras dos esquinas.
* **Eficiencia:** Temporal $O(m^2)$ siendo $m$ el número de `#` del mapa, porque probamos parejas de puntos y cada búsqueda en la tabla hash va en $O(1)$ de media. En memoria ocupa $O(m)$.
* **Otras ideas que descartamos:** Hacer 4 bucles anidados probando grupos de 4 puntos ($O(m^4)$, tardaba una eternidad con el input real) o guardar los puntos en un `vector` ordenado y buscar con búsqueda binaria ($O(m^2 \log m)$, más lento que la tabla hash).
* **Fallos que tuvimos:** Cada cuadrado nos salía contado 4 veces (una por cada lado), así que al final hubo que dividir entre 4. Además, en la Parte 2 al girar los vectores se nos salían coordenadas negativas fuera del mapa y hubo que controlar bien esos límites.

### 3. Programación Dinámica — Día 5 (`dia5/dia5.cpp`, Nico)
* **Qué hicimos y por qué:** Lo planteamos con programación dinámica *bottom-up* usando una tabla `dp` por pasos y estado alcanzado, guardando el mejor coste para llegar a cada número/estado y avanzando paso a paso.
* **Eficiencia:** En tiempo es $O(P \cdot E \cdot T)$, donde $P$ son los pasos máximos, $E$ los estados posibles y $T$ las transiciones desde cada estado. En espacio es $O(P \cdot E)$.
* **Otras ideas que descartamos:** Hacer una búsqueda recursiva probando todas las opciones sin guardar resultados previos, pero repetía los mismos subproblemas todo el rato y se quedaba colgado en cuanto subían los pasos.
* **Fallos que tuvimos:** Nos salíamos de rango en la tabla cuando una operación daba un estado más grande del límite y tuvimos que ajustar las nuevas transiciones que metía la Parte 2.

### 4. Grafos — Día 6 (`dia6/dia6.cpp`, Jordi)
* **Qué hicimos y por qué:** Representamos las conexiones con listas de adyacencia y reconstruimos el mapa mirando el grado de cada nodo (esquinas de grado 2, bordes de grado 3 e interior de grado 4) para ir encajando los vecinos paso a paso.
* **Eficiencia:** Temporal $O(V + E)$ para construir las adyacencias y recorrer los vecinos; espacial $O(V + E)$.
* **Otras ideas que descartamos:** Usar una matriz de adyacencia de $V \times V$ porque cada nodo tiene como máximo 4 vecinos y gastaba memoria innecesaria.
* **Fallos que tuvimos:** Controlar bien qué nodos ya estaban colocados en el borde para no cerrar la fila antes de tiempo.

### 5. Divide y Vencerás — Día 8 (`dia8/dia8.cpp`, Hugo)
* **Qué hicimos y por qué:** Como la cadena crece de forma cuadrática en cada paso y la Parte 2 te pide mirar una posición alrededor de $10^{14}$, es imposible construir el texto en RAM. Aplicamos Divide y Vencerás: primero hacemos búsqueda binaria para averiguar en qué paso $k$ apareció esa posición, y luego vamos reduciendo el índice recursivamente al paso anterior hasta caer en el caso base de la semilla inicial.
* **Eficiencia:** Temporal $O(\log(\text{índice}))$ por cada carácter que consultamos, y espacial también $O(\log(\text{índice}))$ por la pila de recursión (sin guardar ninguna cadena gigante).
* **Otras ideas que descartamos:** Ir concatenando el `string` paso a paso; para la Parte 1 aún tiraba, pero en la Parte 2 te quedabas sin memoria al instante.
* **Fallos que tuvimos:** Al calcular $k(k-1)/2$ en la búsqueda binaria se desbordaba el `long long`, así que tuvimos que usar `__int128` en esa multiplicación para que no diera números negativos raros.

---

## 4. Reparto del trabajo

* **Jordi:** Hizo `dia1` (ABB) y `dia6` (Grafos), además de probar que todo compilara sin fugas de memoria.
* **Nico:** Hizo `dia3` (Tablas Hash) y `dia5` (Programación Dinámica), además de preparar el `Makefile` y el `.gitignore`.
* **Hugo:** Hizo `dia8` (Divide y Vencerás), revisó los análisis de eficiencia y dejó redactado este `README.md`.
