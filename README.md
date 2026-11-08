# Balloone - Firmware e Interface Web

### Guia de Desenvolvimento

Este guia apresenta as ferramentas necessárias e os comandos para desenvolver a interface web, compilar e gravar o firmware na ESP32 e enviar os arquivos web para a memória LittleFS.

### Interface Web

O **npm** é o gerenciador de pacotes do Node.js, usado para instalar e gerenciar as dependências do projeto. Instale o Node.js pelo [site oficial](https://nodejs.org/).

Na raiz do projeto, execute `npm install` para instalar as dependências listadas no `package.json`.

Para iniciar a interface web localmente, execute:

```bash
npm run dev
```

Para gerar os arquivos web que serão enviados à ESP32, execute:

```bash
npm run build
```

Os arquivos gerados ficam na pasta `data/`, que será enviada para a partição LittleFS da ESP32.

### Firmware e memória LittleFS

Instale o [PlatformIO IDE for VSCode](https://docs.platformio.org/en/latest/integration/ide/vscode.html#ide-vscode) ou [PlatformIO Core](https://docs.platformio.org/en/latest/core/installation/index.html) e conecte a ESP32 ao computador.

Na raiz do projeto, compile o firmware:

```bash
pio run -e esp32wrover
```

Para gravar o firmware na ESP32:

```bash
pio run -e esp32wrover -t upload
```

Para enviar os arquivos de `data/` à memória do LittleFS, primeiro execute `npm run build` e depois:

```bash
pio run -e esp32wrover -t uploadfs
```

### Controle do robô via WebSocket

O firmware disponibiliza o serviço de controle em `ws://192.168.4.1:82/`. A
interface web conecta-se automaticamente e envia os eixos do joystick como
texto no formato `x,y`, com cada valor no intervalo de `-1` a `1` (por
exemplo, `0.50,-0.25`).

Para encaminhar os comandos recebidos à lógica dos motores, registre um
`RobotControlCommandHandler` com `controlServerSetCommandHandler()` no
firmware. A estrutura `RobotControlCommand` disponibiliza os campos `x` e
`y`; `controlServerGetCommand()` também permite consultar o comando mais
recente. Se os comandos deixarem de chegar por 250 ms, o serviço envia
automaticamente o comando neutro `(0, 0)` ao manipulador.
