# SPEC: Monitoramento Contínuo CardioIA - Fase 3

## Contexto
O projeto CardioIA entrou na fase de monitoramento contínuo com foco em IoT aplicada à saúde. Nesta etapa, a solução precisa demonstrar o ciclo completo de captura, processamento local, transmissão e visualização de sinais vitais simulados, conectando Edge Computing, Fog/Cloud Computing e dashboards operacionais.

O enunciado exige uma entrega prática com ESP32 no Wokwi, uso de pelo menos dois sensores, resiliência offline, transmissão via MQTT e visualização em dashboard. Como os simuladores possuem limitação de persistência real com SPIFFS, a solução deve tratar a resiliência de maneira compatível com esse ambiente e documentar claramente essa decisão.

## Solução Proposta
Será desenvolvida uma solução em duas partes:

1. Parte 1 - Edge Computing no ESP32/Wokwi
   - Simular um dispositivo vestível com ESP32.
   - Usar `DHT22` como sensor obrigatório de temperatura e umidade.
   - Usar um segundo sensor lógico para sinais cardíacos, adotando `pushbutton` como gatilho de pulso para cálculo/simulação de `bpm`.
   - Coletar leituras periódicas e montar amostras estruturadas com `temperatura`, `umidade`, `bpm`, `timestamp` e estado de alerta.
   - Implementar resiliência offline por meio de uma fila local em memória, já que o SPIFFS no Wokwi é volátil.
   - Simular conectividade Wi-Fi com uma variável booleana.
   - Quando online, sincronizar os dados pendentes via `Serial.println` na Parte 1, limpando a fila enviada.
   - Definir política de armazenamento limitado para manter comportamento previsível em cenários offline.

2. Parte 2 - MQTT + Node-RED Dashboard
   - Adaptar o ESP32 para publicar as amostras em JSON via MQTT.
   - Utilizar um broker MQTT compatível com demonstração acadêmica, preferencialmente HiveMQ.
   - Criar um dashboard no Node-RED com:
     - gráfico em tempo real de `bpm`,
     - gauge de `temperatura`,
     - indicador visual de alerta para limiares críticos.
   - Configurar regras de alerta, inicialmente:
     - `temperatura > 38.0 C`,
     - `bpm > 120`,
     - opcionalmente `bpm < 50`.
   - Produzir evidências visuais da dashboard em execução.

Além do código, a entrega incluirá documentação estruturada seguindo a organização inspirada no template FIAP clonado como referência.

## Arquivos que Serão Criados/Modificados
- `README.md` - visão geral do projeto, estrutura, execução e entregáveis.
- `src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino` - firmware principal do ESP32 para Wokwi.
- `src/nodered/flows_cardioia_fase3.json` - export do fluxo do Node-RED.
- `document/relatorio_parte1_edge_computing.md` - relatório da Parte 1.
- `document/relatorio_parte2_mqtt_dashboard.md` - relatório da Parte 2.
- `docs/specs/SPEC_monitoramento_continuo_cardioia_fase3.md` - especificação desta fase.
- `assets/prints/` - capturas de tela do Wokwi, Serial Monitor e dashboard.
- `config/topics_mqtt.md` - convenções de tópicos e payloads MQTT.

## Critérios de Aceite
- [ ] O projeto usa pelo menos dois sensores distintos, incluindo obrigatoriamente o `DHT22`.
- [ ] O ESP32 realiza leituras periódicas de temperatura, umidade e um sinal cardíaco simulado.
- [ ] O sistema continua coletando dados em modo offline.
- [ ] O sistema mantém uma fila local limitada para dados ainda não sincronizados.
- [ ] Quando a conectividade volta, os dados pendentes são sincronizados antes ou junto das leituras correntes.
- [ ] A Parte 1 demonstra a resiliência offline usando `Serial.println` como saída de sincronização no simulador.
- [ ] O ESP32 publica dados estruturados em JSON via MQTT.
- [ ] O broker MQTT recebe os dados do dispositivo com tópico definido e consistente.
- [ ] A dashboard do Node-RED exibe um gráfico em tempo real de um sinal vital.
- [ ] A dashboard do Node-RED exibe um gauge de outro parâmetro relevante.
- [ ] A dashboard possui alerta visual automático quando os limiares configurados são ultrapassados.
- [ ] O código em C++ está comentado.
- [ ] Há evidências da aplicação em funcionamento por meio de links, prints ou exports.
- [ ] Há relatórios claros para a Parte 1 e Parte 2.

## Casos de Borda
- O que acontece quando o dispositivo fica offline por um período prolongado e a fila local atinge o limite?
- O que acontece quando a conectividade alterna rapidamente entre online e offline?
- O que acontece quando o sensor DHT22 retorna leitura inválida?
- O que acontece quando nenhum pulso é detectado no intervalo de cálculo do bpm?
- O que acontece quando os valores entram em faixa crítica e depois retornam ao normal?
- O que acontece se a publicação MQTT falhar mesmo com a conectividade marcada como online?

## Impacto e Riscos
- O SPIFFS não será usado como mecanismo principal de persistência no simulador por limitação conhecida do ambiente.
- O cálculo de bpm será uma simulação simplificada, suficiente para fins acadêmicos, e não um processamento clínico real.
- O uso de broker público ou ambiente cloud educacional exige cuidado para não expor credenciais reais no repositório.
- O dashboard depende de infraestrutura externa ou local de Node-RED, o que exige documentação clara de execução.
- Há risco de escopo excessivo se Grafana Cloud e itens opcionais forem tratados como obrigatórios.

## Estrutura de Testes Planejada
- `test_documentacao_estrutura_minima_entrega_presente` - valida presença dos artefatos principais no repositório.
- `test_payload_json_contem_campos_obrigatorios` - valida a estrutura do payload publicado.
- `test_logica_alerta_temperatura_critica_ativada` - valida regra de alerta para temperatura.
- `test_logica_alerta_bpm_critico_ativada` - valida regra de alerta para bpm.
- `test_fila_offline_respeita_limite_configurado` - valida política de retenção offline.
- `test_reconexao_sincroniza_dados_pendentes` - valida sincronização após retorno da conectividade.

## Status: IMPLEMENTADO

Link público da simulação Wokwi: `https://wokwi.com/projects/463863941741521921`
