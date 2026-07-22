# trajetoria-robo

Projeto desenvolvido em C para a disciplina de Estrutura de Dados.

Descrição

O sistema simula a trajetória de um robô em um plano cartesiano a partir de uma sequência de comandos de movimentação.

As direções possíveis são:

N → Norte
S → Sul
L → Leste
O → Oeste

Durante a execução, o programa registra todas as posições visitadas pelo robô utilizando listas encadeadas.

Estrutura do Projeto
Projeto-Caminho/
│
├── include/
│   └── caminho.h
│
├── src/
│   ├── main.c
│   └── caminho.c
│
├── README.md
├── Makefile
└── .gitignore
Funcionalidades
Inicialização do caminho do robô.
Registro do histórico de posições.
Determinação da posição final.
Cálculo da distância total percorrida.
Cálculo da distância geométrica (euclidiana).
Cálculo da distância de Manhattan.
Contagem de instruções executadas.
Liberação completa da memória alocada.
