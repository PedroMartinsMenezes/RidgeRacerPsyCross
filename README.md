# Ridge Racer (PS1) sobre o PsyCross

Ridge Racer (Japão, SLPS-00001) rodando nativo no Windows. O C do *matching
decomp* é compilado para x86 e usa o
[PsyCross](https://github.com/OpenDriver2/PsyCross) no lugar da Psy-Q: OpenGL
para o vídeo, OpenAL para o SPU e SDL2 para janela e controle.

**O repositório não contém o jogo.** É preciso ter a sua cópia do disco: o
`PSX.EXE`, os gráficos, os sons e as músicas são lidos dela na hora de rodar.

## Requisitos

- Windows 10 ou 11.
- Visual Studio 2022 com "Desenvolvimento para desktop com C++" (traz CMake e Ninja).
- Git e internet na primeira compilação (SDL2 e OpenAL Soft são baixados).
- A imagem do disco em `.cue` + `.bin`, com as 13 faixas (a 1 é de dados, as outras são as músicas).

## Compilar

```bat
git submodule update --init
build.bat
```

O resultado é `build\rr.exe`. Só há suporte a x86 de 32 bits com MSVC: o código
do jogo guarda ponteiros em 32 bits e em endereços fixos do PS1.

## Rodar

Indique o disco de uma destas formas:

- `build\rr.exe "C:\caminho\Ridge Racer (Japan).cue"`
- um arquivo `disco.txt` na raiz do projeto, com o caminho do `.cue` na primeira linha;
- os arquivos do disco na pasta `disco\`.

Nas duas últimas, basta abrir `build\rr.exe`. No Claude Code, o comando `/play` faz isso.

| PS1 | Teclado | Também aceita | Na corrida (TYPE-A) |
|---|---|---|---|
| Direcional | W A S D | Setas | Direção |
| X | K | C | Acelerar |
| Quadrado | J | X | Frear |
| Triângulo | I | Z | Trocar a câmera |
| Círculo | L | V | |
| L1 / R1 | U / O | Shift esquerdo / direito | Reduzir / subir a marcha |
| L2 / R2 | Y / P | Ctrl esquerdo / direito | |
| Start | M | Enter | Pausa |
| Select | N | Espaço | |

O memory card é a pasta `saves\`, criada na pasta atual.

### Opções de teste

| Opção | Efeito |
|---|---|
| `--frames N` | Termina depois de N quadros |
| `--shots N` | Grava um BMP a cada N quadros |
| `--shot-dir PASTA` | Onde gravar as capturas |
| `--vram` | Grava também a VRAM e a RAM em cada captura |
| `--keys LISTA` | Aperta botões por quadro: `560:0800,950-1500:0040` (máscara do PS1) |
| `--fast` | Não espera o relógio |
| `--headless` | Sem janela e sem som, para testes; pede `--frames` |
| `--mute` | Sem som |
| `--selftest` | Compara as funções do PsyCross com as originais do jogo |

## Como funciona

```
decomp/    C do jogo, cópia sem alterações (tools/sync_decomp.sh atualiza)
src/       a camada entre o jogo, o PsyCross e o Windows
patches/   correções aplicadas ao PsyCross durante a compilação
deps/      PsyCross (submódulo, versão fixa)
```

- **Memória** (`memory.c`): a RAM do PS1 é reservada em `0x80000000` e o
  scratchpad em `0x1F800000`. Os dados do jogo ficam nos endereços originais, e
  cada função compilada ganha um desvio no seu endereço, para as tabelas de
  ponteiros funcionarem.
- **Ponte** (`bridge.inc`, `mips.c`): o PsyCross não tem 42 funções que o jogo
  usa, e 7 dão resultado diferente do SDK de 1994. Nesses casos roda o código
  original da Psy-Q, que está no `PSX.EXE`, por um pequeno interpretador MIPS com
  o GTE do PsyCross. O código próprio do jogo é todo nativo.
- **Disco** (`disc.c`): lê a ISO 9660 e toca as faixas de CD.
- **Vídeo e tempo** (`video.c`): VBlank a 59,94 Hz; o jogo decide o ritmo dos quadros.
- **PsyCross** (`patches/psycross.patch`): listas com ponteiros de 24 bits,
  janela de textura (faltava), TILE com o bit de textura crua, o bit "dfe" sem
  virar desenho fora da tela, e menos uso de CPU.
- Alguns arquivos do decomp dependem de detalhes do compilador do PS1. O
  `adapt()` do `CMakeLists.txt` corrige cópias deles em `build\`.

Para trocar uma função da ponte por C, tire a linha dela de `src/bridge.inc` e
defina a função com o mesmo nome em `src/`.

## Limitações

- A ponte ainda interpreta código original (som, parte do GTE). Não é um port
  totalmente livre de MIPS.
- O PsyCross não simula o envelope ADSR do SPU, então alguns sons podem diferir.
- A correção de vértices e de perspectiva do PsyCross (PGXP) está desligada: ela
  não é compatível com os ponteiros de 24 bits do jogo.
- O neGcon não é suportado: o controle sempre se apresenta como digital.

O que falta fazer está em [PENDENCIAS.md](PENDENCIAS.md).

## Licenças

- `decomp/`: licença MIT, ver `decomp/LICENSE.rr-decomp`.
- PsyCross: licença MIT, ver `deps/PsyCross/LICENSE`.
- Ridge Racer é da Namco (hoje Bandai Namco). Este projeto não tem ligação com ela.
