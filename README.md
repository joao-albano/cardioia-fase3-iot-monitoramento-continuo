# FIAP - Faculdade de Informática e Administração Paulista

<p align="center">
<img src="assets/logo-fiap.png" alt="FIAP" width="40%">
</p>

# CardioIA - Fase 3

## Nome do grupo
- Grupo CardioIA

## Integrantes
- Ojoao Albano
- Gabriel Schuler Barros - gabrielschuler6@gmail.com

## Descrição
Este repositório contém a entrega da Fase 3 do projeto CardioIA, com foco em monitoramento contínuo aplicado à saúde usando IoT. A solução foi organizada para demonstrar o ciclo de Edge, Fog e Cloud Computing:

- coleta de temperatura, umidade e bpm em um ESP32 no Wokwi;
- resiliência offline com fila local limitada;
- transmissão de dados via MQTT;
- visualização e alerta em dashboard do Node-RED.

O projeto usa `DHT22` como sensor obrigatório e um `pushbutton` para simular pulsos cardíacos. Quando a conectividade está indisponível, as amostras são mantidas localmente em memória. Quando a conexão volta, as amostras pendentes são sincronizadas.

## Link do projeto no Wokwi
- [CardioIA Fase 3 - Monitoramento Contínuo](https://wokwi.com/projects/463863941741521921)

## Estrutura de pastas
- `assets/`: imagens e capturas de tela da entrega.
- `config/`: convenções de tópicos e payloads MQTT.
- `document/`: relatórios e documentação complementar.
- `docs/specs/`: especificação aprovada antes da implementação.
- `scripts/`: lógica testável usada para validar payload, alertas e fila offline.
- `src/esp32/`: sketch do ESP32 para o Wokwi.
- `src/nodered/`: export do fluxo da dashboard no Node-RED.
- `tests/`: testes automatizados da fase.

## Como executar o código
### Parte 1 - Wokwi
1. Abra o conteúdo de `src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino`.
2. Importe também `src/esp32/cardioia_monitoramento/diagram.json` para montar o circuito base.
3. Adicione um `DHT22` e um `pushbutton`.
4. Cole o sketch e ajuste, se necessário, as bibliotecas `DHT sensor library`, `WiFi`, `PubSubClient` e `ArduinoJson`.
5. Execute a simulação e acompanhe o `Serial Monitor`.

### Parte 2 - Stack local MQTT e Node-RED
1. Instale as dependências:
   - `npm install`
2. Suba o broker MQTT local:
   - `npm run broker`
3. Em outro terminal, suba o Node-RED:
   - `npm run dashboard`
4. Em um terceiro terminal, publique dados simulados:
   - `npm run publisher`
5. Abra:
   - editor: [http://127.0.0.1:1880](http://127.0.0.1:1880)
   - dashboard: [http://127.0.0.1:1880/ui](http://127.0.0.1:1880/ui)

### Parte 2 - Broker público para o Wokwi
Se quiser conectar o Wokwi diretamente, o caminho mais simples é manter o sketch apontando para um broker público, como HiveMQ, porque a simulação no navegador não conversa de forma confiável com um broker local da sua máquina.

## O que precisa ser feito externamente
Eu já deixei o ambiente local preparado para MQTT e Node-RED. O que continua externo para a entrega final é:

- Wokwi para gerar o link público da simulação;
- capturar os prints finais da dashboard e da simulação;
- opcionalmente usar HiveMQ Cloud ou Grafana Cloud, se quiser evidência adicional.

Para rodar tudo localmente e validar o fluxo MQTT + dashboard, este repositório já inclui a stack necessária.

## Entregáveis previstos
- código do ESP32 comentado;
- export do fluxo Node-RED;
- relatório da Parte 1;
- relatório da Parte 2;
- SPEC da fase;
- prints do Wokwi, Serial Monitor e dashboard;
- link do projeto no Wokwi.

## Importação rápida no Wokwi
1. Acesse [https://wokwi.com/](https://wokwi.com/).
2. Crie um projeto com `ESP32`.
3. Copie o conteúdo de [diagram.json](/Users/ojoaoalbano/Documents/cap1/src/esp32/cardioia_monitoramento/diagram.json) para o arquivo `diagram.json` do projeto.
4. Copie o conteúdo de [cardioia_monitoramento.ino](/Users/ojoaoalbano/Documents/cap1/src/esp32/cardioia_monitoramento/cardioia_monitoramento.ino) para o arquivo principal.
5. Mantenha `MQTT_HOST = "broker.hivemq.com"` para a simulação online.
6. Rode a simulação e acompanhe o `Serial Monitor`.
7. Gere o link público da simulação para anexar na entrega.

## Evidências para anexar
Adicione os arquivos finais em `assets/prints/` com nomes claros, por exemplo:

- `wokwi-circuito.png`
- `wokwi-build-ok.png`
- `wokwi-serial-online.png`
- `wokwi-serial-offline.png`
- `wokwi-serial-recuperacao.png`
- `dashboard-bpm-temperatura.png`
- `dashboard-alerta.png`

Essas evidências cobrem:
- leitura dos sensores;
- resiliência offline;
- envio MQTT;
- dashboard funcional com alerta automático.

## Checklist final de submissão
- conferir o link público do Wokwi: [https://wokwi.com/projects/463863941741521921](https://wokwi.com/projects/463863941741521921);
- capturar os prints finais do circuito, Serial Monitor e dashboard;
- confirmar que o tópico MQTT usado no Wokwi bate com `config/topics_mqtt.md`;
- anexar os relatórios da Parte 1 e Parte 2;
- subir o repositório final com `README`, código, fluxo Node-RED e documentação.

## Histórico de lançamentos
- `0.3.0 - 12/05/2026`
  - Estruturação da Fase 3 do CardioIA com Edge, MQTT e Node-RED.

## Licença
Uso acadêmico para entrega FIAP.
