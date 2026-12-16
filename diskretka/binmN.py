def combination_fast(n, k):
    k = min(k, n - k)
    ans = 1
    for i in range(1, k+1):
        ans *= (n - k + i)
        ans //= i
    return ans

print(combination_fast(4, 0))

def pascal_triangle(n):
    C = [[1] * (i + 1) for i in range(n + 1)]
    for i in range(2, n + 1):
        for j in range(1, i):
            C[i][j] = C[i - 1][j] + C[i - 1][j - 1]
    return C

print(pascal_triangle(4))