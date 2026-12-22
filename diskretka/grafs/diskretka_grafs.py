# Считывание (задание) графа
# По матрице смежности
def adjacency_matrix():
    n = int(input())
    g = []
    for i in range(n):
        g.append(list(map(int, input().split())))
    return g
print(adjacency_matrix())

# Список рёбер
def list_of_edges():
    n, m = map(int, input().split()) # n - кол-во вершин, m - кол-во рёбер
    '''Можно считывать только кол-во рёбер, так как кол-во вершин в этой задаче мы нигде не используем'''
    g = []
    for i in range(m):
        u, v = map(int, input().split())
        u, v = u - 1, v - 1
        if u > v:
            u, v = v, u
        g.append((u, v))
    g.sort()
    return g
print(list_of_edges())

# Список рёбер через множества + вычитание 1 сразу при вводе
def list_of_edges_set():
    n, m = map(int, input().split()) # n - кол-во вершин, m - кол-во рёбер
    '''Можно считывать только кол-во рёбер, так как кол-во вершин в этой задаче мы нигде не используем'''
    g = set()
    for i in range(m):
        u, v = map(lambda x: int(x) - 1, input().split())
        if u > v:
            u, v = v, u
        g.add((u, v))
    return g
print(list_of_edges_set())

# Список смежности
def adjacency_list():
    n, m = map(int, input().split())
    g = [[] for _ in range(n)]
    for i in range(m):
        u, v = map(int, input().split())
        g[u-1].append(v - 1)
        g[v-1].append(u - 1)
    return g
print(adjacency_list())
