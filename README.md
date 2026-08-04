# CPM Client 0.0.1

Plugin nativo independente para Cyberpunk 2077 Steam 2.3 no Windows, carregado
pelo RED4ext.

## Implementado

- Ciclo de carga e descarga RED4ext
- Leitura de `%LOCALAPPDATA%\\CPM\\connection.json`
- Log em `%LOCALAPPDATA%\\CPM\\logs\\CPMClient.log`
- Validação do protocolo CPM
- Resolução de IPv4/domínio e handshake UDP
- Recebimento do Player ID do CPM Server
- Encerramento controlado da thread e socket

Esta versão deliberadamente ainda não acessa o objeto V. Primeiro valide que a
DLL carrega e conecta sem crash; a versão 0.0.2 adicionará a ponte redscript e a
captura de posição/rotação.

## Requisitos

- Cyberpunk 2077 Steam 2.3
- RED4ext compatível com o jogo
- Visual Studio 2022: Desktop C++, CMake e Git

## Uso

1. Execute `build-windows.bat`.
2. Execute `install-client.bat`.
3. Copie `connection.example.json` para `%LOCALAPPDATA%\\CPM\\connection.json`,
   ou aplique `LAUNCHER-INTEGRATION.js` ao launcher.
4. Inicie o CPM Server na porta 11777 e depois o jogo.
5. Abra `%LOCALAPPDATA%\\CPM\\logs\\CPMClient.log`.

Resultado esperado:

```text
[INFO] CPM Client 0.0.1 carregado pelo RED4ext.
[INFO] Conectando a 127.0.0.1:11777...
[INFO] Conectado. Player ID: 1
```

O SDK oficial é obtido durante a configuração do CMake. O teste dentro do jogo
é obrigatório antes de distribuir qualquer DLL compilada.
