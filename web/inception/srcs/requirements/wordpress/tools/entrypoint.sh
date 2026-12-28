#!/bin/bash
set -e

# MariaDB bekleniyor
echo "MariaDB bekleniyor..."
for i in {1..120}; do
    if mysqladmin ping -h mariadb -u ${MYSQL_USER} -p${MYSQL_PASSWORD} --silent 2>/dev/null; then
        echo "MariaDB hazır!"
        break
    fi
    echo "Bekleniyor... ($i/120)"
    sleep 1
done

if ! mysqladmin ping -h mariadb -u ${MYSQL_USER} -p${MYSQL_PASSWORD} --silent 2>/dev/null; then
    echo "MariaDB zaman aşımına uğradı."
    exit 1
fi

# wp-config.php yoksa oluştur
if [ ! -f /var/www/wordpress/wp-config.php ]; then
    echo "wp-config.php oluşturuluyor..."
    wp config create --path=/var/www/wordpress \
        --dbname=${MYSQL_DATABASE} \
        --dbuser=${MYSQL_USER} \
        --dbpass=${MYSQL_PASSWORD} \
        --dbhost=mariadb:3306 \
        --allow-root
fi

# WordPress kurulu değilse yükle
if ! wp core is-installed --path=/var/www/wordpress --allow-root 2>/dev/null; then
    echo "WordPress kuruluyor..."
    wp core install --path=/var/www/wordpress \
        --url=${DOMAIN_NAME} \
        --title="Inception" \
        --admin_user=${WP_ADMIN} \
        --admin_password=${WP_ADMIN_PASSWORD} \
        --admin_email=${WP_ADMIN_EMAIL} \
        --allow-root
fi

# PHP-FPM için gerekli dizin
mkdir -p /run/php

# PHP-FPM'ı başlat
echo "PHP-FPM başlatılıyor..."
exec /usr/sbin/php-fpm7.4 -F
