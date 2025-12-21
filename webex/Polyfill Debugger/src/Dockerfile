FROM node:22-alpine

WORKDIR /app
ENV NODE_ENV=production
ENV NEXT_TELEMETRY_DISABLED=1

COPY package*.json ./

RUN npm install

COPY . .

RUN npm run build

RUN echo "SKICTF{w0w_t4k3_4_l00k_4t_CVE-2025-55182}" > /flag.txt && \
    chown root:root /flag.txt && \
    chmod 444 /flag.txt

RUN chown -R root:root /app

RUN chmod -R 555 /app

USER node

EXPOSE 12000

CMD ["npm", "start"]
