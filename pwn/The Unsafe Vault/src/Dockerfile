FROM ubuntu:24.04

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y xinetd gcc && \
    rm -rf /var/lib/apt/lists/*

RUN groupadd -r ctf && \
    useradd -r -g ctf ctf

WORKDIR /app
COPY . .

COPY ctf.xinetd /etc/xinetd.d/ctf

RUN chown -R root:ctf /app && \
    chmod 440 /app/flag.txt && \
    chmod 750 /app/chall && \
    chmod 750 /app/start.sh && \
    rm Dockerfile docker-compose.yaml ctf.xinetd

EXPOSE 1002

CMD ["/usr/sbin/xinetd", "-dontfork"]
