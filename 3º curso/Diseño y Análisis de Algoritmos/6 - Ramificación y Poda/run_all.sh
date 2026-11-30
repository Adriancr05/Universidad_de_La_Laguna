#!/bin/bash

# Ejecutable
EXEC=./BranchAndBound

# Valores de n y K
NS=(15 20 30)
KS=(2 3)

# Valores de z
ZS=(2 3 4 5)

for K in "${KS[@]}"; do
    for N in "${NS[@]}"; do
        for Z in "${ZS[@]}"; do

            INSTANCE="tests/max_div_${N}_${K}.txt"

            echo "=================================================="
            echo "Instancia: max_div_${N}_${K}"
            echo "n=${N}  K=${K}  z=${Z}"
            echo "Comando:"
            echo "${EXEC} ${INSTANCE} ${Z}"
            echo "--------------------------------------------------"

            ${EXEC} ${INSTANCE} ${Z}

            echo ""
        done
    done
done