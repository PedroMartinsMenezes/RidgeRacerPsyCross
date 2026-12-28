#!/bin/sh
# Copia o decomp/ do RidgeRacerRecomp (sem alteracoes) e gera as tabelas que o
# ligam ao port. Uso (Git Bash): tools/sync_decomp.sh /c/rec/RidgeRacerRecomp
set -e
SRC=${1:?uso: tools/sync_decomp.sh <pasta do RidgeRacerRecomp>}
cd "$(dirname "$0")/.."
rm -f decomp/*.c decomp/*.h
cp "$SRC"/decomp/*.c "$SRC"/decomp/*.h "$SRC"/decomp/LICENSE.rr-decomp decomp/
git -C "$SRC" rev-parse HEAD > decomp/UPSTREAM
mkdir -p src/gen

# funcoes: endereco no PS1 -> funcao em C (para os ponteiros de funcao do jogo)
awk '!/^#/ && NF >= 3 && !s[$2]++ { print "RR_FN(0x" $3 ", " $2 ")" }' \
    "$SRC/tools/matching/functions.txt" > src/gen/functions.inc

# dados: cada D_XXXXXXXX vira um simbolo absoluto no endereco original
{
	echo '; Gerado por tools/sync_decomp.sh -- nao editar.'
	echo '.386'
	echo '.model flat, c'
	grep -ohE '\bD_[0-9A-F]{8}\b' decomp/*.c decomp/*.h | sort -u |
		sed -E 's/^D_([0-9A-F]{8})$/PUBLIC D_\1\nD_\1 EQU 0\1h/'
	echo 'END'
} > src/gen/data_symbols.asm
echo "$(ls decomp/*.c | wc -l) arquivos, $(wc -l < src/gen/functions.inc) funcoes, $(grep -c EQU src/gen/data_symbols.asm) simbolos"
