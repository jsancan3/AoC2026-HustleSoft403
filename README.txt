Declaración de uso de IA - Advent of Code 2026 (PRA)
Grupo: Jordi Sánchez Canet, Nicolás Estarlich Cuquerella y Hugo García Álvarez

Herramientas usadas:
ChatGPT y Google Gemini.

Para qué las usamos:
En la Entrega 1/2 nos apoyamos demasiado en la IA y no lo explicamos bien en la declaración inicial (además de subir los días 3, 5 y 8, que no encajaban bien). También la usamos antes para dudas puntuales de C++ (por ejemplo, contenedores como unordered_set o priority_queue y lectura de ficheros por argumento). Para esta entrega final hemos quitado esos tres días y dejamos el 1, el 6 y el 7.

En esta versión hemos usado Gemini para:
- Separar los días 1 y 6 en cabeceras dentro de include/ (ABB.h y Grafo.h), manteniendo la idea que ya se dio por buena en la Entrega 1/2.
- Hacer TablaHash.h desde cero (encadenamiento separado y rehashing) para el día 7, sin recurrir a unordered_map.
- Revisar warnings con -Wall -Wextra, comprobar que los destructores liberan la memoria y preparar el Makefile y el .gitignore.
- Redactar en limpio el README.md y este archivo.

Prompts principales que usamos:
- Día 1: cómo montar un ABB propio en C++ que cuente las repeticiones de cada ID para sacar el producto de los 3 más y menos frecuentes.
- Día 6: cómo usar BFS desde las esquinas de grado 2 para encontrar la luz del centro y orientar la luz 2026 con las referencias del enunciado.
- Día 7: cómo resolver SHOVEL sin usar unordered_map, con una tabla hash propia por encadenamiento separado y sin recalcular nodos repetidos.
- Entrega final: reorganizar dia1, dia6 y dia7 usando cabeceras en include/ a partir del feedback de la Entrega 1/2 y la rúbrica, quitar los días descartados y preparar Makefile, .gitignore y README.

Cómo lo revisamos y probamos:
- Compilamos todo en local con make clean && make (-O2 -Wall -Wextra -std=c++17) comprobando que no hubiera errores ni warnings.
- Probamos con los ejemplos de los enunciados:
  Día 1: 186276
  Día 6: centro 6 y luz 7 en 12,22
  Día 7: SHOVEL en 10185,13797
- Ejecutamos también los tres programas con nuestros input.txt de AoC y verificamos que las respuestas coincidieran con las estrellas conseguidas en la web.
- Comprobamos que no quedaran días descartados ni archivos input.txt subidos al repo, que no se usara unordered_map y que tanto ABB como TablaHash liberaran su memoria dinámica al destruir el objeto.
