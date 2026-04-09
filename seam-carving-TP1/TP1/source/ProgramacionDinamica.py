import math

def minimo_energia(v):
    return min(v)


def encontrar_seam_PD_aux(energia, fila, columna, M):
    n = len(energia)
    m = len(energia[0])

    if fila == n - 1:
        return M[fila][columna]
    if M[fila][columna] != -1:
        return M[fila][columna]

    vecinos = []
    for ady in [-1, 0, 1]:
        siguiente_columna = columna + ady
        if 0 <= siguiente_columna < m:
            vecinos.append(encontrar_seam_PD_aux(energia, fila + 1, siguiente_columna, M))

    M[fila][columna] = energia[fila][columna] + minimo_energia(vecinos)
    return M[fila][columna]


def reconstruccion_res(energia, M):
    n = len(energia)
    m = len(energia[0])

    # Buscar la columna con menor energia en la fila 0
    indice = min(range(m), key=lambda j: M[0][j])
    res = [indice]

    for i in range(1, n):
        mejor_valor = math.inf
        mejor_columna = -1
        for ady in [-1, 0, 1]:
            siguiente_columna = indice + ady
            if 0 <= siguiente_columna < m and M[i][siguiente_columna] < mejor_valor:
                mejor_valor = M[i][siguiente_columna]
                mejor_columna = siguiente_columna
        indice = mejor_columna
        res.append(indice)

    return res


def encontrar_seam_PD(energia):
    n = len(energia)
    m = len(energia[0])

    # Inicializar memo con -1, excepto la ultima fila que tiene los valores de energia
    M = [[-1] * m for _ in range(n - 1)] + [list(energia[n - 1])]

    for c in range(m):
        encontrar_seam_PD_aux(energia, 0, c, M)

    return reconstruccion_res(energia, M)