# Análise Estática (Cppcheck)

A análise estática foi rodada em cima de todos os arquivos de `src/` e `tests/` usando o alvo `make cppcheck`, que executa:

    cppcheck --enable=warning,style,performance,portability --std=c11 \
      --inline-suppr --suppress=missingIncludeSystem src tests 2> docs/cppcheck_bruto.txt

## Resultado

Ao todo foram verificados 9 arquivos (`bubble.c`, `selection.c`, `insertion.c`, `merge.c`, `quick.c`, `heap.c`, `main.c`, `bench.c` e `test_basic.c`).

Durante o desenvolvimento, o `cppcheck` chegou a apontar um aviso de estilo (`constParameter`) no parâmetro `argv` da primeira versão do benchmark. Quando refizemos o `src/bench.c` para rodar a lista de tamanhos automaticamente sem argumentos de linha de comando (`int main(void)`), o aviso sumiu.

Na execução final, o arquivo `docs/cppcheck_bruto.txt` ficou vazio: **0 erros e 0 avisos**.
