# benchmark.py — Semana 13 SIS210 (Benchmark BFS vs DFS)
import random
import statistics
import time
from collections import deque


def generar_grafo_aleatorio(n: int, m: int, semilla: int = 210) -> list[list[int]]:
    """Genera grafo no dirigido con n vértices y m aristas aleatorias únicas."""
    rng = random.Random(semilla + n)
    adj = [[] for _ in range(n)]
    aristas = set()
    while len(aristas) < m:
        u = rng.randint(0, n - 1)
        v = rng.randint(0, n - 1)
        if u != v:
            par = (u, v) if u < v else (v, u)
            if par not in aristas:
                aristas.add(par)
                adj[u].append(v)
                adj[v].append(u)
    return adj


def bfs(adj: list[list[int]], s: int) -> list[int]:
    dist = [-1] * len(adj)
    dist[s] = 0
    q = deque([s])
    while q:
        u = q.popleft()
        for v in adj[u]:
            if dist[v] == -1:
                dist[v] = dist[u] + 1
                q.append(v)
    return dist


def dfs(adj: list[list[int]], s: int) -> list[bool]:
    visitado = [False] * len(adj)
    pila = [s]
    while pila:
        u = pila.pop()
        if not visitado[u]:
            visitado[u] = True
            for v in adj[u]:
                if not visitado[v]:
                    pila.append(v)
    return visitado


if __name__ == "__main__":
    REPS = 5
    print(f"{'n':>6} | {'m (3n)':>7} | {'BFS (ms)':>10} | {'DFS (ms)':>10} | {'Ratio BFS/DFS':>13}")
    print("-" * 58)
    for n in [500, 1000, 5000, 10000]:
        m = n * 3  # grafo disperso: E = 3V
        g = generar_grafo_aleatorio(n, m)
        t_bfs, t_dfs = [], []
        for _ in range(REPS):
            t0 = time.perf_counter()
            bfs(g, 0)
            t_bfs.append(time.perf_counter() - t0)

            t0 = time.perf_counter()
            dfs(g, 0)
            t_dfs.append(time.perf_counter() - t0)

        bfs_ms = statistics.mean(t_bfs) * 1e3
        dfs_ms = statistics.mean(t_dfs) * 1e3
        ratio = bfs_ms / dfs_ms if dfs_ms > 0 else 0.0
        print(f"{n:6d} | {m:7d} | {bfs_ms:10.3f} | {dfs_ms:10.3f} | {ratio:12.2f}x")