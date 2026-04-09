import math

def fuerza_bruta_aux(energia, fila, col):
    n = len(energia)
    m = len(energia[0])

    # Caso base: última fila
    if fila == n - 1:
        return energia[fila][col], [col]

    mejor_costo = math.inf
    mejor_res = []

    # Explorar los (hasta 3) vecinos de la fila siguiente
    for ady in [-1, 0, 1]:
        next_col = col + ady
        if 0 <= next_col < m:
            costo, res = fuerza_bruta_aux(energia, fila + 1, next_col)
            if costo < mejor_costo:
                mejor_costo = costo
                mejor_res = res

    return energia[fila][col] + mejor_costo, [col] + mejor_res


def encontrar_seam_fuerza_bruta(energia):
    m = len(energia[0])
    mejor_costo = math.inf
    mejor_seam = []

    for c in range(m):
        costo, seam = fuerza_bruta_aux(energia, 0, c)
        if costo < mejor_costo:
            mejor_costo = costo
            mejor_seam = seam

    return mejor_seam
