#!/bin/bash
# Uso: ./rodar_experimentos.sh <A|B> "a1 a2 a3"
TEMA=${1:-A}; ALPHAS=${2:-"0.1 0.3 0.5"}; CSV=resultados.csv
ITER_GRASP=100; ITER_REATIVO=300; BLOCO=30
for inst in instancias/*.txt; do
  ./trabalho "$inst" $TEMA guloso -o $CSV > /dev/null
  for a in $ALPHAS; do
    for i in $(seq 10); do ./trabalho "$inst" $TEMA grasp -a $a -i $ITER_GRASP -o $CSV > /dev/null; done
  done
  A=$(echo $ALPHAS | tr ' ' ',')
  for i in $(seq 10); do ./trabalho "$inst" $TEMA reativo -a $A -i $ITER_REATIVO -b $BLOCO -o $CSV > /dev/null; done
done
echo "Pronto: $CSV"
