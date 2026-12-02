# Analisador de precedências

Trabalho da disciplina de Algoritimos em Grafos realizada em 2026.2

Equipe:
- Samuel Coelho Camilo
- Victor Eduardo Pita Campos
- Pedro Eduardo Barbosa Freitas Ribeiro

### Funcionalidades

Para cada grafo em **grafos_teste/** que representa uma sequencia de tarefas, fazer:

- Detectar ciclos
- Produzir ordenações válidas
- Organizar a execução mais cedo possível de tarefas unitárias com processadores ilimitados

### Como rodar o código

1. [baixar make](https://gnuwin32.sourceforge.net/packages/make.htm) caso não tenha

2. baixar algum compilador de C caso não tenha

3. garantir que o `make` e o compilador estejam no PATH (variavel de sistema). Para o GCC instalado pelo MSYS2 no local padrao, adicione `C:\msys64\ucrt64\bin` ao PATH; a pasta `include` nao substitui a pasta `bin`

4. Editar o Makefile para o compilador de C instalado

5. abrir terminal dentro da pasta do projeto

6. escrever **make** no terminal para compilar o código

7. escrever **.\bin\main.exe** no terminal para executar o código
