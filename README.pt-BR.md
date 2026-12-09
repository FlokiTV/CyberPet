# Cyberpet

**Um pequeno companheiro eletrônico com olhos animados e personalidade própria.**

[English](README.md) · Português (Brasil)

`ATmega32U4` · `Arduino C++` · `OLED SSD1306` · `Toque capacitivo`

## Sobre o projeto

Cyberpet é um pet eletrônico compacto e interativo desenvolvido com uma Pro Micro e um display OLED monocromático. Ele se comunica por meio de olhos expressivos, reage ao toque e muda seu comportamento com o passar do tempo. Um eletrodo capacitivo simples, feito de alumínio e um resistor, substitui os botões físicos.

O firmware roda diretamente no microcontrolador, sem depender de aplicativo ou conexão com a internet. As versões de desenvolvimento e produção compartilham o mesmo código de comportamento e animações.

## Funcionalidades

- 14 expressões de olhos, incluindo felicidade, curiosidade, irritação, tontura e carinho.
- Piscadas naturais, movimentos do olhar, corações animados, espirais e Zzz durante o sono.
- Toque capacitivo com calibração automática, filtragem, histerese e debounce.
- Reconhecimento de toques curtos, repetidos e prolongados.
- Comportamento autônomo baseado no tempo desde a última interação.
- Perfil de desenvolvimento com diagnóstico serial USB e registros CSV.
- Perfil de produção mais leve, sem comandos seriais ou telemetria da aplicação.

## Como o Cyberpet se comporta

| Interação | Reação |
| --- | --- |
| Um toque | Olhos felizes |
| Dois toques consecutivos | Surpresa |
| Três toques consecutivos | Felicidade |
| Quatro a nove toques consecutivos | Irritação |
| Dez ou mais toques consecutivos | Olhos tontos animados |
| Toque único contínuo por 1,2 segundo | Corações animados |
| Toque durante o sono | Despertar gradual seguido de felicidade |

Uma sequência aceita até 1,4 segundo entre pressões, dentro de uma janela de 12 segundos. Irritação e tontura duram aproximadamente 3,2 e 5 segundos após soltar o sensor. O despertar leva cerca de 950 ms, seguido de 1,8 segundo de felicidade.

Quando ninguém interage com ele, o Cyberpet muda gradualmente de comportamento:

| Tempo sem interação | Comportamento em repouso |
| --- | --- |
| 0–30 segundos | Ativo e alegre |
| 30 segundos–2 minutos | Calmo e curioso |
| 2–5 minutos | Entediado |
| 5–10 minutos | Sonolento, com bocejos ocasionais |
| 10 minutos ou mais | Dorme até receber um toque |

## Hardware

| Componente | Especificação |
| --- | --- |
| Microcontrolador | Pro Micro, ATmega32U4, 5 V / 16 MHz |
| Display | SSD1306, 128 × 32 pixels, I²C |
| Resistor do sensor | 1,5 MΩ |
| Eletrodo de toque | Papel-alumínio isolado |
| Alimentação | USB, no protótipo atual |

### Esquema de ligação

| Componente | Pino da Pro Micro |
| --- | --- |
| OLED SDA | D2 |
| OLED SCL / SCK | D3 |
| OLED VCC | Alimentação compatível com o módulo |
| OLED GND | GND |
| Resistor, primeira perna | D4 |
| Resistor, segunda perna | D5 |
| Eletrodo de alumínio | D5 |

```text
D4 ─── [ 1,5 MΩ ] ─── D5
                        │
                        └── Eletrodo de alumínio isolado
```

Confira a alimentação e a compatibilidade dos níveis lógicos I²C do módulo OLED antes da ligação. Desconecte a alimentação antes de alterar a fiação. Mantenha o eletrodo isolado e afastado de componentes expostos; não o ligue ao VCC ou GND. Após ligar, não toque no sensor por aproximadamente três segundos para permitir a calibração.

## Arquitetura do firmware

O Cyberpet usa um núcleo de firmware compartilhado e dois perfis definidos em tempo de compilação. Alterações de comportamento são feitas uma única vez no código comum.

| Funcionalidade | DEV | PROD |
| --- | :---: | :---: |
| Animações autônomas e toque | Sim | Sim |
| Calibração automática | Sim | Sim |
| Comandos seriais e teste de expressões | Sim | Não |
| Telemetria e diagnóstico CSV | Sim | Não |
| Gravação de firmware por USB | Sim | Sim |

O PROD exclui os diagnósticos seriais da aplicação durante a compilação. O núcleo USB/CDC do Arduino permanece disponível, portanto uma porta COM ainda pode aparecer. Autonomia e consumo elétrico ainda não foram medidos.

### Estrutura do projeto

```text
firmware/
  dev/CyberpetDev/           Sketch de desenvolvimento
  prod/CyberpetProd/         Sketch de produção
  shared/CyberpetCore/       Biblioteca Arduino compartilhada
    src/
      Behavior.h             Regras de interação e repouso
      CyberpetFirmware.h    Sensor, animações e loop principal
tools/
  Build-Firmware.ps1         Compilação e gravação opcional
  Monitor-Touch.ps1          Diagnóstico serial DEV
docs/
  ROADMAP.md                 Próximas etapas planejadas
  VALIDATION.md              Validação e checklist
README.md
README.pt-BR.md
```

Binários gerados, logs de diagnóstico, backups históricos e contexto local do agente não são incluídos no controle de versão.

## Como começar

### Requisitos

- Arduino IDE ou Arduino CLI.
- Núcleo Arduino AVR Boards (testado com 1.8.8).
- Adafruit GFX Library, Adafruit SSD1306 e Adafruit BusIO.
- CapacitiveSensor (testada com 0.5.1).
- Windows PowerShell para as ferramentas incluídas.

Use o perfil de placa Arduino Leonardo (`arduino:avr:leonardo`) para a Pro Micro atual de 5 V / 16 MHz.

### Compilação e gravação

Na raiz do repositório, compile um dos perfis pelo PowerShell:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile dev
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile prod
```

O script utiliza o Arduino CLI do PATH ou da instalação local da Arduino IDE. Se necessário, informe o executável com `-Cli`. Os binários são salvos em `build/dev/` e `build/prod/`.

A gravação é explícita. Feche o monitor serial e identifique a porta da placa pelo Arduino CLI ou pela IDE. Substitua COM12 neste exemplo pela porta detectada:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile dev -Upload -Port COM12
```

Use `-Profile prod` para gravar a versão de produção. Sem `-Upload`, o script não altera a placa.

Para compilar pela Arduino IDE, instale a biblioteca local de `firmware/shared/CyberpetCore/` na pasta de bibliotecas do sketchbook e abra o sketch DEV ou PROD correspondente. Recomenda-se o script, que sempre usa o código compartilhado atual do repositório.

### Diagnóstico serial (somente DEV)

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Monitor-Touch.ps1 -Port COM12 -DurationSeconds 240 -Label teste-toque
```

Acrescente `-ForceSleep` para testar o despertar sem esperar dez minutos. Os logs são salvos localmente em `logs/`. A comunicação serial usa 115200 baud. Não abra mais de um monitor serial ao mesmo tempo.

| Comando | Ação |
| --- | --- |
| `?` | Exibir uma amostra de diagnóstico |
| `T` / `q` | Iniciar / encerrar telemetria |
| `t` | Alternar telemetria |
| `r` | Recalibrar o sensor de toque |
| `a` | Retornar ao modo autônomo |
| `s` | Simular sono no modo autônomo |
| `0`–`9`, `A`–`D` | Selecionar expressão no modo manual |

Códigos de expressão: 0 normal, 1 feliz, 2 bravo, 3 sonolento, 4 surpreso, 5 dormindo, 6 corações, 7 tonto, 8 entediado, 9 curioso, A piscadela, B bocejo, C desconfiado, D alegre.

## Estado do projeto

**Versão atual do código: 3.2.1 — protótipo funcional.**

O firmware V3.2 foi testado fisicamente com o sensor capacitivo e o OLED. Ambos os perfis refatorados V3.2.1 compilam sem erros; os testes físicos de regressão dessas versões ainda estão pendentes.

| Uso de memória | DEV | PROD |
| --- | ---: | ---: |
| Flash (28.672 bytes disponíveis) | 27.452 B (95,7%) | 26.364 B (92,0%) |
| SRAM estática (2.560 bytes disponíveis) | 661 B | 647 B |

O OLED também aloca um framebuffer de 512 bytes durante a execução. O PROD economiza 1.088 bytes de Flash em relação ao DEV.

## Roadmap

- [x] Animações OLED e toque capacitivo
- [x] Detecção de sequências de toques e comportamento autônomo
- [x] Separação dos builds de desenvolvimento e produção
- [ ] Carcaça 3D compacta — próxima etapa
- [ ] Otimização adicional de memória e testes automatizados
- [ ] Personalidade e animações avançadas
- [ ] Sensor de movimento
- [ ] Bateria recarregável e gerenciamento de consumo medido
- [ ] Validação definitiva de hardware e produção

Consulte o [roadmap](docs/ROADMAP.md) e as [notas de validação](docs/VALIDATION.md) para mais detalhes.

## Licença

Nenhuma licença foi definida até o momento. A publicação do repositório não concede, por si só, permissão de reutilização ou redistribuição do código.
