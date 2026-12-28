FROM debian:bullseye

# SSL ve Nginx kurulumu
RUN apt update -y && apt upgrade -y && \
    apt install -y nginx openssl && \
    apt clean && \
    rm -rf /var/lib/apt/lists/*

# SSL sertifikaları oluştur
RUN mkdir -p /etc/nginx/ssl && \
    openssl req -x509 -nodes -days 365 -newkey rsa:2048 \
    -keyout /etc/nginx/ssl/inception.key \
    -out /etc/nginx/ssl/inception.crt \
    -subj "/C=TR/ST=Istanbul/L=Istanbul/O=42/OU=Inception/CN=login.42.fr"

# Nginx config dosyasını kopyala
COPY conf/nginx.conf /etc/nginx/sites-available/default

# Gereksiz default config'i kaldır ve sembolik link oluştur
RUN rm -rf /etc/nginx/sites-enabled/default && \
    ln -s /etc/nginx/sites-available/default /etc/nginx/sites-enabled/

EXPOSE 443

CMD ["nginx", "-g", "daemon off;"]
