#!/bin/bash
# preparar.sh RECOMP DISCO.cue : compila os dois lados em build/comparacao/
#   RECOMP: pasta ou URL do RidgeRacerRecomp (e' clonado; o original nao muda)
set -e
[ $# = 2 ] || { sed -n 2,3p "$0"; exit 1; }
here=$(cd "$(dirname "$0")" && pwd -W); root=$(cd "$here/../.." && pwd -W); w=$root/build/comparacao
rev=${RECOMP_REV:-62553cf}	# versao em que os patches foram testados
cue=$(cd "$(dirname "$2")" && pwd -W)/$(basename "$2"); [ -f "$cue" ] || { echo "Nao achei $2"; exit 1; }
mkdir -p "$w"
if [ ! -d "$w/recomp" ]; then
	git clone -q "$1" "$w/recomp.tmp"
	cd "$w/recomp.tmp"
	git checkout -q "$rev"
	git submodule update --init --recursive
	git apply --ignore-whitespace "$here/patches/recomp.patch"
	git -C psxrecomp apply --ignore-whitespace "$here/patches/psxrecomp.patch"
	git -C recomp-ui apply --ignore-whitespace "$here/patches/recomp-ui.patch"
	# sem PGXP: ele acrescenta poligonos que o PS1 descarta
	sed -i 's/^default_enabled = true/default_enabled = false/; s/^default = "true"/default = "false"/' \
		mods/preloaded/packages/psx.enhancement.pgxp/*/manifest.toml
	mkdir -p disc
	cp "$(dirname "$cue")"/*.bin disc/
	cd "$w" && mv recomp.tmp recomp
fi
cp "$here/captura.h" "$w/recomp/src/decomp_host/gen/"
printf 'CUE="%s"\n' "$cue" > "$w/config.sh"
echo "Compilando o port..."
cmd //c "$(cygpath -w "$here/compilar.bat")" port "$(cygpath -w "$w/port")" > "$w/port.log" 2>&1 || { tail -20 "$w/port.log"; exit 1; }
echo "Compilando o Recomp (uns 5 minutos na primeira vez)..."
cmd //c "$(cygpath -w "$here/compilar.bat")" recomp "$(cygpath -w "$w/recomp")" "$(cygpath -w "$w/recomp-build")" > "$w/recomp.log" 2>&1 || { grep -a " error" "$w/recomp.log" | head; exit 1; }
echo "Pronto. Agora: tools/comparacao/rodar.sh"
