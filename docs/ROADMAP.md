# Roadmap — Cyberpet

## Estado atual
V3.2 aprovada visualmente pelo usuário; V3.2.1 separa DEV/PROD sem mudar regras de interação. Próxima tarefa autorizada: projeto da case 3D. Os itens abaixo são planos, não implementações.

## 1. Case 3D — próxima etapa
- Medidas informadas: Pro Micro 35 × 17 mm, OLED 25 × 12 mm. Confirmar espessuras, posição do conector, altura das soldas e folga do plug USB-C com paquímetro.
- OLED em frente à placa, planos paralelos; conector USB-C alinhado à abertura da carcaça. Não deslocar o conector sem aprovação.
- PLA, bico 0,4 mm: ponto de partida laterais 1,6 mm, tampa 1,2 mm, região capacitiva 0,8–1,0 mm; testar resistência e sensibilidade.
- Prever alumínio isolado atrás da parede de toque, passagem de fios, fixação e tampa removível.
- Modelar e imprimir protótipo de encaixe antes de fechar dimensões definitivas. Bateria e sensor de movimento são futuros; reservar espaço somente se definido pelo usuário.
- Critério: encaixe sem pressionar OLED/placa, USB acessível, sensor estável, montagem desmontável.

## 2. Otimização adicional e ferramentas DEV
- Avaliar drivers OLED mais leves, mantendo aparência e comportamento.
- Testes unitários das regras de toque/idle e simulador do OLED.
- Painel de diagnóstico serial com gráficos, calibração e exportação.
- Git local inicializado na branch main; configurar o remote quando disponibilizado pelo responsável.
- Critério: comparar Flash/RAM e validar regressões antes de gravar.

## 3. Personalidade e animações
- Planejar energia, felicidade, carência e irritação como atributos que influenciem o humor.
- Melhorar variedade de expressões e transições, preservando comportamento validado.
- Avaliar persistência EEPROM com gravações espaçadas e controle de desgaste.
- Critério: regras determinísticas testáveis, sem regressões no toque, sem exceder memória.

## 4. Movimento
- Avaliar interruptor de vibração ou acelerômetro I2C compatível com níveis elétricos.
- Planejar inclinação, sacudida, tontura e despertar, sem conflitar com carinho.
- Critério: teste de bancada, ruído e consumo antes de mudar a case.

## 5. Alimentação e autonomia
- Selecionar bateria, carregador com proteção e alimentação regulada compatível com Pro Micro.
- Considerar alimentação simultânea USB/bateria, segurança, espaço, consumo em sono e autonomia medida.
- Critério: medir corrente real e validar funcionamento desconectado, sem supor que o firmware PROD por si só aumenta autonomia.

## 6. Produção definitiva
- Revisão de encaixe e segurança elétrica, repetição de testes funcionais em PROD.
- Versionar binários, configuração de compilação e procedimento de gravação.
- Atualizar documentação e finalizar modelo 3D.

Nenhum item futuro foi implementado nesta etapa. Prioridade atual: case 3D conforme solicitação do usuário.
