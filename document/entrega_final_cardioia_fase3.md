# Entrega Final - CardioIA Fase 3

## Identificação
Projeto: CardioIA - Monitoramento Contínuo com IoT na Saúde

Grupo: CardioIA

Integrantes:
- Ojoao Albano
- Gabriel Schuler Barros - gabrielschuler6@gmail.com

Link público do Wokwi:
- `https://wokwi.com/projects/463863941741521921`

## Resumo da solução
A solução simula um dispositivo vestível baseado em ESP32 para monitoramento de pacientes cardiológicos. O protótipo captura temperatura, umidade e batimentos cardíacos simulados, aplica processamento local para identificar alertas, mantém uma fila de amostras em caso de indisponibilidade de conexão e publica os dados via MQTT para visualização em dashboard.

O fluxo implementado representa o ciclo completo de IoT em saúde:

Captura -> Processamento local -> Resiliência offline -> MQTT -> Dashboard -> Alerta

## Parte 1 - Edge Computing
A Parte 1 foi implementada no Wokwi com ESP32, DHT22 e botão de pulso.

Sensores:
- DHT22 para temperatura e umidade.
- Pushbutton para simular pulsos cardíacos e gerar bpm.

Resiliência offline:
- A conectividade é representada pela variável `wifiConnected`.
- Quando offline, o dispositivo mantém as leituras em uma fila local em memória.
- Quando online, as amostras pendentes são sincronizadas antes de continuar a publicação normal.
- A fila possui limite configurável por `MAX_PENDING_SAMPLES`.

Observação técnica:
O SPIFFS não foi usado como requisito principal porque no Wokwi a persistência é volátil. A lógica de resiliência foi demonstrada com fila local e saída no Serial Monitor, conforme a alternativa aceita pelo enunciado.

## Parte 2 - MQTT e Dashboard
A Parte 2 usa MQTT para transmissão dos sinais vitais.

Tópico MQTT:
- `cardioia/paciente001/vitals`

Broker:
- Wokwi: `broker.hivemq.com:1883`
- Validação local: `127.0.0.1:1883`

Payload:
```json
{
  "patient_id": "paciente001",
  "timestamp": "T+10s",
  "temperature_c": 37.0,
  "humidity_pct": 55.0,
  "bpm": 80,
  "alerts": []
}
```

Dashboard Node-RED:
- gráfico de bpm em tempo real;
- gauge de temperatura;
- texto de status para alertas.

Regras de alerta:
- `high_temperature` quando temperatura for maior que `38.0 C`;
- `high_bpm` quando bpm for maior que `120`;
- `low_bpm` quando bpm for menor que `50`.

## Evidências
Evidências previstas para anexar em `assets/prints/`:
- `wokwi-circuito.png`: montagem do ESP32 com DHT22, botão e LED.
- `wokwi-build-ok.png`: build/simulação iniciada com sucesso.
- `wokwi-serial-online.png`: payloads JSON no Serial Monitor.
- `wokwi-serial-offline.png`: coleta offline com armazenamento local.
- `wokwi-serial-recuperacao.png`: retorno online e sincronização.
- `dashboard-normal.png`: dashboard com gráfico e gauge.
- `dashboard-alerta.png`: dashboard exibindo alerta automático.

O print recebido da montagem evidencia o circuito com ESP32, DHT22, botão de pulso e LED de alerta.

## Mapeamento com os critérios de avaliação
Leitura de sensores - 2 pontos:
- Implementada com DHT22 e pushbutton.
- Código principal: `src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino`.

Resiliência offline - 2 pontos:
- Implementada com fila local limitada.
- Funções principais: `enqueueSample` e `flushPendingSamples`.

Envio via MQTT - 2 pontos:
- Implementado com `PubSubClient`.
- Tópico: `cardioia/paciente001/vitals`.

Dashboard funcional e alertas - 2 pontos:
- Fluxo exportado em `src/nodered/flows_cardioia_fase3.json`.
- Inclui `mqtt in`, `json`, `function`, `ui_chart`, `ui_gauge` e `ui_text`.

Documentação clara - 2 pontos:
- README principal.
- Relatório da Parte 1.
- Relatório da Parte 2.
- Guia de execução.
- SPEC da fase.

## Arquivos principais
- `README.md`
- `docs/specs/SPEC_monitoramento_continuo_cardioia_fase3.md`
- `document/relatorio_parte1_edge_computing.md`
- `document/relatorio_parte2_mqtt_dashboard.md`
- `document/guia_execucao_entrega.md`
- `src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino`
- `src/esp32/cardioia_monitoramento/diagram.json`
- `src/esp32/cardioia_monitoramento/libraries.txt`
- `src/nodered/flows_cardioia_fase3.json`
- `config/topics_mqtt.md`

## Validação
Foi criada uma suíte de testes para validar payload, regras de alerta, fila offline, sincronização e presença dos principais arquivos de entrega.

Comando:
```bash
pytest -q tests/test_cardioia_phase3.py
```

Resultado validado:
```txt
10 passed
```

## Conclusão
A entrega demonstra a aplicação de Edge, Fog e Cloud Computing em um cenário de saúde digital. O ESP32 coleta e processa sinais vitais simulados localmente, mantém resiliência em caso de queda de conexão, transmite os dados via MQTT e permite visualização operacional em dashboard com alertas automáticos.
