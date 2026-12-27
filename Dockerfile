# 1. compilar o código C para WebAssembly
FROM emscripten/emsdk:4.0.10 AS build
WORKDIR /src
COPY fjsp/ .
RUN mkdir /out && emcc web.c executions.c jobs.c machines.c operations.c plan.c utils.c work-plans.c \
	-std=gnu17 -O2 -Wall -Wno-unknown-pragmas \
	-sSINGLE_FILE -sMODULARIZE -sEXPORT_NAME=createFjsp -sENVIRONMENT=web,node \
	-sEXPORTED_RUNTIME_METHODS=ccall,FS -sFORCE_FILESYSTEM \
	--embed-file text@/text \
	-o /out/fjsp.js

# 2. só os ficheiros do site, para publicar noutro sítio:
#    docker build --target site --output dist .
FROM scratch AS site
COPY web/ /
COPY --from=build /out/fjsp.js /js/fjsp.js

# 3. servir o site
FROM nginx:alpine
# o browser confirma sempre se há uma versão nova, em vez de mostrar a que guardou
RUN echo "add_header Cache-Control no-cache;" > /etc/nginx/conf.d/cache.conf
COPY --from=site / /usr/share/nginx/html/
