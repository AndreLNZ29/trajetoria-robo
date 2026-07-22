# 🤖 Trajetória de um Robô

Projeto desenvolvido em linguagem C com o objetivo de aplicar conceitos de estruturas de dados, alocação dinâmica de memória e listas encadeadas.

## 📖 Sobre o Projeto

O programa simula o deslocamento de um robô em um plano cartesiano bidimensional a partir de uma sequência de comandos.

Cada comando representa um movimento unitário em uma das quatro direções possíveis:

| Comando | Direção |
| ------- | ------- |
| N       | Norte   |
| S       | Sul     |
| L       | Leste   |
| O       | Oeste   |

Ao longo da execução, todas as posições percorridas são armazenadas em memória, permitindo consultas e cálculos sobre o trajeto realizado.

## ⚙️ Funcionalidades

* Criar e inicializar um caminho para o robô.
* Processar uma sequência de comandos.
* Registrar todas as posições visitadas.
* Determinar a posição final do trajeto.
* Calcular a distância total percorrida.
* Calcular a distância geométrica entre origem e destino.
* Calcular a distância de Manhattan.
* Contabilizar o número de instruções executadas.
* Liberar corretamente toda a memória utilizada.

## 🗂 Organização do Projeto

```text id="p2h8w7"
Projeto-Caminho
│
├── include
│   └── caminho.h
│
├── src
│   ├── main.c
│   └── caminho.c
│
├── README.md
├── Makefile
└── .gitignore
```

## 🛠 Tecnologias Utilizadas

* Linguagem C
* Listas Encadeadas
* Ponteiros
* Alocação Dinâmica de Memória

## 🎯 Objetivo Acadêmico

Este projeto foi desenvolvido para reforçar conceitos fundamentais de Estrutura de Dados, especialmente a manipulação de listas encadeadas e o gerenciamento de memória em linguagem C.

## 👨‍💻 Autor

André Luiz Medeiros Noleto

Curso: Análise e Desenvolvimento de Sistemas – UCB
