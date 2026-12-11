# Advent of Code 2026 - PRA

Somos **Jordi Sánchez Canet, Nicolás Estarlich Cuquerella y Hugo García Álvarez** y este es nuestro repositorio para el **Advent of Code 2026** de la asignatura de **Programación (PRA)**.

> **Sobre esta entrega (Entrega 1/2):** De momento hemos subido los **11 días** que llevamos sacados (todos con Parte 1 y Parte 2 funcionando en C++). Con estos ya cubrimos las **5 técnicas obligatorias** de la asignatura (Árboles, Tablas Hash, Programación Dinámica, Grafos y Divide y Vencerás) más alguna cosa extra que hemos ido usando según pedía cada problema.

---

## 1. Días resueltos y qué hemos usado en cada uno

| Día | Archivo | Qué técnica usamos | Bloque de PRA | Quién lo hizo | Estado |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Día 1** | `dia1/dia1.cpp` | Árbol Binario de Búsqueda (`ABB`) hecho por nosotros + inorden | **Árboles** | Jordi | Parte 1 y 2 |
| **Día 2** | `dia2/dia2.cpp` | Recorrido BFS en ciclo y selección voraz | **Grafos** | Nico / Jordi | Parte 1 y 2 |
| **Día 3** | `dia3/dia3.cpp` | `unordered_set` con función hash propia para coordenadas 2D | **Tablas Hash** | Nico | Parte 1 y 2 |
| **Día 4** | `dia4/dia4.cpp` | Autocorrelación rápida (FFT) y aritmética modular | **Divide y Vencerás** | Hugo | Parte 1 y 2 |
| **Día 5** | `dia5/dia5.cpp` | Tabla iterativa de estados (`dp[pasos][estado]`) | **Prog. Dinámica** | Nico | Parte 1 y 2 |
| **Día 6** | `dia6/dia6.cpp` | Reconstrucción de grafo mirando grados y vecinos | **Grafos** | Jordi | Parte 1 y 2 |
| **Día 7** | `dia7/dia7.cpp` | `Union-Find` con desplazamientos relativos | Estructuras / Grafos | Hugo | Parte 1 y 2 |
| **Día 8** | `dia8/dia8.cpp` | Búsqueda binaria del paso $k$ y recursión hacia atrás | **Divide y Vencerás** | Hugo | Parte 1 y 2 |
| **Día 9** | `dia9/dia9.cpp` | Poda por grados, DFS de puntos de articulación y Backtracking | **Grafos / Backtracking** | Jordi | Parte 1 y 2 |
| **Día 10** | `dia10/dia10.cpp` | BFS multi-origen, algoritmo Húngaro y `A*` con tabla hash | **Grafos / Hash** | Nico | Parte 1 y 2 |
| **Día 11** | `dia11/dia11.cpp` | Simulación directa y retropropagación con fusión de intervalos | Intervalos / Ordenación | Hugo | Parte 1 y 2 |

---

## 2. Cómo compilar y ejecutar

Como piden las normas del AoC y de la asignatura, **no hemos subido ningún `input.txt`**. Todos los programas leen el fichero que les pases como argumento por terminal (y si no les pasas nada, buscan `input.txt` en la carpeta donde estés).

### Compilar todo de golpe
Desde la raíz del repo:
```bash
make
```

### Ejecutar cualquier día
Por ejemplo:
```bash
./dia1/dia1 ruta/al/input1.txt
./dia3/dia3 ruta/al/input3.txt
./dia5/dia5 ruta/al/input5.txt
./dia6/dia6 ruta/al/input6.txt
./dia8/dia8 ruta/al/input8.txt
```

Para borrar los ejecutables generados:
```bash
make clean
```

---

## 3. Explicación de los 5 bloques principales de PRA

### 1. Árboles — Día 1 (`dia1/dia1.cpp`, Jordi)
* **Qué hicimos y por qué:** Montamos un Árbol Binario de Búsqueda (`ABB`) desde cero con nodos dinámicos y punteros `esq` y `dret` (parecido al de las prácticas de laboratorio). Cada nodo guarda el ID y un contador de veces que aparece, y luego sacamos los elementos ordenados haciendo un recorrido inorden.
* **Eficiencia:** En tiempo es $O(n \log n)$ de media al insertar los $n$ datos (si vinieran ya ordenados de golpe sería $O(n^2)$ en el peor caso) y $O(k)$ para recorrer los $k$ nodos distintos en inorden. En memoria ocupa $O(k)$.
* **Otras ideas que descartamos:** Pensamos en hacer un array gigante usando el ID como índice para contar directo en $O(1)$, pero si los IDs son números muy altos o vienen muy sueltos desperdiciabas demasiada memoria. También miramos meterlo todo en un `vector` y hacer `sort`, pero con el ABB practicábamos justo el bloque de árboles.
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

### 4. Grafos — Día 6, Día 9 y Día 10 (`dia6/`, `dia9/`, `dia10/`, Jordi y Nico)
* **Qué hicimos y por qué:** Representamos los mapas y conexiones con listas de adyacencia. En el **Día 6** reconstruimos la cuadrícula mirando el grado de cada nodo (esquinas de grado 2, bordes de grado 3 e interior de grado 4). En el **Día 9** combinamos propagación de nodos forzados con un DFS para detectar puntos de articulación y podar el backtracking si el grafo se partía. En el **Día 10** usamos BFS multi-origen para distancias, algoritmo Húngaro y `A*` sobre el grafo de estados con una tabla hash de visitados.
* **Eficiencia:** Los recorridos BFS y DFS van en $O(V + E)$. En el Día 10 la búsqueda `A*` reduce mucho los estados explorados gracias a la heurística y a consultar visitados en $O(1)$ con `unordered_map`.
* **Otras ideas que descartamos:** Usar matrices de adyacencia de $V \times V$ porque la mayoría de nodos tienen muy pocos vecinos y gastaba memoria innecesaria.
* **Fallos que tuvimos:** En el Día 9 se nos cerraban ciclos pequeños antes de pasar por todos los nodos, y en el Día 10 los robots se pisaban entre sí cuando iban en fila hasta que los ordenamos según la dirección del movimiento.

### 5. Divide y Vencerás — Día 8 (`dia8/dia8.cpp`, Hugo)
* **Qué hicimos y por qué:** Como la cadena crece de forma cuadrática en cada paso y la Parte 2 te pide mirar una posición alrededor de $10^{14}$, es imposible construir el texto en RAM. Aplicamos Divide y Vencerás: primero hacemos búsqueda binaria para averiguar en qué paso $k$ apareció esa posición, y luego vamos reduciendo el índice recursivamente al paso anterior hasta caer en el caso base de la semilla inicial.
* **Eficiencia:** Temporal $O(\log(\text{índice}))$ por cada carácter que consultamos, y espacial también $O(\log(\text{índice}))$ por la pila de recursión (sin guardar ninguna cadena gigante).
* **Otras ideas que descartamos:** Ir concatenando el `string` paso a paso; para la Parte 1 aún tiraba, pero en la Parte 2 te quedabas sin memoria al instante.
* **Fallos que tuvimos:** Al calcular $k(k-1)/2$ en la búsqueda binaria se desbordaba el `long long`, así que tuvimos que usar `__int128` en esa multiplicación para que no diera números negativos raros.

---

## 4. Reparto del trabajo

* **Jordi:** Hizo `dia1` (ABB), `dia6` (Grafos) y `dia9` (Grafos + Backtracking), además de echar una mano con `dia2` y probar que todo compilara sin fugas de memoria.
* **Nico:** Hizo `dia3` (Tablas Hash), `dia5` (Programación Dinámica) y `dia10` (Grafos + `A*`), además de preparar el `Makefile` y el `.gitignore`.
* **Hugo:** Hizo `dia4` (FFT), `dia7` (Union-Find), `dia8` (Divide y Vencerás) y `dia11` (Intervalos), y dejó redactado este `README.md`.
