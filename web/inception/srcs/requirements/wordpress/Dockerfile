FROM debian:bullseye

# PHP-FPM ve gerekli extension'lar
RUN apt update -y && apt upgrade -y && \
    apt install -y php7.4-fpm php7.4-mysql php7.4-curl php7.4-xml \
    php7.4-mbstring php7.4-zip php7.4-gd wget unzip mariadb-client && \
    apt clean && \
    rm -rf /var/lib/apt/lists/*

# WordPress indir
RUN wget https://wordpress.org/latest.zip && \
    unzip latest.zip -d /var/www/ && \
    rm latest.zip && \
    chown -R www-data:www-data /var/www/wordpress

# WP-CLI kur
RUN wget https://raw.githubusercontent.com/wp-cli/builds/gh-pages/phar/wp-cli.phar && \
    chmod +x wp-cli.phar && \
    mv wp-cli.phar /usr/local/bin/wp

# PHP-FPM pool config
COPY conf/www.conf /etc/php/7.4/fpm/pool.d/www.conf

# Entrypoint script
COPY tools/entrypoint.sh /entrypoint.sh
RUN chmod +x /entrypoint.sh

EXPOSE 9000

ENTRYPOINT ["/entrypoint.sh"]
