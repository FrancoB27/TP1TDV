import math

def backtracking_aux(energia, fila, columna, actual, mejor, mejor_suma):
    n = len(energia)
    m = len(energia[0])

    actual.append(columna)
    suma_actual = sum(energia[f][actual[f]] for f in range(len(actual)))

    # Poda por optimalidad
    if suma_actual >= mejor_suma[0]:
        actual.pop()
        return

    if fila == n - 1:
        mejor_suma[0] = suma_actual
        mejor[:] = actual[:]
    else:
        for ady in [-1, 0, 1]:
            siguiente_columna = columna + ady
            if 0 <= siguiente_columna < m:
                backtracking_aux(energia, fila + 1, siguiente_columna, actual, mejor, mejor_suma)

    actual.pop()


def encontrar_seam_backtracking(energia):
    m = len(energia[0])
    mejor = []
    mejor_suma = [math.inf]  # lista para poder modificarlo dentro de la funcion auxiliar

    for c in range(m):
        backtracking_aux(energia, 0, c, [], mejor, mejor_suma)

    return mejor
