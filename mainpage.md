# Titans Balloone - Documentação do Firmware

## Visão geral

O Titans Balloone é um robô controlado remotamente
por meio de uma interface web, utilizando o
microcontrolador ESP32.

O firmware é responsável pelo gerenciamento da
comunicação, acionamento dos motores, transmissão
de vídeo e monitoramento da conexão.

## Arquitetura do firmware

| Módulo | Responsabilidade |
|---|---|
| main | Inicialização e integração dos módulos |
| access_point | Configuração do ponto de acesso Wi-Fi |
| connection_fsm | Máquina de estados da conexão |
| engines | Controle diferencial dos motores |
| web_server | Disponibilização da interface web |
| camera_server | Transmissão de vídeo MJPEG |
| control_server | Recepção de comandos via WebSocket |

## Documentação do código

Utilize o menu lateral para navegar pelos arquivos,
funções, estruturas, constantes e diagramas de
dependências do firmware.