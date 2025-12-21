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

RUN gcc vuln.c -o vuln -fstack-protector -Wl,-z,relro,-z,now && \
    chown -R root:ctf /app && \
    chmod 440 /app/flag.txt && \
    chmod 750 /app/vuln && \
    chmod 750 /app/start.sh && \
    rm vuln.c Dockerfile docker-compose.yaml ctf.xinetd

EXPOSE 1004

CMD ["/usr/sbin/xinetd", "-dontfork"]
