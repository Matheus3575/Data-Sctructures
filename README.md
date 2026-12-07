## Compilação e execução

Observação: "\" ao final de cada linha é quebra de linha.

### Para compilar o projeto a partir da pasta raiz:

make clean\
make

### Para executar cada caso de teste individualmente:

./bin/eventos < testes/t01.in\
./bin/eventos < testes/t02.in\
./bin/eventos < testes/t03.in\
./bin/eventos < testes/t04.in\
./bin/eventos < testes/t05.in

### Para executar cada caso de teste gerando um .out e salvando em uma saída temporária:

./bin/eventos < testes/t01.in > testes/resultado.out\
./bin/eventos < testes/t02.in > testes/resultado.out\
./bin/eventos < testes/t03.in > testes/resultado.out\
./bin/eventos < testes/t04.in > testes/resultado.out\
./bin/eventos < testes/t05.in > testes/resultado.out


## Limitações conhecidas (Seção 8 do relatório):

### Ausência de balanceamento automático na ABB:
A árvore binária de busca não implementa rotações de balanceamento como na árvore AVL, podendo atingir altura linear (e se tornando basicamente uma lista) caso os códigos sejam inseridos ordenadamente.
 ### Remoção de atividades não implementada:
O trabalho previa como funcionalidade extra opcional na especificação: Não há comando para excluir uma atividade da ABB durante a execução, toda atividade é desalocada apenas no encerramento do programa.
### Formato restrito de texto sem espaços 
A entrada exige que “titulo” e “nome” sejam informados como palavras únicas sem espaços em branco, utilizando “_” como separador.
