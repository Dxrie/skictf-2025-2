FROM ubuntu:20.04

ARG DEBIAN_FRONTEND=noninteractive

RUN apt-get update && \
    apt-get install -y xinetd gcc && \
    rm -rf /var/lib/apt/lists/*

RUN groupadd -r ctf && useradd -r -g ctf ctf

WORKDIR /app

COPY . .

RUN gcc vuln.c -o vuln -fstack-protector-all -fcf-protection=full \
    -Wl,-z,relro -Wl,-z,now -Wl,-z,noexecstack -O2 -Wall -Wextra -Wformat -Wformat-security

RUN chown root:ctf /app/vuln /app/start.sh && \
    chmod 750 /app/vuln /app/start.sh && \
    chown root:ctf /app/flag.txt && \
    chmod 440 /app/flag.txt && \
    rm -f Dockerfile docker-compose.yaml vuln.c ctf.xinetd

COPY ctf.xinetd /etc/xinetd.d/ctf

EXPOSE 1009

CMD ["/usr/sbin/xinetd", "-dontfork"]

