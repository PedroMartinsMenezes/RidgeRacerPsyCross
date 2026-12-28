#!/bin/bash
# rodar.sh [replay...] : captura no Recomp, repete no port e compara (sem janelas)
#   sem argumentos: todos. JOBS=3 em paralelo, IMG=60 (imagem a cada N quadros),
#   DUMP=,10,11, grava a RAM desses quadros nos dois lados (ver ram.ps1)
here=$(cd "$(dirname "$0")" && pwd -W); export W=$(cd "$here/../.." && pwd -W)/build/comparacao
. "$W/config.sh" || { echo "Rode preparar.sh antes."; exit 1; }
export CUE IMG=${IMG:-60} DUMP MOV=$W/recomp/movies
todos="track1_victory boot_attract stage1_lap ending1 wrong_way rival_bump skid_mark_place galaxian_perfect name_entry black_car test_mode track_viewer heli_course4 music_select pause_restart cheat_code pause_quit negcon demo_drive"
[ $# = 0 ] && set -- $todos

um() {
	m=$1; d=$W/saida/$m; mkdir -p "$d/port"; rm -f "$d"/c.cap* "$d"/port/*.bmp "$d"/port/*.ram
	from=0; case $m in boot_attract|galaxian_perfect) from=1195;; esac	# antes disso o jogo carrega, fora de game_main
	(cd "$W/recomp-build" && RR_CAP="$d/c.cap" RR_CAP_FROM=$from RR_CAP_VRAM=$IMG RR_CAP_DUMP=$DUMP \
		PSX_INPUT_REPLAY="$MOV/$m.txt" PSX_UNTHROTTLED=1 PSX_INTERNAL_RESOLUTION=native PSX_REPLAY_EXIT=1 \
		timeout 900 ./RidgeRacer_Recompiled.exe --headless --disc "$W/recomp/disc/Ridge Racer (Japan) - psxrecomp.cue" \
		--memcard-dir "$d" > "$d/recomp.txt" 2>&1) || echo "$m: o Recomp saiu com $?"
	# linhas "mem inicio-fim endereco valor bits"
	mem=$(grep '^mem' "$MOV/$m.txt" | tr -d '\r' | awk '{split($2,f,"-");z=f[2]==""?f[1]:f[2];b=$5==""?32:$5;printf "%s%s-%s:%s:%s:%d",s,f[1],z,$3,$4,b/8;s=","}')
	(cd "$d/port" && RR_REPLAY="$d/c.cap" RR_SHOTS=$IMG RR_DUMP=$DUMP RR_MEM=$mem \
		timeout 600 "$W/port/rr.exe" --headless --frames 1000000 --fast "$CUE" > out.txt 2>&1) || echo "$m: o port saiu com $?"
	grep -a FALHA "$d/port/out.txt"
	# blocos de 256 bytes que diferem, menos as areas conhecidas (LEIAME.md)
	grep -a '^REPLAY fim\|^BLOCO' "$d/port/out.txt" | tr -d '\r' | awk -v m=$m '
		/^REPLAY/ { q = $3; next }
		{ a = $2; t++
		  if (a < "80078700" || (a >= "80079600" && a <= "80079D00") || (a >= "801734E0" && a < "801D34E0") ||
		      (a >= "801E9200" && a <= "801E9F00") || index("8007B100 8007C200 8012D000 8012D900 80150500 80173400 801D3500 801D7600 801D7700 801D9000", a)) next
		  if (a > "8012D900" && a < "80173100") { l++; next }
		  o++; if (o <= 12) s = s " " a "@" $4 }
		END { printf "%-17s %5d quadros; blocos diferentes: %d conhecidos, %d na lista de desenho, %d OUTROS%s\n", m, q, t-l-o, l, o, s }'
}
export -f um
printf '%s\n' "$@" | xargs -P "${JOBS:-3}" -I{} bash -c 'um {}'
echo
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "$here/imagens.ps1" "$(cygpath -w "$W/saida")" "$(IFS=,; echo "$*")"
