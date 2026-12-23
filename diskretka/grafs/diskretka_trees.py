# Поиск поддерева точки по заданной точке
def find_set_of_points():
    x = int(input()) #точка, у которой нужно найти поддерево/множество точек в поддереве
    euler = list(map(int, input().split())) # Считываем Эйлеров обход с клавиатуры
    pos_left = euler.find(x)
    pos_right = euler.rfind(x)
    ans = set(euler[pos_left:pos_right]) # Множество точек, которые лежат в поддереве
    return ans
#print(find_set_of_points())

# Первое вхождение/последнее вхождение в дерево
def first_and_last_entry():
    euler = list(map(int, input().split())) # Считываем Эйлеров обход с клавиатуры
    first, last = dict(), dict()
    for i in range(len(euler)):
        first[euler[i]] = first.get(euler[i], i)
        last[euler[i]] = i
    return first, last
#first, last = first_and_last_entry()
#print(first, last)

# Алгоритм Краскаля
def kruskal_algorithm(n, m):
    ans = 0
    p = [i for i in range(n + 1)]
    edges = [tuple(map(int, input().split())) for i in range(m)] # Ввод рёбер. Сначала вершины, потом вес ребра
    edges.sort(key = lambda x: x[2])
    for u, v, w in edges:
        if p[u] != p[v]:
            x = p[u]
            for i in range(1, n + 1):
                if p[i] == x:
                    p[i] = p[v]
            ans += w
    return ans
#n, m = map(int, input().split()) # Ввод числа вершин и числа рёбер
#print(kruskal_algorithm(n, m))





# Рекурсивный обход в глубину
def dfs(g, used, v): # g - граф заданный ***, used - массив меток,
                     # v - вершина из которой обходим
    used[v] = 1
    for u in g[v]:
        if not used[u]:
            dfs(g, used, u)

n = int(input())
used = [0] * n
cnt = 0
for i in range(n):
    if not used[i]:
        cnt += 1
        dfs(g, used, i)

# Проверка, что граф связен
dfs(g, used, 0)
if sum(used) == n:
    print(":-)")
else:
    print(":-(")


# Раскраска графа по цветам из col рекурсивным обходом
def dfs_with_cl(g, used, col, cl, v):
    used[v] = 1
    col[v] = cl
    for u in g[v]:
        if not used[u]:
            dfs_with_cl(g, used, col, cl, u)

n = int(input()) # Количество вершин графа
used = [0] * n
col = [0] * n
cnt = 0
for i in range(n):
    if not used[i]:
        cnt += 1
        dfs_with_cl(g, used, col, cnt, i)

q = int(input()) # Считывается по приколу, оно нам нигде не пригодится
for u, v in map(int, input().split()): 
    if col[u] == col[v]:
        print(":-)")
    else:
        print(":-(")
