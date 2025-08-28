# C++ Snake Game Terminal (INCOMPLETO)

Pequeno Snake Game em C++ para terminal (Windows). 

------
O programa implementa uma versão mínima do jogo da cobrinha:

- Tela de jogo desenhada no terminal com bordas estáticas.
- Cobra composta por cabeça e segmentos (array `tail` alocado dinamicamente).
- Fruta gerada aleatoriamente; ao comer incrementa `score` e cresce a cauda.
- Controles por teclado: `W` (cima), `A` (esquerda), `S` (baixo), `D` (direita).
- Pressione `b` para sair do jogo.

## Sendo feito ou arrumado

- `Lógica de colisões`: Ainda não existe colisões, portanto, ainda não perde caso encoste na prórpia cauda.
- `Game Over`: Não há uma tela ou mensagem de game over.
- `Bug de 20 pontos`: Por algum motivo, o jogo trava quando atinge 20 pontos no score.

## Arquivos
--------
- `main.cpp` — código fonte principal.

## Como compilar (Windows)

Use um compilador compatível com Windows/MSVC ou MinGW.

Exemplos:

MSVC (Developer Command Prompt):

```powershell
cl /EHsc main.cpp
```

MinGW (MSYS2/MinGW64):

```powershell
g++ -std=c++11 -O2 -o cppsnake.exe main.cpp
```

## Como executar

Execute o binário gerado no terminal do Windows (cmd/powershell). O programa usa sequências ANSI; em Windows 10+ funciona no PowerShell e no terminal moderno.

## Controles

- W — cima
- A — esquerda
- S — baixo
- D — direita
- ~~Barra de espaço — sprint (modo mais rápido)~~ (Não finalizado, não funciona)
- b — sair

## Notas e problemas conhecidos

- O jogo utiliza `_kbhit()`/`_getch()` e `Sleep()` para loop de jogo simples.
- Pode haver pequenos problemas gráficos (flicker) dependendo do terminal. O projeto contém funções `clearPosc` e `drawSnake` que tentam minimizar redesenhos.
- A lógica de velocidade e a geração de fruta podem ser ajustadas; revisar `timeSpeed` e `srand` se notar comportamento estranho.

