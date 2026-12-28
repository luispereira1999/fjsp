# Flexible Job Shop Problem
Proposta de escalonamento para a produção de um produto que envolve várias operações e a utilização de várias máquinas, para minimizar o tempo necessário na sua produção.

Imagina que geres uma carpintaria. Tens vários produtos para fazer, cada um com passos que têm de seguir uma ordem, e várias máquinas, umas mais rápidas do que outras. Esta aplicação decide que máquina faz o quê, e quando, para acabar tudo o mais cedo possível.

Projeto da unidade curricular Estruturas de Dados Avançadas, do Instituto Politécnico do Cávado e do Ave, em 2022. Foi revisto e ganhou uma interface web em 2026.

**[Experimentar a demo](https://luispereiralabs.com/projetos/flexible-job-shop-problem/)**

[![Plano de produção da carpintaria, com as quatro propostas](https://luispereiralabs.com/assets/flexible-job-shop-problem/melhor-plano.webp)](https://luispereiralabs.com/projetos/flexible-job-shop-problem/)


## Como funciona
O código em C usa listas ligadas para os trabalhos, máquinas e operações, uma tabela hash para os tempos de execução e uma matriz (máquinas × tempo) para o plano. A proposta "Por tentativas", que costuma dar o melhor plano, é feita em 3 fases:
1. **Ordenar:** começa pelos trabalhos a que falta mais tempo para acabar.
2. **Escolher:** cada operação vai para a máquina que a acaba mais cedo, mesmo que não seja a mais rápida.
3. **Melhorar:** troca a ordem de uma operação de cada vez, até 20 000 vezes, e desfaz a troca se o plano ficar mais demorado.

A interface web e a consola comparam esta proposta com outras três, mais simples. Com o exemplo da carpintaria (6 produtos, 6 máquinas, 23 operações):

| Proposta | Como decide | Tempo total |
|---|---|---|
| Produto a produto | todas as operações de um produto antes de passar ao seguinte | 37 horas |
| Sempre a mais rápida | uma operação de cada produto à vez, na máquina mais rápida, mesmo que seja preciso esperar por ela | 26 horas |
| Primeiro os demorados | fases 1 e 2 | 22 horas |
| Por tentativas | fases 1, 2 e 3 | 18 horas |

O mínimo teórico é de 15 horas. É um limite que nenhum plano consegue bater, e pode não ser possível atingi-lo. O método é uma heurística: dá um bom plano muito depressa, mas não garante o melhor de todos.


## Instalação
Clonar o repositório: ```git clone https://github.com/luispereira1999/fjsp.git```

### Interface web
Só precisa do [Docker](https://www.docker.com/). O código C é compilado para WebAssembly e corre no browser.
1. ```docker compose up --build```
2. Abrir http://localhost:8080

Para obter só os ficheiros do site, na pasta ```dist```, e pô-los em qualquer alojamento:\
```docker build --target site --output dist .```

### Aplicação de consola
Abrir ```fjsp.sln``` no Visual Studio (2022 ou superior).


## Desenvolvimento
### Estrutura
As pastas e ficheiros que são utilizados no desenvolvimento do projeto estão estruturados da seguinte maneira:

```
fjsp.sln
Dockerfile
docker-compose.yml
docs/                 documentação gerada pelo Doxygen
fjsp/
├── text/             dados em .csv (o exemplo da carpintaria)
├── binary/           dados em binário
├── data-types.h      estruturas de dados
├── lists.h           funções das listas e dos planos
├── hashing.h         funções da tabela hash
├── jobs.c            trabalhos
├── machines.c        máquinas
├── operations.c      operações
├── executions.c      execuções de operações (lista e tabela hash)
├── work-plans.c      operações por ordenar para o plano
├── plan.c            plano de produção
├── utils.c           funções auxiliares
├── main.c            aplicação de consola
└── web.c             funções chamadas pela interface web
web/                  página, estilos e JavaScript
```


### Diretivas
Orientações e normas para o desenvolvimento do projeto:

**Linguagem C**
- todo o código deve ser sintaticamente válido e estar corretamente indentado e comentado.
- todo o código deve ser escrito em inglês, apenas comentários podem ser escritos em português.
- os nomes das variáveis devem utilizar camel case.
- todas as funcionalidades introduzidas devem ser testadas.

**Ficheiros**
- devem conter uma descrição no início do ficheiro.


## Documentação
Para criar a documentação do código é utilizado o [Doxygen](https://www.doxygen.nl/index.html).\
Para atualizar, coloque os ficheiros na pasta ```docs```.


## Contribuições
Qualquer contribuição é sempre bem-vinda e agradecida (desde reportar erros até adicionar novas funcionalidades).\
Para contribuir em desenvolvimento, ler por favor as diretivas estabelecidas para o desenvolvimento do mesmo descritas acima para que outros desenvolvedores possam seguir o mesmo padrão.


## Criadores
- Luís Pereira


## Licença
Ao contribuir para este projeto, concorda com as políticas da licença MIT.
