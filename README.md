# Advent of Code 2026 - PRA

Jordi Sánchez Canet, Nicolás Estarlich Cuquerella y Hugo García Álvarez.

Tras los comentarios de la Entrega 1/2 hemos quitado los días 3, 5 y 8 y dejamos el **1, 6 y 7**. Las estructuras van en la carpeta `include/` y no usamos `unordered_map`.

## Días entregados

- **Día 1 (Jordi)** - `dia1/dia1.cpp`, `include/ABB.h`
  Partes 1 y 2. Metemos los IDs en un árbol binario de búsqueda propio que guarda cuántas veces sale cada uno (`vegades`) para no crear nodos repetidos. Luego recorremos en inorden y ordenamos por frecuencia para multiplicar los 3 que más y menos salen. Coste medio `O(n log k)` al insertar y `O(k)` en memoria.

- **Día 6 (Nico)** - `dia6/dia6.cpp`, `include/Grafo.h`
  Partes 1 y 2. Lo modelamos como grafo no dirigido con listas de adyacencia (`std::map` solo para pasar los IDs a índices). Buscamos las 4 esquinas (grado 2) y lanzamos BFS para sacar el centro (parte 1) y orientar la luz 2026 (parte 2). Coste `O((V + E) log V)` al cargar y `O(V + E)` en los BFS.

- **Día 7 - Lava Flows (dia7/dia7.cpp, include/TablaHash.h) - Hugo**
  Solo Parte 1 (`SHOVEL`). Siguiendo lo que nos comentasteis en la entrega anterior de implementar la estructura completa y no usar `std::unordered_map`, hemos hecho una tabla hash propia con rehashing (ampliando al siguiente número primo cuando sube el factor de carga) para guardar cada regla por su nombre. Después calculamos `SHOVEL` de forma recursiva marcando los nodos ya resueltos (`resuelto`) para no repetir ramas. La Parte 2 no la hemos incluido porque se nos complicaba demasiado y hemos preferido dejar solo lo que entendemos bien.
  Coste aproximado: O(R) de media al insertar y consultar las R reglas y O(V + E) al resolver `SHOVEL`. Memoria O(R).

## Compilar y ejecutar

No subimos los `input.txt` por las normas del AoC. Si no se pasa ruta por argumento, cada programa busca `input.txt` en la carpeta actual.

Compilar desde la raíz:

    make

Ejecutar:

    ./dia1/dia1 dia1/input.txt
    ./dia6/dia6 dia6/input.txt
    ./dia7/dia7 dia7/input.txt

Limpiar ejecutables:

    make clean

## Uso de IA

Está detallado en `README.txt`.
