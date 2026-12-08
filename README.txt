Semana 13 · Grafos I: Representación, DFS y BFS
Universidad Nacional del Altiplano · 2026-II
Curso: SIS210 — Algoritmos y Estructuras de Datos
Estudiante: Delby Midward Chambilla Quispe (Código: 220286)

ARCHIVOS
--------
grafo.h          Implementación C++17 de GrafoLista<W>, bfs() y camino().
test_grafo.cpp   Casos de prueba P1–P5 sobre la red vial del Altiplano.
benchmark.py     Evaluación experimental BFS vs. DFS en Python 3 (E = 3V).
README.txt       Resumen del proyecto, compilación y resultados.

COMPILACIÓN Y EJECUCIÓN
-----------------------
C++17:
  g++ -std=c++17 -O2 -Wall -Wextra -pedantic test_grafo.cpp -o test_grafo
  ./test_grafo

Python 3:
  python benchmark.py

RESULTADOS VERIFICADOS
----------------------
- Pruebas C++17 (P1–P5): TODOS LOS TESTS PASARON [OK].
  * Distancias BFS desde Puno(0): Puno=0, Juliaca=1, Ilave=1, Yunguyo=2, Desag.=2, Lampa=2.
  * Ruta más corta Puno(0) -> Yunguyo(3): Puno(0) -> Ilave(2) -> Yunguyo(3).
  * DFS desde Puno(0): 1 árbol DFS (grafo conexo), back edge (4, 2) -> ciclo 2-3-4-2.

- Benchmark Python 3 (promedio de 5 ejecuciones, m = 3n):
    n     | m      | BFS (ms) | DFS (ms) | Ratio BFS/DFS
    500   |  1 500 |   0.185  |   0.271  |     0.68x
    1 000 |  3 000 |   0.374  |   0.551  |     0.68x
    5 000 | 15 000 |   2.057  |   2.671  |     0.77x
   10 000 | 30 000 |   3.975  |   4.852  |     0.82x

  Ambos escalan linealmente en O(V + E). BFS resultó más rápido en factor
  constante porque marca cada vértice al descubrirlo (una sola entrada en
  la cola), mientras el DFS iterativo puede apilar vecinos repetidos antes
  de marcarlos como visitados.