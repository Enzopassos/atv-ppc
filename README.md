# Processador de Dados Concorrente em C++

Este projeto foi desenvolvido como trabalho prático para a disciplina de **Programação Paralela e Concorrente**. O objetivo é processar um dataset em formato CSV de forma nativa e altamente performática, utilizando múltiplas threads para dividir a carga de trabalho.

## 🚀 Funcionalidades

O sistema divide a leitura do arquivo original em duas tarefas executadas em **paralelismo real** usando `std::thread`:

1. **Thread 1 (Categorização de Strings):** 
   - Varre colunas textuais.
   - Gera um dicionário ordenado alfabeticamente.
   - Atribui IDs numéricos únicos (1, 2, 3...) para cada termo encontrado.
   
2. **Thread 2 (Estatística Descritiva):** 
   - Analisa colunas puramente numéricas.
   - Calcula métricas estatísticas: Média, Mediana, Variância, Desvio Padrão (método de aproximação de Newton-Raphson), IQR, Mínimo e Máximo.

3. **Geração de Relatórios:**
   - Ao fim da execução das threads, os dados são consolidados em uma pasta `resultados/` nos formatos `.csv` e `.json`.

## 📂 Arquitetura do Projeto

O código foi modularizado seguindo boas práticas de C++, separando a lógica matemática do controle de I/O de arquivos:

- `Tipos.hpp`: Declaração de estruturas de dados padrão e globais.
- `Matematica.hpp / .cpp`: Lógica isolada para cálculos e conversões numéricas.
- `CSVParser.hpp / .cpp`: Motor de leitura (tratamento de aspas e delimitadores) e serialização/gravação dos relatórios.
- `Tarefas.hpp / .cpp`: Escopo das funções disparadas pelas Threads.
- `main.cpp`: Ponto de entrada, criação do diretório e orquestração das Threads.

## 🛠️ Como Compilar e Executar

Este projeto não utiliza bibliotecas externas. Requer um compilador C++ com suporte ao padrão C++11/14 ou superior (ex: GCC/MinGW, Clang ou MSVC).

**1. Comando para compilação (Terminal/PowerShell):**
```bash
g++ -std=c++14 main.cpp Matematica.cpp CSVParser.cpp Tarefas.cpp -o programa_pdc