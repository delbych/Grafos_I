// test_grafo.cpp — Semana 13 SIS210
#include "grafo.h"
#include <cassert>
#include <iostream>
#include <string>

int main() {
    // Red vial altiplano: 6 ciudades
    GrafoLista<int> G(6);
    G.agregar_arista(0, 1, 44); // Puno-Juliaca
    G.agregar_arista(0, 2, 52); // Puno-Ilave
    G.agregar_arista(1, 5, 35); // Juliaca-Lampa
    G.agregar_arista(2, 3, 58); // Ilave-Yunguyo
    G.agregar_arista(2, 4, 55); // Ilave-Desaguadero
    G.agregar_arista(3, 4, 30); // Yunguyo-Desaguadero

    // P1: verificar vecinos de Puno(0)
    assert(G.vecinos(0).size() == 2); // Puno tiene 2 vecinos
    std::cout << "P1 PASS\n";

    // P2: BFS distancias desde Puno(0)
    auto [dist, padre] = bfs(G, 0);
    assert(dist[0] == 0); // Puno a Puno
    assert(dist[1] == 1); // Puno -> Juliaca
    assert(dist[2] == 1); // Puno -> Ilave
    assert(dist[3] == 2); // Puno -> Ilave -> Yunguyo
    assert(dist[4] == 2); // Puno -> Ilave -> Desaguadero
    assert(dist[5] == 2); // Puno -> Juliaca -> Lampa
    std::cout << "P2 PASS\n";

    // P3: reconstruir camino Puno -> Yunguyo
    auto path = camino(padre, 0, 3);
    assert(path.size() == 3); // 3 vertices: 0->2->3
    assert(path[0] == 0 && path[1] == 2 && path.back() == 3);
    std::cout << "P3 PASS\n";

    // P4: camino a vertice inalcanzable
    GrafoLista<int> G2(3); // 3 vertices sin aristas
    auto [d2, p2] = bfs(G2, 0);
    assert(camino(p2, 0, 2).empty());
    std::cout << "P4 PASS\n";

    // P5: grafo dirigido — solo ida
    GrafoLista<int> GD(3);
    GD.agregar_arista(0, 1, 1, true); // dirigido
    GD.agregar_arista(1, 2, 1, true);
    assert(GD.vecinos(1).size() == 1); // 1->2 pero no 1->0
    std::cout << "P5 PASS\n";

    // Verificacion complementaria de distancias y ruta (Actividad 2)
    const char* nombres[6] = {"Puno", "Juliaca", "Ilave", "Yunguyo", "Desag.", "Lampa"};
    std::cout << "\nDistancias BFS desde Puno(0): ";
    for (int i = 0; i < 6; ++i) {
        std::cout << nombres[i] << "=" << dist[i] << (i < 5 ? ", " : "\n");
    }
    std::cout << "Ruta mas corta Puno(0) -> Yunguyo(3): ";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << nombres[path[i]] << "(" << path[i] << ")"
                  << (i + 1 < path.size() ? " -> " : "\n");
    }

    std::cout << "\nTODOS LOS TESTS PASARON [OK]\n";
    return 0;
}