# Relatório - Parte 1: Armazenamento e Processamento Local

## 1. Objetivo
Esta etapa da Fase 3 do CardioIA teve como objetivo simular um dispositivo vestível de monitoramento cardíaco usando ESP32 no Wokwi, com foco em leitura de sinais vitais e resiliência offline. A proposta explora o papel do Edge Computing em um contexto médico, no qual o dispositivo precisa continuar coletando dados mesmo quando não consegue transmitir imediatamente para a nuvem.

## 2. Sensores utilizados
Foram adotados dois sensores distintos, atendendo ao requisito mínimo do enunciado:

- `DHT22`: sensor obrigatório, responsável por gerar leituras de temperatura e umidade.
- `Pushbutton`: usado como entrada digital para simular pulsos cardíacos e permitir o cálculo simplificado de batimentos por minuto (`bpm`).

Essa escolha mantém o foco no cenário cardiológico sem elevar desnecessariamente a complexidade elétrica da simulação.

O projeto Wokwi utilizado para evidenciar a montagem e execução está disponível em: `https://wokwi.com/projects/463863941741521921`.

## 3. Fluxo de funcionamento
O ESP32 executa um ciclo periódico de leitura. A cada intervalo configurado, o sistema:

1. lê temperatura e umidade do DHT22;
2. calcula ou simula o valor de `bpm` com base nos pulsos detectados;
3. avalia regras de alerta para temperatura e frequência cardíaca;
4. monta um payload estruturado em JSON;
5. decide entre transmitir ou armazenar temporariamente a leitura.

No contexto da Parte 1, a sincronização é demonstrada pelo `Serial.println`, como sugerido no enunciado para contornar a limitação dos simuladores.

## 4. Estratégia de resiliência offline
Como o SPIFFS é volátil no Wokwi, a persistência local não foi tratada como armazenamento durável entre reinicializações. Em vez disso, foi implementada uma fila local em memória, que representa a lógica de retenção de amostras enquanto o dispositivo está offline.

A conectividade é simulada por uma variável booleana. Quando ela indica ausência de conexão:

- as leituras continuam sendo coletadas normalmente;
- cada amostra é adicionada a uma fila local;
- a transmissão imediata é adiada.

Quando a conectividade é restabelecida:

- as amostras pendentes são sincronizadas primeiro;
- depois o ciclo volta ao comportamento normal.

## 5. Política de armazenamento limitado
Foi adotada uma política simples de retenção com tamanho máximo configurável. Quando a fila atinge o limite, a amostra mais antiga é descartada para que a coleta continue. Essa decisão é coerente com cenários embarcados, nos quais o recurso mais escasso é memória.

No contexto de um produto real de saúde, o tamanho dessa fila dependeria de fatores como:

- frequência de amostragem;
- criticidade clínica do sinal;
- janela máxima aceitável sem conectividade;
- capacidade do hardware embarcado.

Para fins acadêmicos, a implementação trabalha com um limite pequeno e explícito, suficiente para demonstrar o mecanismo de resiliência.

## 6. Benefícios do Edge Computing neste cenário
O processamento local oferece três ganhos principais:

- continuidade operacional mesmo sem internet;
- redução de perda de dados durante falhas temporárias;
- possibilidade de aplicar lógica de alerta já no dispositivo.

Em saúde digital, esse comportamento é importante porque o valor do sistema não está apenas em transmitir dados, mas em garantir que a coleta não seja interrompida em momentos críticos.

## 7. Conclusão
A Parte 1 demonstra que o CardioIA consegue manter o monitoramento local, suportar indisponibilidade temporária de rede e sincronizar leituras posteriormente. Mesmo sem persistência real via SPIFFS no simulador, a solução atende ao conceito de resiliência offline esperado na atividade e estabelece a base para a etapa seguinte de transmissão MQTT e visualização em dashboard.
