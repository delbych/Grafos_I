// grafo.h — Semana 13 SIS210
#pragma once
#include <algorithm>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

enum class Color { BLANCO, GRIS, NEGRO };

template<typename W = int>
class GrafoLista {
    int _n;
    std::vector<std::vector<std::pair<int, W>>> _adj;

public:
    // TODO-1: Constructor que inicializa _n y _adj
    explicit GrafoLista(int n) : _n(n), _adj(n >= 0 ? static_cast<size_t>(n) : 0) {
        if (n < 0) {
            throw std::invalid_argument("El numero de vertices no puede ser negativo");
        }
    }

    // TODO-2: agregar_arista(u, v, w, dirigido)
    // Si !dirigido: agregar (u,v,w) y (v,u,w)
    void agregar_arista(int u, int v, W w = 1, bool dirigido = false) {
        if (u < 0 || u >= _n || v < 0 || v >= _n) {
            throw std::out_of_range("Vertice fuera de rango");
        }
        _adj[u].push_back({v, w});
        if (!dirigido) {
            _adj[v].push_back({u, w});
        }
    }

    int num_vertices() const { return _n; }
    const std::vector<std::pair<int, W>>& vecinos(int u) const { return _adj[u]; }
};

struct ResultadoBFS {
    std::vector<int> dist;
    std::vector<int> padre;
};

// TODO-3: bfs(G, s)
// - Inicializar dist=INF, padre=-1
// - Cola FIFO, dist[s]=0
// - Para cada vecino v no visitado: dist[v]=dist[u]+1, padre[v]=u
template<typename W>
ResultadoBFS bfs(const GrafoLista<W>& G, int s) {
    const int n = G.num_vertices();
    const int INF = std::numeric_limits<int>::max();
    std::vector<int> dist(n, INF);
    std::vector<int> padre(n, -1);

    if (s < 0 || s >= n) {
        throw std::out_of_range("Vertice origen fuera de rango");
    }

    std::queue<int> cola;
    dist[s] = 0;
    cola.push(s);

    while (!cola.empty()) {
        int u = cola.front();
        cola.pop();
        for (const auto& arista : G.vecinos(u)) {
            int v = arista.first;
            if (dist[v] == INF) {
                dist[v] = dist[u] + 1;
                padre[v] = u;
                cola.push(v);
            }
        }
    }
    return {dist, padre};
}

// TODO-4: camino(padre, s, t)
// - Reconstruir recorriendo padre[] desde t hasta s
// - Retornar vector vacío si t no es alcanzable desde s
inline std::vector<int> camino(const std::vector<int>& padre, int s, int t) {
    const int n = static_cast<int>(padre.size());
    if (s < 0 || s >= n || t < 0 || t >= n) {
        return {};
    }
    if (s == t) {
        return {s};
    }
    if (padre[t] == -1) {
        return {};
    }

    std::vector<int> ruta;
    for (int actual = t; actual != -1; actual = padre[actual]) {
        ruta.push_back(actual);
        if (actual == s) {
            break;
        }
    }

    if (ruta.back() != s) {
        return {};
    }
    std::reverse(ruta.begin(), ruta.end());
    return ruta;
}