FROM debian:bullseye

RUN apt update -y && apt install -y nginx && \
    apt clean && rm -rf /var/lib/apt/lists/*

RUN mkdir -p /var/www/static

COPY index.html /var/www/static/
COPY conf/static.conf /etc/nginx/sites-available/static

RUN rm -rf /etc/nginx/sites-enabled/default && \
    ln -s /etc/nginx/sites-available/static /etc/nginx/sites-enabled/

EXPOSE 8080

CMD ["nginx", "-g", "daemon off;"]
