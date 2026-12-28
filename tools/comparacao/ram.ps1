# ram.ps1 PASTA_SAIDA\replay QUADRO INICIO FIM [MAX] : palavras diferentes na RAM
# (enderecos em hexadecimal, sem o 80; o quadro precisa estar no DUMP de rodar.sh)
param([string]$dir,[int]$quadro,[string]$inicio,[string]$fim,[int]$max=60)
$ErrorActionPreference='Stop'
$n='{0:D6}' -f $quadro
$x=[IO.File]::ReadAllBytes("$dir\c.cap.$n.ram");$y=[IO.File]::ReadAllBytes("$dir\port\$n.ram")
$l=[Convert]::ToInt32($inicio,16);$h=[Convert]::ToInt32($fim,16);$c=0
for($i=$l;$i -lt $h;$i+=4){$p=[BitConverter]::ToUInt32($x,$i);$q=[BitConverter]::ToUInt32($y,$i)
if($p -ne $q){$c++;if($c -le $max){'{0:X8}: recomp {1:X8} port {2:X8}' -f (0x80000000L+$i),$p,$q}}}
"$c palavras diferentes"
