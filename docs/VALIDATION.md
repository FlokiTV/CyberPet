# Validação V3.2.1

## Referência V3.2
Última versão gravada na Pro Micro, aprovada pelo usuário. Reteste COM12: 20.862 amostras, 34 bordas, máximo 10 toques, zero linhas inválidas. Usuário relatou comportamento visual satisfatório.

## Compilação em Arduino Leonardo (ATmega32U4)
| Perfil | Flash (máx. 28.672) | RAM estática (máx. 2.560) |
|---|---:|---:|
| V3.2 original | 27.452 | 661 |
| DEV | 27.452 | 661 |
| PROD | 26.364 | 647 |

Ambos compilados com Arduino CLI, --fqbn arduino:avr:leonardo e biblioteca local CyberpetCore. PROD economiza 1.088 bytes de Flash e 14 bytes de RAM estática frente a DEV. Framebuffer OLED usa 512 bytes dinâmicos adicionais nos dois perfis. Não foi medido consumo elétrico.
O perfil PROD exclui blocos de Serial da aplicação por pré-processamento. Core USB/CDC do Arduino permanece disponível para bootloader/regravação. Não confundir presença de COM com telemetria.

## Limites
Nenhum upload efetuado nesta etapa. Os dois binários compilados ainda precisam de teste físico pós-refatoração; a placa continua com V3.2 anterior. Não afirmar que o novo PROD foi validado fisicamente.

## Checklist para próxima gravação (quando autorizado)
- Fechar monitor serial e confirmar a porta.
- DEV: capturar telemetria, validar repouso, 1/5/10 toques, toque longo, sono e despertar.
- PROD: repetir gestos sem monitor; verificar ausência de telemetria/respostas a comandos e comportamento automático.
- Registrar versão/binário e resultado; se houver regressão, recuperar V3.2 original ou DEV validado.
