#!/bin/bash
set -e

start_mariadb() {
    mysqld --user=mysql --datadir=/var/lib/mysql --skip-networking=0 --port=3306 &
    MARIADB_PID=$!
}

wait_for_mariadb() {
    echo "MariaDB başlatılıyor..."
    until mysqladmin ping -h localhost --silent >/dev/null 2>&1; do
        sleep 1
    done
}

configure_mariadb() {
    if mysql -u root -p"${MYSQL_ROOT_PASSWORD}" 2>/dev/null <<-EOSQL
        ALTER USER 'root'@'localhost' IDENTIFIED BY '${MYSQL_ROOT_PASSWORD}';
        CREATE DATABASE IF NOT EXISTS ${MYSQL_DATABASE};
        CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
        GRANT ALL PRIVILEGES ON ${MYSQL_DATABASE}.* TO '${MYSQL_USER}'@'%';
        FLUSH PRIVILEGES;
EOSQL
    then
        return 0
    fi

    mysql -u root 2>/dev/null <<-EOSQL
        ALTER USER 'root'@'localhost' IDENTIFIED BY '${MYSQL_ROOT_PASSWORD}';
        CREATE DATABASE IF NOT EXISTS ${MYSQL_DATABASE};
        CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
        GRANT ALL PRIVILEGES ON ${MYSQL_DATABASE}.* TO '${MYSQL_USER}'@'%';
        FLUSH PRIVILEGES;
EOSQL
}

# Veritabanı daha önce kurulmuş mu kontrol et
if [ ! -d "/var/lib/mysql/mysql" ]; then
    echo "Veritabanı kuruluyor..."
    mysql_install_db --user=mysql --datadir=/var/lib/mysql
fi

start_mariadb
wait_for_mariadb
configure_mariadb

echo "MariaDB normal modda başlatılıyor..."
wait "$MARIADB_PID"
