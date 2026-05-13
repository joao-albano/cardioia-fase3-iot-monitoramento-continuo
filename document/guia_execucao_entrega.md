# Guia de Execução da Entrega

## 1. Validar localmente
Suba os componentes locais:

```bash
npm install
npm run broker
npm run dashboard
npm run publisher
```

Abra:

- editor do Node-RED: `http://127.0.0.1:1880`
- dashboard: `http://127.0.0.1:1880/ui/`

## 2. Validar no Wokwi
Projeto público:

- `https://wokwi.com/projects/463863941741521921`

Use:

- `src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino`
- `src/esp32/cardioia_monitoramento/diagram.json`

Para a simulação online, mantenha:

- `MQTT_HOST = "broker.hivemq.com"`
- `MQTT_PORT = 1883`
- `MQTT_USE_AUTH = false`

## 3. Simular cenários para os prints
### Cenário normal
- Execute a simulação com Wi-Fi ativo.
- Capture o Serial Monitor enviando payloads JSON.

### Cenário offline
- Altere `wifiConnected` para `false`.
- Capture a mensagem `OFFLINE - amostra armazenada localmente.`

### Cenário de recuperação
- Retorne `wifiConnected` para `true`.
- Capture a sincronização das amostras pendentes.

### Cenário de alerta
- Gere pulsos suficientes para elevar o `bpm`.
- Ou force temperatura acima de `38.0 C`.
- Capture o alerta na dashboard.

## 4. Arquivos que devem ir para a entrega
- `README.md`
- `document/relatorio_parte1_edge_computing.md`
- `document/relatorio_parte2_mqtt_dashboard.md`
- `document/guia_execucao_entrega.md`
- `document/entrega_final_cardioia_fase3.md`
- `src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino`
- `src/esp32/cardioia_monitoramento/diagram.json`
- `src/nodered/flows_cardioia_fase3.json`
- link público do Wokwi: `https://wokwi.com/projects/463863941741521921`
- prints em `assets/prints/`
