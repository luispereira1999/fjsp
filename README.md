<p align="center">
  <a href="https://luispereiralabs.com/projetos/flexible-job-shop-problem.html"><img src="https://luispereiralabs.com/assets/flexible-job-shop-problem/page-cover.webp" alt="Capa do projeto Flexible Job Shop Problem" width="100%"></a>
</p>

<h1 align="center">Flexible Job Shop Problem</h1>

<p align="center">Que máquina faz cada passo, e quando, para acabar tudo o mais cedo possível.</p>

<p align="center">
  <a href="https://luispereiralabs.com/projetos/flexible-job-shop-problem/"><img src="https://img.shields.io/badge/Experimentar_a_demo-b31ccf?style=for-the-badge&logo=webassembly&logoColor=white" alt="Experimentar a demo"></a>
  <a href="https://luispereiralabs.com/projetos/flexible-job-shop-problem.html"><img src="https://img.shields.io/badge/Ver_no_portfolio-392358?style=for-the-badge" alt="Ver no portfolio"></a>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C-392358?logo=c&logoColor=03e9f4" alt="C">
  <img src="https://img.shields.io/badge/WebAssembly-392358?logo=webassembly&logoColor=03e9f4" alt="WebAssembly">
  <img src="https://img.shields.io/badge/HTML-392358?logo=html5&logoColor=03e9f4" alt="HTML">
  <img src="https://img.shields.io/badge/CSS-392358?logo=css&logoColor=03e9f4" alt="CSS">
  <img src="https://img.shields.io/badge/JavaScript-392358?logo=javascript&logoColor=03e9f4" alt="JavaScript">
  <img src="https://img.shields.io/badge/Docker-392358?logo=docker&logoColor=03e9f4" alt="Docker">
</p>

## Sobre o projeto

Imagina que geres uma carpintaria. Tens vários produtos para fazer, cada um com passos que têm de seguir uma ordem, e várias máquinas, umas mais rápidas do que outras. Esta aplicação decide que máquina faz o quê, e quando, para acabares tudo o mais cedo possível.

É um problema de otimização conhecido, o *Flexible Job Shop Problem*. O projeto foi feito em 2022, como aplicação de consola. Foi revisto em 2026, quando ganhou a interface web.

| Ano | 2022, revisto em 2026 |
| :-- | :-- |
| **Plataforma** | Web e consola |
| **Contexto** | Projeto universitário de Estruturas de Dados Avançadas, Licenciatura em Engenharia em Desenvolvimento de Jogos Digitais, Instituto Politécnico do Cávado e do Ave |
| **Equipa** | Luís Pereira |

## Imagens

<p align="center">
  <img src="https://luispereiralabs.com/assets/flexible-job-shop-problem/melhor-plano.webp" alt="Plano de produção da carpintaria, com as quatro propostas" width="49%">
  <img src="https://luispereiralabs.com/assets/flexible-job-shop-problem/mudar-horas.webp" alt="Mudar as horas de cada passo" width="49%">
  <img src="https://luispereiralabs.com/assets/flexible-job-shop-problem/consola.webp" alt="Aplicação de consola" width="49%">
  <img src="https://luispereiralabs.com/assets/flexible-job-shop-problem/telemovel.webp" alt="Interface web no telemóvel" width="49%">
</p>

## Como funciona

O código em C usa listas ligadas para os trabalhos, máquinas e operações, uma tabela hash para os tempos de execução e uma matriz (máquinas × tempo) para o plano.

A proposta "Por tentativas", que costuma dar o melhor plano, é feita em 3 fases:

1. **Ordenar:** começa pelos trabalhos a que falta mais tempo para acabar.
2. **Escolher:** cada operação vai para a máquina que a acaba mais cedo, mesmo que não seja a mais rápida.
3. **Melhorar:** troca a ordem de uma operação de cada vez, até 20 000 vezes, e desfaz a troca se o plano ficar mais demorado.

A aplicação compara esta proposta com outras três, mais simples. Com o exemplo da carpintaria (6 produtos, 6 máquinas, 23 operações):

| Proposta | Como decide | Tempo total |
| :-- | :-- | --: |
| Produto a produto | Todas as operações de um produto antes de passar ao seguinte | 37 horas |
| Sempre a mais rápida | Uma operação de cada produto à vez, na máquina mais rápida, mesmo que seja preciso esperar por ela | 26 horas |
| Primeiro os demorados | Fases 1 e 2 | 22 horas |
| **Por tentativas** | Fases 1, 2 e 3 | **18 horas** |

> **Nota:** o mínimo teórico é de 15 horas. É um limite que nenhum plano consegue bater, e pode não ser possível atingi-lo. O método é uma heurística: dá um bom plano muito depressa, mas não garante o melhor de todos.

## Como executar

Clona o repositório:

```sh
git clone https://github.com/luispereira1999/fjsp.git
cd fjsp
```

### Interface web

Só precisas do [Docker](https://www.docker.com). O código C é compilado para WebAssembly e corre no browser.

```sh
docker compose up --build
```

Depois, abre http://localhost:8080.

Para obteres só os ficheiros do site, na pasta `dist`, prontos para qualquer alojamento:

```sh
docker build --target site --output dist .
```

### Aplicação de consola

Abre `fjsp.sln` no Visual Studio 2022 ou superior e executa o projeto.

## Estrutura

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

## Regras do código

- O código escreve-se em inglês, com variáveis em *camel case*. Os comentários são em português.
- Cada ficheiro começa com uma descrição.
- Todas as funcionalidades novas têm de ser testadas.
- A documentação da pasta `docs/` é gerada com o [Doxygen](https://www.doxygen.nl).

## Licença

Código disponível com a licença [MIT](LICENSE).
