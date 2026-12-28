# Pendências

Situação em 28/12/2026. O que já funciona e as limitações conhecidas estão no
[README](README.md).

## Continuar em outra máquina

O repositório não leva o disco, os saves nem a pasta de compilação.

1. `git clone --recurse-submodules https://github.com/PedroMartinsMenezes/RidgeRacerPsyCross`
2. `build.bat` (Visual Studio 2022 com C++; baixa SDL2 e OpenAL na primeira vez).
3. Copiar a imagem do disco e criar `disco.txt` com o caminho do `.cue`.
4. Se quiser manter os saves, copiar a pasta `saves\`.
5. No Claude Code, aberto nesta pasta, `/play` abre o jogo.
6. Conferir: `build\rr.exe --selftest` deve terminar com `0 diferencas novas`.

## 1. Investigar

- [ ] **Travamento no meio do jogo.** Houve um relato de "o jogo travou". A única
  falha registrada pelo Windows era ao fechar o programa (OpenAL) e foi corrigida.
  Um congelamento durante o jogo não foi reproduzido. Se acontecer, anotar a tela
  e se o som continuou, e guardar `rr.log` e `Ridge Racer.log` antes de reabrir
  (são sobrescritos). O NVIDIA Overlay se carrega dentro do jogo: testar sem ele.
- [ ] **Sessões longas com som.** Os testes longos foram sem som e com `--fast`.
  Falta jogar por bastante tempo em velocidade normal, com som.

## 2. Som

- [ ] **Comparar o áudio** com o do RidgeRacerRecomp. Nunca foi feito.
- [ ] **Envelope ADSR.** O PsyCross não simula: soltar a nota corta o som na hora
  (`src/spu.c`). A leitura do envelope também é aproximada (0 ou 0x7FFF), e a
  libsnd a usa para escolher o canal livre.

## 3. Testes

- [ ] **Refazer `wrong_way` com o mesmo memory card.** Só valeu até o quadro
  1133: o Recomp tinha 4 saves e o port, nenhum.
- [ ] **Explicar as diferenças de RAM do `test_mode`** a partir do quadro 60 (a imagem
  é igual).
- [ ] **Comparar o carregamento inicial.** `boot_attract` e `galaxian_perfect`
  foram comparados só a partir do VBlank 1195.
- [ ] **Testar a leitura do controle.** Nos replays os botões entram direto na
  memória do jogo.

## 4. Melhorias

- [ ] **neGcon / direção analógica.** O controle sempre se apresenta como digital.
- [ ] **Tirar funções da ponte MIPS.** 49 funções da Psy-Q ainda rodam no
  interpretador (`src/bridge.inc`). Trocar por C uma a uma, conferindo com
  `--selftest`.
- [ ] **PGXP** (vértices e perspectiva mais precisos). Desligado: não é compatível
  com os ponteiros de 24 bits do jogo.

## Comparação com o RidgeRacerRecomp

As ferramentas estão em [tools/comparacao](tools/comparacao/LEIAME.md). Em 28/12/2026
foram comparados 19 replays, quadro a quadro. Fora do trecho final do `wrong_way`,
não apareceu diferença real no andamento do jogo nem na lista de polígonos. Nas
imagens, a mediana de pixels diferentes por replay foi de 0% a 1,6%.

**Para achar estouro de buffer:** compilar o jogo com `/Od /RTC1` e rodar os
replays. Foi assim que se confirmou que o de `replay_save_pc` era o único.
