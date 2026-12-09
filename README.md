# Cyberpet — V3.2.1
Separação de perfis de compilação sobre a V3.2 aprovada pelo usuário. Nenhuma nova expressão, sensor ou regra de comportamento nesta rodada.

## Perfis
- DEV: porta serial 115200, comandos de teste, telemetria CSV e calibração de bancada.
- PROD: exclui na compilação a inicialização serial da aplicação, leitura de comandos, telemetria e variáveis exclusivas de diagnóstico. Comportamento automático sempre ativo.
- Ambos compartilham sensor, animações e regras em firmware/shared/CyberpetCore/src. Não editar cópias de lógica nos sketches.
- O core Arduino Leonardo mantém USB/CDC e bootloader; a porta COM ainda pode aparecer em PROD, mas o firmware não envia diagnósticos nem aceita comandos. USB continua disponível para futuras gravações. Economia energética não foi medida.

## Estrutura
- firmware/dev/CyberpetDev/CyberpetDev.ino: entrada DEV.
- firmware/prod/CyberpetProd/CyberpetProd.ino: entrada PROD.
- firmware/shared/CyberpetCore/src/CyberpetFirmware.h: implementação comum.
- firmware/shared/CyberpetCore/src/Behavior.h: tempos e gestos.
- tools/Build-Firmware.ps1: compilação e upload opcional.
- tools/Monitor-Touch.ps1: diagnóstico exclusivo DEV.
- build/dev e build/prod: binários separados.
- versions/V3.2-original/CyberPet: referência histórica integral, disponível apenas no workspace local.
- CyberPet: sketch legado local, não utilizar para novos builds.
- docs/ROADMAP.md: próximos passos apenas planejados.
- docs/VALIDATION.md: resultados de compilação e checklist.
- logs: capturas anteriores, exclusivamente locais.

## Hardware atual
Pro Micro ATmega32U4 5 V/16 MHz (Arduino Leonardo), OLED SSD1306 128x32, SDA D2, SCK D3, VCC/GND conforme módulo validado. Resistor 1,5 MΩ entre D4 e D5; alumínio isolado em D5. Não ligar eletrodo em VCC/GND. Não tocar nos primeiros 3 segundos após ligar. Bateria e vibração ainda não implementadas.

## Compilar no Windows
Na raiz do projeto, usando PowerShell:
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile dev
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Build-Firmware.ps1 -Profile prod
```
Para gravar, fechar o monitor e acrescentar -Upload -Port COM12 (confirmar porta atual com arduino-cli board list). Sem -Upload, nenhuma placa é alterada. O script usa Arduino CLI do PATH ou da IDE; permite -Cli para caminho alternativo.
Na Arduino IDE, instalar a biblioteca local firmware/shared/CyberpetCore no diretório de bibliotecas do sketchbook (ou adicionar por ZIP), abrir o sketch escolhido e selecionar Leonardo. Preferir o script para sempre compilar contra a fonte compartilhada atual.
Dependências: Arduino AVR Boards 1.8.8, Adafruit GFX, SSD1306, BusIO, CapacitiveSensor 0.5.1; já instaladas nesta máquina.

## Monitor (somente DEV)
```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\tools\Monitor-Touch.ps1 -Port COM12 -DurationSeconds 240 -Label teste
```
Acrescentar -ForceSleep para simular sono em modo automático. CSV em logs. Não abrir dois monitores simultaneamente. Comandos: ? amostra, T inicia telemetria, q para, t alterna, r recalibra, a modo automático, s sono de teste automático. 0–9 e A–D forçam expressões (modo manual): normal, feliz, bravo, sonolento, surpresa, sono, coração, tontura, tédio, curioso, piscadela, bocejo, desconfiado, alegria, respectivamente.

## Comportamento preservado
Idle 0–30s ativo; 30–120s curioso; 2–5min entediado; 5–10min sonolento; 10min+ dormindo. 1 toque feliz, 2 surpresa, 3 feliz, 4–9 irritado, 10+ tonto. Intervalo máximo entre pressões 1,4s, janela 12s. Carinho contínuo 1,2s em sequência de um toque. Despertar 950ms seguido de 1,8s feliz; irritação 3,2s e tontura 5s após soltar. Calibração e debounce 18/25ms preservados. Sem mudanças nos parâmetros do sensor.

## Controle de versão
O Git inclui somente fontes, scripts de ferramentas e documentação técnica. Contexto do agente, logs, relatórios gerados, binários de build, backups históricos e configurações privadas ficam locais e ignorados. Os arquivos em docs/ são documentação técnica compartilhada, não relatórios brutos. A branch inicial é main; o remote será configurado quando disponibilizado pelo responsável.
