
# ??Подстановки??
def generate(k, n, a, used):
    if k == n:
        for i in range(k):
            if used[i]:
                print(a[i], end = ' ')
        print()
    else:
        used[k] = 0
        generate(k + 1, n, a, used)
        used[k] = 1
        generate(k + 1, n, a, used)

n = int(input())
a = [0] * n
used = [0] * n
for i in range(n):
    a[i] = i + 1
generate(0, n, a, used)

# Перестановки
def generate(k, n, a, used):
    if k == n:
        print(*a)
    else:
        for i in range(n):
            if used[i] == 0:
                a[k] = i + 1
                used[i] = 1
                generate(k + 1, n, a, used)
                used[i] = 0

n = int(input())
a = [i + 1 for i in range(n)]
used = [0] * n
generate(0, n, a, used)

# Размещения без повторений НЕ ДОДЕЛАНО
def generate(t, k, n, a, used):
    if k == t:
        print(*a)
    else:
        for i in range(n):
            if used[i] == 0:
                a[t] = i + 1
                used[i] = 1
                generate(t + 1, k, n, a, used)
                used[i] = 0
k = int(input())
a = [i + 1 for i in range(k)]
used = [0] * n
generate(0, k, n, a, used)