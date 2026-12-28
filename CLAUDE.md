# CLAUDE.md

Flexible Job Shop Problem: motor em C (listas ligadas e tabela hash) com duas entradas, a consola (`fjsp/main.c`) e a interface web (`fjsp/web.c` + `web/`). Trabalho académico de 2022, usado no portefólio.

## Regra principal

Segue a estrutura e o estilo do código que já existe, e muda só o que foi pedido. O commit e o push são do utilizador.

## Codificação dos ficheiros

- Os `.c` e os `.h` estão em **UTF-8 com BOM e CRLF**. Sem o BOM, o Visual Studio lê mal os acentos.
- Os `.csv` de `fjsp/text/` estão em **Windows-1252** no disco, porque a consola os mostra tal como são. O `.gitattributes` guarda-os no Git em UTF-8.
- `web/`, `README.md` e este ficheiro estão em UTF-8. O `web/js/index.js` faz a conversão entre as duas codificações.

## Estilo do C

- Código em inglês, comentários em português. Tabs, e chavetas sempre numa linha própria.
- Cada função tem um bloco Doxygen (`@brief`, `@param`, `@return`) e devolve `bool` quando só diz se funcionou.
- Sufixos nos nomes: `_AtList`, `_AtTable`, `_ByJob`, `_Text`, `_Binary`, `_Web`.
- Quem cria uma lista limpa-a com a função `clean...` respetiva.
- Uma função nova também entra no `lists.h` ou no `hashing.h`. Um ficheiro `.c` novo entra no `Dockerfile` e no `fjsp.vcxproj` (menos o `web.c`, que só compila com o Emscripten).

## Interface web

- As regras ficam no C. O JavaScript só chama as funções `_Web`, lê os `.csv` que elas guardam em memória e desenha.
- O `MAX_TIME`, o máximo de máquinas, o máximo de tentativas e os números das propostas estão no `data-types.h` e repetidos na página (`web/`).
- Na página, um trabalho é um produto, uma operação é um passo e os tempos são horas.
- `web/js/fjsp.js` é gerado pelo Docker, não existe no repositório.
- A demo do portefólio (https://luispereiralabs.com/projetos/flexible-job-shop-problem/) é uma cópia do site gerado (`dist`). Se o C ou a pasta `web/` mudarem, é preciso gerá-la outra vez e trocar os ficheiros em `projetos/flexible-job-shop-problem/`, no repositório luispereiralabs.

## Testar

- `docker compose up --build` e abrir http://localhost:8080.
- Com o exemplo da carpintaria (`fjsp/text/`), as quatro propostas demoram 37, 26, 22 e 18 horas. Se mudar, confirma que foi de propósito.
- O exemplo está em três sítios, que têm de ficar iguais: `fjsp/text/`, `fjsp/binary/` e as funções `_Example` (opção 1 da consola).
- Num plano válido, uma máquina só faz uma operação de cada vez e as operações de cada trabalho seguem a ordem.
- Não há compilador de C instalado neste computador. Para a consola, usa o `gcc` num contentor, com `-fexec-charset=CP1252` e `-fsanitize=address,undefined`.
