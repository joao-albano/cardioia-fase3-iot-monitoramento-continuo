# Entrega CardioIA - Fase 3

Data da entrega: 12/05/2026

Grupo: CardioIA

Integrantes:
- Ojoao Albano
- Gabriel Schuler Barros

Repositório GitHub:
https://github.com/joao-albano/cardioia-fase3-iot-monitoramento-continuo

Projeto Wokwi:
https://wokwi.com/projects/463863941741521921

## Resumo
O projeto CardioIA - Fase 3 implementa um protótipo de monitoramento contínuo de sinais vitais usando IoT aplicada à saúde. A solução simula um dispositivo vestível com ESP32 no Wokwi, usando um sensor DHT22 para temperatura e umidade e um botão para simular pulsos cardíacos e calcular bpm.

O sistema aplica conceitos de Edge Computing ao manter processamento local, detecção de alertas e resiliência offline por meio de uma fila limitada de amostras. Quando a conectividade é restabelecida, os dados pendentes são sincronizados.

Na etapa de Fog/Cloud Computing, os dados são enviados por MQTT no tópico `cardioia/paciente001/vitals` e visualizados em uma dashboard Node-RED com gráfico de bpm, gauge de temperatura e indicador de alerta automático para valores críticos.

## Entregáveis
- Código do ESP32 comentado.
- Projeto público no Wokwi.
- Fluxo Node-RED exportado.
- Relatórios da Parte 1 e Parte 2.
- Guia de execução.
- Documento consolidado da entrega.
- Prints da simulação e dashboard.

## Validação
A validação automatizada do repositório foi executada com sucesso:

```txt
pytest -q tests/test_cardioia_phase3.py
10 passed
```
