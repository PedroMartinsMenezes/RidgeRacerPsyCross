# Comparação com o RidgeRacerRecomp

Toca os replays do [RidgeRacerRecomp](https://github.com/PedroMartinsMenezes/RidgeRacerRecomp)
nos dois programas, sem janelas, e compara a RAM a cada quadro e a imagem a cada 60.

## Usar

No Git Bash, na raiz do projeto:

```bash
tools/comparacao/preparar.sh PASTA_OU_URL_DO_RECOMP "/c/caminho/Ridge Racer (Japan).cue"
tools/comparacao/rodar.sh                        # todos os replays
tools/comparacao/rodar.sh demo_drive pause_quit  # só alguns
```

- `preparar.sh` clona o Recomp em `build/comparacao/recomp` (o original não muda),
  aplica os patches, copia os `.bin` do disco para lá e compila os dois lados. A
  primeira vez leva uns 5 minutos. Os patches foram testados na versão `62553cf`; para usar
  outra, defina `RECOMP_REV`.
- `rodar.sh` grava tudo em `build/comparacao/saida/<replay>/`; `pior.png` mostra o
  quadro mais distante (Recomp, port e a diferença). `JOBS` define quantos rodam
  juntos (3; todos os replays levam uns 10 minutos) e `IMG`, o intervalo das imagens (60).

Depois de mudar o port, rode `preparar.sh` de novo: ele só recompila o necessário.

## Ler o resultado

```
demo_drive   170 quadros; blocos diferentes: 14 conhecidos, 0 na lista de desenho, 0 OUTROS
```

Um bloco são 256 bytes da RAM. Em `OUTROS`, `8012CD00@1276` quer dizer: bloco
`8012CD00`, diferente pela primeira vez no quadro 1276.

- **Conhecidos:** libgpu, contadores de tempo, bancos de textura, canais de som e
  restos de pilha. Uma diferença nova dentro dessas áreas não aparece no resumo;
  a lista completa está em `port/out.txt`.
- **Lista de desenho:** alguns replays têm diferenças que são só a ordem de dois
  comandos no pacote `DR_ENV`.
- **`wrong_way`:** diverge a partir do quadro 1134, porque o replay lê um memory
  card com 4 saves e o port começa sem nenhum. O Recomp também para antes do fim.

- **`test_mode`:** `80173300@60` e `801E9000@60`, e 125 blocos na lista de desenho,
  desde que o replay força a tela de teste. A imagem é igual; a causa não foi investigada.
- **Imagem do `track1_victory` no quadro 4620 (99%):** troca de tela, que no port
  aparece um quadro depois.

Para ver as palavras diferentes de um quadro:

```bash
DUMP=,100,101, tools/comparacao/rodar.sh demo_drive
powershell -ExecutionPolicy Bypass -File tools/comparacao/ram.ps1 build/comparacao/saida/demo_drive 100 12D950 173100
```

## O que a comparação não cobre

O áudio, a leitura do teclado e do controle (os botões entram direto na memória do
jogo) e o carregamento inicial.

## Arquivos

| Arquivo | Função |
|---|---|
| `captura.h`, `patches/` | O que muda na cópia do Recomp |
| `replay.c` | O lado do port, compilado com `-DRR_COMPARE=ON` |
| `compilar.bat` | Compila um dos lados |
| `imagens.ps1`, `ram.ps1` | Comparam imagens e RAM |
