# Relatório - Parte 2: Transmissão MQTT e Dashboard

## 1. Objetivo
Nesta etapa, o foco foi transformar a coleta local do CardioIA em um fluxo completo de monitoramento remoto, conectando o ESP32 a um broker MQTT e a uma dashboard em Node-RED. O objetivo principal foi demonstrar como os dados capturados na borda podem ser transmitidos e visualizados em tempo real, com regras automáticas de alerta.

## 2. Comunicação MQTT
O protocolo escolhido foi o MQTT, amplamente utilizado em IoT por ser leve e eficiente para dispositivos com recursos limitados. No projeto, o ESP32 atua como publicador e envia mensagens estruturadas em JSON para um tópico específico do paciente.

Exemplo de tópico:

- `cardioia/paciente001/vitals`

Exemplo de payload:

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

Esse formato foi escolhido porque é simples, legível e compatível com o processamento visual no Node-RED.

O sketch usado na simulação Wokwi está publicado em: `https://wokwi.com/projects/463863941741521921`.

## 3. Fluxo de comunicação
O fluxo completo de comunicação pode ser resumido em cinco etapas:

1. o ESP32 coleta dados do DHT22 e do sensor de pulso simulado;
2. a lógica local avalia alertas e monta um payload JSON;
3. o dispositivo publica a mensagem no broker MQTT;
4. o Node-RED consome a mensagem no tópico configurado;
5. a dashboard atualiza seus componentes visuais e exibe alertas quando necessário.

Essa arquitetura materializa a relação entre Edge, Fog e Cloud Computing:

- `Edge`: leitura, pré-processamento e retenção offline no ESP32;
- `Fog`: processamento visual e regras operacionais no Node-RED;
- `Cloud`: transporte dos dados via broker MQTT hospedado externamente.

## 4. Configuração da dashboard
O dashboard foi desenhado com três elementos centrais:

- `gráfico em tempo real` para acompanhar `bpm`;
- `gauge` para temperatura corporal;
- `indicador visual de alerta`, em texto, para sinalizar estados críticos.

As regras de alerta foram definidas da seguinte forma:

- temperatura maior que `38.0 C` ativa alerta de febre;
- bpm maior que `120` ativa alerta de taquicardia;
- bpm menor que `50` pode indicar bradicardia.

No Node-RED, essas regras são avaliadas em um nó `function`, que formata a mensagem para os elementos visuais.

## 5. Justificativa arquitetural
O uso do Node-RED foi escolhido por sua aderência ao objetivo acadêmico da atividade. Ele facilita:

- integração rápida com MQTT;
- construção visual do fluxo;
- exibição em tempo real;
- geração de evidências para entrega.

O Grafana Cloud foi mantido como opcional porque adiciona complexidade operacional sem ser necessário para cumprir os critérios principais de avaliação.

## 6. Componentes externos necessários
Para facilitar a reprodução da entrega, foi preparada uma stack local com broker MQTT e Node-RED executados no próprio projeto. Isso reduz a dependência operacional durante a apresentação. Ainda assim, existem dois cenários distintos:

- `validação local`: broker MQTT e Node-RED executando localmente;
- `validação com Wokwi`: uso preferencial de broker público, como HiveMQ, porque o simulador no navegador se integra melhor com endpoints públicos do que com serviços locais da máquina.

Dessa forma, o projeto atende tanto à necessidade de demonstração local quanto à necessidade acadêmica de provar a integração do ESP32 com MQTT e dashboard.

## 7. Conclusão
A Parte 2 conclui o ciclo de monitoramento do CardioIA ao conectar dispositivo, rede e visualização. O resultado é uma arquitetura coerente com IoT em saúde: o dispositivo coleta e trata dados localmente, a nuvem intermedia a comunicação por MQTT e o Node-RED transforma as leituras em um painel de observação com alertas imediatos. Isso evidencia de forma prática os conceitos de Fog e Cloud Computing aplicados ao monitoramento clínico contínuo.
