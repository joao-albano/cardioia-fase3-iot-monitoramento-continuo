# Convenções MQTT - CardioIA Fase 3

## Broker sugerido
- `Local`: `127.0.0.1:1883` para validação com Node-RED local
- `Publico`: `broker.hivemq.com:1883` para Wokwi
- `Cloud`: HiveMQ Cloud com autenticação, se o grupo quiser uma demonstração mais robusta

## Tópico principal
- `cardioia/paciente001/vitals`

## Estratégia recomendada por ambiente
- `Wokwi`: usar `broker.hivemq.com`
- `Node-RED local`: usar `127.0.0.1`
- `HiveMQ Cloud`: usar host e porta fornecidos na conta cloud, com usuário e senha

## Payload JSON
```json
{
  "patient_id": "paciente001",
  "timestamp": "2026-05-12T21:30:00Z",
  "temperature_c": 36.8,
  "humidity_pct": 52.3,
  "bpm": 78,
  "alerts": []
}
```

## Regras de alerta
- `high_temperature`: temperatura maior que `38.0 C`
- `high_bpm`: bpm maior que `120`
- `low_bpm`: bpm menor que `50`
