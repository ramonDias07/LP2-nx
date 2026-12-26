# LP2-nx — Lost Planet 2 para Nintendo Switch

Port homebrew não oficial de **Lost Planet 2** para Nintendo Switch, a partir da edição de Xbox 360. O ReXGlue recompila
o código PowerPC do jogo para ARM64, e o desenho usa o **reNut**, um renderizador no nível do Direct3D sobre deko3d, na
versão da [renut_nx_ultimate_base](https://github.com/ChanseyIsTheBest/renut_nx_ultimate_base).

> [!NOTE]
> **Versão atual: v1.1.0.** LP2-nx, o port não oficial de **Lost Planet 2** para Nintendo Switch (Xbox 360), já está disponível para download no GitHub: https://github.com/ramonDias07/LP2-nx/releases/tag/v1.1.0. Este repositório contém o código-fonte do port (GPL-3.0). O jogo não vem nas releases — você precisa do seu próprio dump do disco do Xbox 360.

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

Baixe a release v1.1.0 em https://github.com/ramonDias07/LP2-nx/releases/tag/v1.1.0:

| Arquivo | Conteúdo |
| --- | --- |
| `lp2-nx.nro` | Só para atualizar: troque este arquivo em `switch/lp2-nx/`. |
| `lp2-nx-v1.1.0.zip` | `switch/lp2-nx/lp2-nx.nro`, `lp2.toml` (configuração recomendada, log leve de avisos e erros), `lp2_padrao.toml` (usado pelo RESTORE DEFAULTS), `README.txt` |
| `lp2-nx-chinese-v1.0.2.zip` | `switch/lp2-nx/chinese.dat`: texto e fonte em chinês simplificado. Opcional, só para o chinês. |
| `lp2-nx-installer-v1.0.2b.zip` | Instalador Windows (`portsetup.exe`) — necessário para a primeira instalação. |

**Atualizar da v1.0.2:** baixe `lp2-nx.nro` e troque só esse arquivo em `switch/lp2-nx/`. Configurações, saves e shaders continuam como estão. Depois disso, com internet, o jogo procura versão nova ao iniciar e pergunta antes de baixar.

**Nova instalação**

1. Copie a pasta `switch` de `lp2-nx-v1.1.0.zip` para a raiz do cartão SD (e a de `lp2-nx-chinese-v1.0.2.zip`, se quiser chinês).
2. Em um PC Windows 10/11 x64 (~25 GB livres, 8 GB RAM), rode `portsetup.exe` de `lp2-nx-installer-v1.0.2b.zip` com o seu próprio dump do disco do Xbox 360 de Lost Planet 2 (sem title update). Ele gera os arquivos do jogo e os caches de shaders. Os passos estão no `README.txt` do instalador.
3. Copie a pasta `switch` gerada para o SD também, mesclando com a do passo 1.
4. Inicie `lp2-nx.nro` (um forwarder é recomendado).

**Menu do port:** `+` e `−` juntos. **RESTORE DEFAULTS** volta para o `lp2_padrao.toml`.

**Giroscópio (mira):** desligado por padrão. No menu do port, **GYRO AIMING** (OFF / WHILE AIMING / ALWAYS), **GYRO SENSITIVITY** (50% a 500%, padrão 300%), **GYRO INVERT HORIZONTAL** e **GYRO INVERT VERTICAL**. WHILE AIMING só age com a mira do jogo ligada. Só o jogador 1. Ainda não testado dentro de um VS nem em tela dividida.

**Reportando um bug:** defina `log_level = "info"` em `lp2.toml`, reproduza o bug e abra uma [issue](https://github.com/ramonDias07/LP2-nx/issues) com a pasta `switch/lp2-nx/logs`, seu `lp2.toml` e eventuais pastas `crash_reports`/`fatal_reports`. Volte para `"warn"` depois. Inglês ou português estão bem.

### ⚡ Quer mais desempenho? Use o boost automático

Aperte `+` e `−` juntos para abrir o menu do port. Os boosts só ligam quando o jogo pesa e desligam sozinhos.

| Opção | Padrão | Até |
| --- | --- | --- |
| CPU BOOST | 1428 MHz | 1785 MHz |
| GPU BOOST | 614 MHz | 768 MHz |

Valores maiores gastam mais bateria e esquentam mais o console.

## Estado do port

| Área | Estado (testes no Switch, releases v1.0.2 e v1.1.0) |
| --- | --- |
| Progresso | Capítulo 1 da campanha jogado até o fim, sem travamento (melhor teste até aqui). As partes seguintes ainda não foram testadas. |
| Desempenho | Resolução dinâmica ligada (incluída na configuração): portátil entre 540 e 720 linhas, TV entre 540 e 1080 (saída 720p portátil / 1080p na TV). No teste recente, gameplay a ~28–30 FPS no portátil com dinâmica ligada (1% low de 15–24 FPS). |
| Shaders | Na primeira vez em cada área o jogo pausa com o aviso "COMPILING NEW SHADERS" e uma contagem regressiva; visitas seguintes à mesma área não pausam. A compilação também roda em segundo plano durante a partida. |
| Save | Salvar e o perfil funcionam, também com o código de rede ligado. |
| Som | Funciona (jogo e CGs). |
| Idiomas | Inglês. Chinês simplificado funciona com o arquivo opcional `chinese.dat` (PRESS START e MAIN MENU ficam em inglês). |
| Online | **Experimental**, por System Link: na mesma rede ou pela internet com switch-lan-play. Um jogador no PC (Xenia) entrou na sala do Switch e jogou. Partida entre dois Switches ainda não testada. [Guia com imagens (em inglês)](https://github.com/ramonDias07/LP2-nx/blob/main/docs/online/ONLINE-GUIDE.md) |
| Problemas conhecidos | Akrids mortos ficam brancos/prateados. As transições ficam pretas no lugar da animação. Engasgos de compilação de shaders em áreas novas. Limite de memória. |

## Resolução, clocks e boosts

**Resolução dinâmica** (configuração incluída: ligada no portátil e na TV): na TV, a imagem 3D se move entre 540 e 1080 linhas (540/675/810/945/1080) com saída 1080p; no portátil, entre 540 e 720 (540/585/630/675/720) com saída 720p; ela desce um degrau quando a GPU fica acima de 30 ms por quadro em média (no máximo uma mudança a cada 5 s) e sobe um degrau de cada vez após 3 s com folga. Upscaler e SMAA desligados na configuração incluída.

**Clocks:** a base é a do próprio sistema (ou seu perfil sys-clk/HorizonOC); o port não trava os clocks. Se outra ferramenta continuar mudando-os, o boost do port pausa e a respeita. No portátil, OFFICIAL GPU BOOST e BOOST WITH RAM 1600 (os dois ligados por padrão) usam o modo oficial do console, GPU 460 MHz + RAM 1600 MHz; na TV não fazem nada.

**CPU BOOST / GPU BOOST** (menu; CPU 0/1224/1428/1581/1785, GPU 0/614/768; configuração incluída: CPU 1428, GPU 614): só sob carga (núcleo do jogo mais ocupado ≥ 90 % ou GPU ≥ 99 % por 1 s, ou abaixo de ~24 fps), rechecados a cada 3 s, e se desligam sozinhos. Com a resolução dinâmica ligada, o GPU boost espera a resolução já estar no degrau mais baixo, e a resolução não sobe enquanto o boost está ligado.

**LOAD BOOST** (ligado): enquanto o jogo espera pela compilação de shaders, a CPU vai a 1785 MHz (FastLoad do sistema) até os shaders ficarem prontos. Se o console tiver um overclock externo configurado, o sistema pode usar o boost máximo dessa configuração, que pode passar de 1785 MHz.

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

**Current release: v1.1.0.** Available at https://github.com/ramonDias07/LP2-nx/releases/tag/v1.1.0. This repository holds
the port's source code (GPL-3.0). The game itself is not included — you need your own dump of the Xbox 360 disc.

**New in v1.1.0:** automatic update check (asks before downloading), experimental online over System Link ([guide with pictures](https://github.com/ramonDias07/LP2-nx/blob/main/docs/online/ONLINE-GUIDE.md)), the game's own
brightness setting now works, and fewer pauses for shaders. To update from v1.0.2, replace only `lp2-nx.nro` in
`switch/lp2-nx/`. It is the same file that is inside the main zip: it is also published on its own because the
game's automatic update downloads it. For a new install, get the zip instead.

**What's in the port:** PGO + LTO build; shader compilation notice with a countdown on the first visit to each area
(later visits do not pause); dynamic resolution — handheld 540–720, docked 540–1080 (720p handheld / 1080p docked output);
optional Simplified Chinese (3DM V1.1 translation plus Noto Sans SC font); port menu (`+` and `−` together) with resolution,
frame rate cap, MSAA, motion blur, language, controls and clock settings; achievements/names.toml (PortZone).

**Status (Switch tests):** chapter 1 of the campaign was played to the end with no crash in the best test so far; later parts
are not tested yet. Handheld gameplay at ~28–30 FPS with dynamic resolution on (1% low 15–24 FPS). Saving and the profile
work, also with the online code on. Audio plays (game and CGs). Chinese (Simplified) works with an optional `chinese.dat`
(PRESS START and MAIN MENU stay in English). Online over System Link is **experimental**: an Xenia player
joined and played in a room on the Switch, and rooms are found over the internet with switch-lan-play. A full match between
two Switches is not tested yet. Known issues: dead Akrids turn white/silver, transitions are black instead
of animated, shader compile stutters in new areas, memory limit.

### ⚡ Want more performance? Use the auto boost

Press `+` and `−` together to open the port menu. The boosts only turn on when the game is heavy, then turn off by themselves.

| Option | Default | Up to |
| --- | --- | --- |
| CPU BOOST | 1428 MHz | 1785 MHz |
| GPU BOOST | 614 MHz | 768 MHz |

Higher values use more battery and make the console warmer.

**Menu:** press `+` and `−` together. RESTORE DEFAULTS reads `lp2_padrao.toml`.

**LOAD BOOST** (on): while the game waits for shader compilation, the CPU goes to 1785 MHz (system FastLoad) until the shaders are ready. If your console has an external overclock set up, the system may use that setup's own maximum boost clock instead, which can be higher than 1785 MHz.

**Gyro aiming:** off by default. In the port menu: **GYRO AIMING** (OFF / WHILE AIMING / ALWAYS), **GYRO SENSITIVITY** (50% to 500%, default 300%), **GYRO INVERT HORIZONTAL** and **GYRO INVERT VERTICAL**. WHILE AIMING only works with the game's aim zoom on. Player 1 only. Not tested yet inside a VS or in split screen.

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
