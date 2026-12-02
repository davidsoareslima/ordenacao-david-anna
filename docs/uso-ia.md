# Registro de Uso de IA

Durante o desenvolvimento do projeto usamos assistentes de IA como apoio para tirar dúvidas e agilizar partes repetitivas, sempre conferindo o código e rodando os testes localmente antes de subir qualquer alteração.

## Onde a IA ajudou
- Revisão de flags do `gcc`, regras do `Makefile` e comandos das ferramentas (`cppcheck`, `gcov` e `gprof`).
- Sugestões de casos de borda extras para `tests/test_basic.c` (vetores de tamanho 0, 1, 2, todos iguais e vetores de 10.000 elementos).
- Apoio na organização do `src/bench.c` e na revisão dos textos de documentação em `docs/`.

## O que foi validado manualmente
- Todas as implementações dos seis algoritmos foram compiladas sem warnings com `-Wall -Wextra -std=c11`.
- Os 90 testes automatizados de `make test` passaram localmente.
- Os relatórios de `cppcheck` (0 erros/avisos), `gcov` (98,52% de cobertura), `gprof` e o arquivo `docs/resultados.csv` (82 linhas) foram todos gerados diretamente pela execução real do projeto.
