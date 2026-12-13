# LP2-nx — Lost Planet 2 para Nintendo Switch

Port homebrew não oficial de **Lost Planet 2** para Nintendo Switch, a partir da edição de Xbox 360. O ReXGlue recompila
o código PowerPC do jogo para ARM64, e o desenho usa o **reNut**, um renderizador no nível do Direct3D sobre deko3d, na
versão da [renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base).

> [!NOTE]
> **Em produção e testes. Ainda não há release para baixar.** Este repositório tem o código-fonte do trabalho em
> andamento. Testado até aqui no Switch: o capítulo 1 da campanha foi jogado até o fim, sem travamento, no melhor teste.
> As partes seguintes ainda não foram testadas.

[Instalação](#instalação) · [Estado](#estado-do-port) · [Créditos](#créditos-e-referências) · [English overview](#english-overview)

## Créditos e referências

**Como eu trabalho:** na verdade sou mais um Dr. Frankenstein. Pego técnicas e partes de vários ports, encaixo e crio o que ainda falta para cada jogo rodar. Os maiores ganhos vêm de quem cria do zero: **ChanseyIsTheBest** (a base renut_nx, por trás de quase todos os ports novos de 360) e **StevensND** (NFSMW-NX, LM-NX, Gears-NX e anos de mods e patches de 60 fps para Switch). Sem eles, quase nada aqui rodaria tão bem, nem chegaria aqui tão rápido. Obrigado! Este port é feito sobre a renut_nx_ultimate_base do ChanseyIsTheBest, com a camada Horizon do SDK que veio do NFSMW-NX do StevensND.

> **How I work:** honestly, I'm more of a Dr. Frankenstein. I take techniques and pieces from many ports, fit them together, and create whatever is still missing for each game to run. The biggest gains come from people who build things from scratch: **ChanseyIsTheBest** (the renut_nx base behind almost all the new 360 ports) and **StevensND** (NFSMW-NX, LM-NX, Gears-NX, and years of Switch mods and 60 fps patches). Without them, almost nothing here would run as well as it does, or get here so fast. Thank you! This port is built on ChanseyIsTheBest's renut_nx_ultimate_base, with the Horizon SDK layer from StevensND's NFSMW-NX.

### Jogo original

- **Lost Planet 2** foi desenvolvido e publicado pela **Capcom** (2010). O jogo usa o **MT Framework**, motor próprio
  da Capcom.

O jogo, os personagens, a arte, a música, as vozes e o design pertencem à Capcom e às equipes que os criaram. Se você
gosta deste port, apoie as versões oficiais.

### Port e ferramentas

- **ChanseyIsTheBest** pela [renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base), a base
  deste port, e pelo [renut-nx](https://github.com/ChanseyIsTheBest/renut-nx). A base reúne as correções e otimizações
  de vários ports (Banjo, Kameo, Halo 3, Viva Piñata, Ridge Racer 6, Sonic & All-Stars Racing Transformed, Blur,
  Dishonored e outros).
- **masterspike52** pelo [reNut](https://github.com/masterspike52/reNut), o renderizador no nível do Direct3D.
- **StevensND** pelo [nfsmw-nx](https://github.com/StevensND/nfsmw-nx), de onde vem a camada Horizon do SDK usada pela
  base.
- **AdrianCassar** pelo [Xenia Canary Netplay](https://github.com/AdrianCassar/xenia-canary) e pelo servidor de salas
  [Xenia-WebServices](https://github.com/AdrianCassar/Xenia-WebServices), base do código de rede (o mesmo do LP3-nx).
- **3DM** pela tradução chinesa do Lost Planet 2 (3DM 潜龙汉化组, PC V1.1), usada na opção de chinês, e a fonte
  [Noto Sans SC](https://github.com/notofonts/noto-cjk) (SIL Open Font License).
- **Thomas Bernard** pelo [miniupnpc](https://github.com/miniupnp/miniupnp) (licença BSD), usado para abrir as portas no
  roteador por UPnP.
- **Tom Clay e colaboradores do Xenia** pelo [ReXGlue SDK](https://github.com/rexglue/rexglue-sdk), e **hedge-dev** pelo
  [XenosRecomp](https://github.com/hedge-dev/XenosRecomp).
- **devkitPro** pela toolchain do Switch (devkitA64, libnx, deko3d).

Todos os projetos de origem e suas licenças estão em [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Instalação

**Ainda sem release.** Quando houver, a ideia é seguir o mesmo formato do LP3-nx:

| O que | Para quê |
| --- | --- |
| `switch/lp2-nx/lp2-nx.nro`, `lp2.toml`, `lp2_padrao.toml` | O port e a configuração recomendada (o `lp2_padrao.toml` é o que o **RESTORE DEFAULTS** do menu carrega). |
| Arquivos do jogo e caches de shaders | Gerados no PC a partir do seu próprio dump do disco de Xbox 360 (sem title update). Nada do jogo vem no repositório nem virá nas releases. |

**Menu do port:** `+` e `−` juntos. **RESTORE DEFAULTS** volta para o `lp2_padrao.toml`. `L3 + R3` faz uma captura de
diagnóstico.

## Estado do port

| Área | Estado (código em andamento, testes no Switch) |
| --- | --- |
| Progresso | Capítulo 1 da campanha jogado até o fim, sem travamento (melhor teste até aqui). As partes seguintes ainda não foram testadas. |
| Desempenho | Gameplay na neve a 29–30 FPS (GPU 26–30 ms por quadro) no teste em que foi medido. As CGs pesadas ficaram em ~9 FPS. Uma medição em cenas diferentes deu média de 24,5 FPS e ainda não é conclusiva. |
| Shaders | Na primeira vez em cada área há pausas de 1,6 a 3,7 s enquanto os shaders compilam (antes chegavam a 17,9 s). |
| Save | Salvar e o perfil funcionam, também com o código de rede ligado. |
| Som | Funciona (jogo e CGs). |
| Idiomas | Inglês. Chinês simplificado funciona com o arquivo opcional `chinese.dat` (PRESS START e MAIN MENU ficam em inglês). |
| Online | System Link / Live pelo servidor do Xenia Canary Netplay **ainda não funciona** (nenhuma sala é criada nem encontrada); em investigação. |
| Problemas conhecidos | Akrids mortos ficam brancos/prateados. As transições ficam pretas no lugar da animação. Engasgos de compilação de shaders em áreas novas. Limite de memória. |

## Compilar a partir do código

Não é necessário para jogar. Para compilar: Windows com a toolchain da renut_nx_ultimate_base (Python, CMake, Ninja,
LLVM, devkitPro), com a pasta da toolchain portátil na variável de ambiente `LP2_TOOLCHAIN` (veja `tools/lp2_env.bat`),
e um dump próprio do disco (`default.xex` SHA-256
`7f8c9f8cace2eb721b8fe1c2192be77d7db6e9c0197dad03c1420d012a0813c4`, Title ID `434307ED`, versão 0.0.0.2, XDK 2.0.9328,
sem title update). Veja [docs/building.md](docs/building.md) (documentação da base).

## O que há no código

| Pasta | Conteúdo |
| --- | --- |
| `app/` | Camada do app e do jogo: manifesto do codegen, ganchos de Direct3D remapeados para o XDK do Lost Planet 2, ajustes do reNut para o jogo, menu do port, chinês (`app/src/lp2_zh.cpp`) e configuração. |
| `sdk/` | ReXGlue SDK com a camada Horizon (Switch) da base e o código de rede (`sdk/src/kernel/xam/netplay`). |
| `shaders/` | Tradutor de shaders (XenosRecomp) da base. |
| `tools/` | Codegen e passes sobre o código gerado, build, censos de diagnóstico e o ícone do NRO. |
| `dist/switch/` | O que vai para o cartão SD além do NRO (`lp2-nx/lp2_padrao.toml`). |
| `docs/` | Documentação da base e as capturas (`screenshots/`). |

## Capturas no Switch

Capturas tiradas no Switch físico durante os testes, com o contador de FPS do port ligado (canto superior esquerdo). O
jogo está em inglês.

![Menu da campanha](docs/screenshots/lp2-menu.jpg)
![Neve, com os robôs](docs/screenshots/lp2-snow.jpg)
![Entrando num VS](docs/screenshots/lp2-vs.jpg)
![Combate contra Akrids na selva](docs/screenshots/lp2-jungle.jpg)
![Selva, com a tradução em chinês](docs/screenshots/lp2-chinese.jpg)

Vídeos gravados no Switch (com o contador de FPS):

- [Combate contra Akrids na selva](docs/videos/lp2-akrid-fight.mp4)
- [Selva, com a tradução em chinês](docs/videos/lp2-jungle-chinese.mp4)

## Contribuições

Testes, sugestões e pull requests são bem-vindos. [Issues](https://github.com/ramonDias07/LP2-nx/issues)

Se o projeto for útil, deixe uma estrela no GitHub para acompanhar o repositório.

## English overview

**LP2-nx** is an unofficial Nintendo Switch homebrew port of **Lost Planet 2** from Xbox 360, built on
[renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base) (ReXGlue static recompilation and
the reNut Direct3D-level renderer on deko3d).

**Work in progress: there is no release yet.** This repository holds the source of the port as it is being developed and
tested. On the Switch, chapter 1 of the campaign was played to the end with no crash in the best test so far; later parts
are not tested yet.

**Status (Switch tests):** snow gameplay at 29–30 FPS (GPU 26–30 ms per frame) where it was measured; heavy CGs at ~9 FPS;
a run over different scenes averaged 24.5 FPS (not conclusive). First visits to an area pause for 1.6–3.7 s while shaders
compile. Saving and the profile work, also with the online code on. Audio plays (game and CGs). Chinese (Simplified) works
with an optional `chinese.dat` (PRESS START and MAIN MENU stay in English). Online (System Link / Live over Xenia Canary
Netplay's server) **does not work yet**. Known issues: dead Akrids turn white/silver, transitions are black instead of
animated, shader compile stutters in new areas, memory limit.

**Menu:** press `+` and `−` together. RESTORE DEFAULTS reads `lp2_padrao.toml`. `L3 + R3` = diagnostic capture.

**Building:** Windows with the renut_nx_ultimate_base toolchain (set `LP2_TOOLCHAIN` to its portable folder, see
`tools/lp2_env.bat`) and your own disc dump (`default.xex` SHA-256 above, Title ID `434307ED`, no title update). See
[docs/building.md](docs/building.md).

**Original game and legal notice.** *Lost Planet 2* was developed and published by **Capcom** (MT Framework). This is a
non-commercial fan project. It is **not affiliated with or endorsed by** Capcom, Microsoft or Nintendo. This repository
contains no game code or assets: the game files and shaders are generated on your PC from your own disc. Rights holders
with a concern can open an issue, and the material will be reviewed or removed promptly.

## Apoio / Support

Se você curte o projeto e quiser apoiar / If you enjoy my work and want to support me:

[![ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/houndbrramon)

## Aviso legal

Este é um projeto de fãs, não oficial e sem fins lucrativos. **Não tem afiliação, patrocínio nem aprovação** da Capcom,
Microsoft ou Nintendo.

- *Lost Planet* é marca da Capcom.
- *Xbox 360* é marca da Microsoft Corporation e *Nintendo Switch* é marca da Nintendo. Os nomes aparecem aqui só para
  indicar compatibilidade.
- Este repositório **não distribui** o jogo, seus executáveis, arquivos de dados, áudio, vídeo, texturas, shaders, código
  recompilado nem chaves. Para compilar, é preciso um disco original adquirido legalmente e um dump feito pela própria
  pessoa. Não peça nem compartilhe arquivos ou NROs que contenham dados do jogo.
- Titulares de direitos com alguma objeção podem abrir uma [issue](https://github.com/ramonDias07/LP2-nx/issues). O
  material será revisto ou removido prontamente.

## Licenças

O código deste port segue a GPL-3.0, a mesma da renut_nx_ultimate_base. Os componentes de terceiros mantêm suas licenças
(veja [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)). A GPL-3.0 vale apenas para o código deste repositório e não
cobre o jogo original nem os dados extraídos dele. O dump, os executáveis do jogo, a recompilação gerada, os shaders e
caches derivados, os saves e os NROs gerados ficam no computador de quem compila.
