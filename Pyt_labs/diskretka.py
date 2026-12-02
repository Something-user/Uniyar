#Нахождение обратной перестановки
def reverse_permutation():
    n = int(input("введите число элементов перестановки: "))
    p = [0] * (n + 1)
    cnt = 1
    for x in map(int, input("Введите изначальную перестановку: ").split()):
        p[x] = cnt
        cnt += 1
    return p[1:]
#print(reverse_permutation())

# Построение таблицы инверсий по перестаовке
def tabl_of_inversion():
    p = list(map(int, input("Введите перестановку: ").split()))
    n = len(p)
    T = [0] * (n + 1)
    for i in range(1, n):
        for j in range(i):
            if p[j] > p[i]:
                T[p[i]] += 1
    return T[1:]
#print(tabl_of_inversion())

#Востановление перестановки по таблице инверсий
def permutations_back():
    T = [0] + list(map(int, input("Введите таблицу инверсий: ").split()))
    n = len(T) - 1
    p = [0] * (n + 1)
    for i in range(1, n + 1):
        cnt = 0
        for j in range(1, n + 1):
            if p[j] == 0:
                cnt += 1
            if cnt == T[i] + 1:
                p[j] = i
                break
    return p[1:]
#print(permutations_back())
