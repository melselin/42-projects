# Developer Documentation - Inception Project

## Table of Contents

1. [Environment Setup from Scratch](#environment-setup-from-scratch)
2. [Building and Launching the Project](#building-and-launching-the-project)
3. [Managing Containers and Volumes](#managing-containers-and-volumes)
4. [Data Persistence and Storage](#data-persistence-and-storage)

---

## Environment Setup from Scratch

### Prerequisites

| Requirement | Version | Check Command |
|-------------|---------|---------------|
| Linux OS | Debian/Ubuntu recommended | uname -a |
| Docker | 20.10.x or higher | docker --version |
| Docker Compose | 2.x or higher | docker compose version |
| Make | 4.x or higher | make --version |
| Git | 2.x or higher | git --version |
| OpenSSL | 1.1.x or higher | openssl version |

### Step 1: Install Docker

**Ubuntu/Debian:**

sudo apt update
sudo apt install -y ca-certificates curl
sudo install -m 0755 -d /etc/apt/keyrings
sudo curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc
sudo chmod a+r /etc/apt/keyrings/docker.asc

echo "deb [arch=$(dpkg --print-architecture) signed-by=/etc/apt/keyrings/docker.asc] https://download.docker.com/linux/ubuntu $(. /etc/os-release && echo "$VERSION_CODENAME") stable" | sudo tee /etc/apt/sources.list.d/docker.list > /dev/null

sudo apt update
sudo apt install -y docker-ce docker-ce-cli containerd.io docker-buildx-plugin docker-compose-plugin

**Add user to docker group (avoid sudo):**

sudo usermod -aG docker $USER
newgrp docker

### Step 2: Verify Docker Installation

Command: docker --version
Expected output: Docker version 24.0.x or higher

Command: docker compose version
Expected output: Docker Compose version v2.20.x or higher

### Step 3: Clone the Repository

git clone <repository-url> inception
cd inception

### Step 4: Configure Environment Variables

Create the .env file in srcs/ directory:

cd srcs
cp .env.example .env 2>/dev/null || touch .env

**Required .env variables:**

| Variable | Example Value | Description |
|----------|---------------|-------------|
| DOMAIN_NAME | mwelfrin.42.fr | Your 42 login followed by .42.fr |
| MYSQL_ROOT_PASSWORD | change_me | MariaDB root password |
| MYSQL_USER | wp_user | WordPress database username |
| MYSQL_PASSWORD | change_me | WordPress database password |
| MYSQL_DATABASE | wordpress_db | Name of WordPress database |
| WP_ADMIN | mwelfrin_admin | WordPress admin username (no "admin" keyword) |
| WP_ADMIN_PASSWORD | change_me | WordPress admin password |
| WP_ADMIN_EMAIL | admin@mwelfrin.42.fr | WordPress admin email |
| WP_USER | mwelfrin_user | Regular WordPress user |
| WP_USER_PASSWORD | change_me | Regular user password |
| WP_USER_EMAIL | user@example.com | Regular user email |

**Example .env file content:**

DOMAIN_NAME=mwelfrin.42.fr

MYSQL_ROOT_PASSWORD=change_me
MYSQL_USER=wp_mwelfrin
MYSQL_PASSWORD=change_me
MYSQL_DATABASE=wordpress_db

WP_ADMIN=mwelfrin_yonetici
WP_ADMIN_PASSWORD=change_me
WP_ADMIN_EMAIL=admin@mwelfrin.42.fr

WP_USER=mwelfrin_ziyaretci
WP_USER_PASSWORD=change_me
WP_USER_EMAIL=visitor@example.com

### Step 5: Configure Hosts File

Add your domain to /etc/hosts:

sudo nano /etc/hosts

Add this line (replace mwelfrin with your login):

127.0.0.1   mwelfrin.42.fr

### Step 6: Create Data Directories

Create persistent storage directories:

mkdir -p /home/$USER/data/wordpress
mkdir -p /home/$USER/data/mariadb

**Note:** Replace $USER with your actual username or the directory path will be /home/login/data/ as required by the project.

### Step 7: Update Makefile Login Variable

Edit the Makefile and change the LOGIN variable:

LOGIN := mwelfrin  # Change to your 42 login

---

## Building and Launching the Project

### Makefile Commands Overview

| Command | Action |
|---------|--------|
| make or make all | Build images and start all containers |
| make build | Build Docker images only |
| make up | Start containers |
| make down | Stop containers |
| make restart | Restart containers |
| make clean | Remove containers, images, volumes and data |
| make re | Clean and rebuild from scratch |
| make status | Show container status |
| make logs | Show real-time logs |
| make help | Show all available commands |

### First Time Build

To build and start the project for the first time:

cd ~/inception
make

**What happens during build:**

| Step | Action |
|------|--------|
| 1 | Creates data directories in /home/login/data/ |
| 2 | Builds NGINX Docker image from Dockerfile |
| 3 | Builds WordPress Docker image from Dockerfile |
| 4 | Builds MariaDB Docker image from Dockerfile |
| 5 | Creates Docker network "inception" |
| 6 | Creates named volumes for persistent storage |
| 7 | Starts NGINX container (port 443) |
| 8 | Starts WordPress container (port 9000 internal) |
| 9 | Starts MariaDB container (port 3306 internal) |

### Build Process Details

**NGINX Build:**
- Base image: debian:bullseye
- Installs: nginx, openssl
- Generates self-signed SSL certificate
- Copies custom nginx.conf
- Exposes port 443

**WordPress Build:**
- Base image: debian:bullseye
- Installs: php7.4, php7.4-fpm, php7.4-mysql, mariadb-client, wget
- Downloads WordPress latest.tar.gz
- Copies entrypoint script
- Runs setup script to configure wp-config.php

**MariaDB Build:**
- Base image: debian:bullseye
- Installs: mariadb-server
- Copies entrypoint script
- Creates database and users on first run

### Starting After Shutdown

If containers are stopped but not removed:

make up

### Stopping the Project

make down

### Complete Reset

To remove everything and start fresh:

make clean
make all

**Warning:** This deletes all WordPress content and database data.

---

## Managing Containers and Volumes

### Container Management Commands

| Task | Command |
|------|---------|
| Check running containers | make status |
| View all containers (including stopped) | docker ps -a |
| Stop all containers | make down |
| Start all containers | make up |
| Restart all containers | make restart |
| Stop a specific container | docker stop inception-nginx-1 |
| Start a specific container | docker start inception-nginx-1 |
| Restart a specific container | docker restart inception-nginx-1 |

### Container Shell Access

| Container | Access Command |
|-----------|----------------|
| NGINX | docker exec -it inception-nginx-1 sh |
| WordPress | docker exec -it inception-wordpress-1 bash |
| MariaDB | docker exec -it inception-mariadb-1 bash |

### Volume Management

**List all volumes:**

docker volume ls

**Expected volumes:**

local   inception_wordpress_data
local   inception_mariadb_data

**Inspect a volume:**

docker volume inspect inception_wordpress_data

**Volume details output:**

[
    {
        "CreatedAt": "2024-01-15T10:00:00Z",
        "Driver": "local",
        "Labels": null,
        "Mountpoint": "/var/lib/docker/volumes/inception_wordpress_data/_data",
        "Name": "inception_wordpress_data",
        "Options": {
            "device": "/home/mwelfrin/data/wordpress",
            "o": "bind",
            "type": "none"
        },
        "Scope": "local"
    }
]

**Remove a volume:**

docker volume rm inception_wordpress_data

**Note:** Volumes are automatically removed with make clean.

### Network Management

**List networks:**

docker network ls

**Inspect inception network:**

docker network inspect inception

**Expected network details:**

{
    "Name": "inception",
    "Driver": "bridge",
    "Scope": "local",
    "Containers": {
        "inception-nginx-1": {...},
        "inception-wordpress-1": {...},
        "inception-mariadb-1": {...}
    }
}

### Logs Management

| Task | Command |
|------|---------|
| View all logs | make logs |
| View NGINX logs | docker compose logs nginx |
| View WordPress logs | docker compose logs wordpress |
| View MariaDB logs | docker compose logs mariadb |
| View last 50 lines | docker compose logs --tail 50 |
| View with timestamps | docker compose logs -t |

### Resource Monitoring

| Task | Command |
|------|---------|
| Container stats (one-time) | docker stats --no-stream |
| Container stats (live) | docker stats |
| Disk usage | docker system df |
| Container details | docker inspect inception-nginx-1 |

---

## Data Persistence and Storage

### Where Data Is Stored

| Data Type | Host Path | Container Path | Volume Name |
|-----------|-----------|----------------|-------------|
| WordPress files | /home/mwelfrin/data/wordpress | /var/www/html | wordpress_data |
| MariaDB data | /home/mwelfrin/data/mariadb | /var/lib/mysql | mariadb_data |


### How Persistence Works

**WordPress Volume:**
- Host: /home/mwelfrin/data/wordpress
- Container: /var/www/html
- Contains: WordPress core files, themes, plugins, uploads

**MariaDB Volume:**
- Host: /home/mwelfrin/data/mariadb
- Container: /var/lib/mysql
- Contains: Database files, tables, indexes, logs

### Volume Mount Configuration in docker-compose.yml

volumes:
  wordpress_data:
    driver_opts:
      type: none
      o: bind
      device: /home/mwelfrin/data/wordpress

  mariadb_data:
    driver_opts:
      type: none
      o: bind
      device: /home/mwelfrin/data/mariadb

### Data Backup Procedures

**Backup WordPress files:**

tar -czf wordpress-backup.tar.gz /home/mwelfrin/data/wordpress

**Backup MariaDB database:**

docker exec inception-mariadb-1 mysqldump -u root -p wordpress_db > db-backup.sql

**Backup both with one command:**

tar -czf inception-backup-$(date +%Y%m%d).tar.gz \
  /home/mwelfrin/data/wordpress \
  /home/mwelfrin/data/mariadb

### Data Restore Procedures

**Restore WordPress files:**

rm -rf /home/mwelfrin/data/wordpress/*
tar -xzf wordpress-backup.tar.gz -C /

**Restore MariaDB database:**

docker exec -i inception-mariadb-1 mysql -u root -p wordpress_db < db-backup.sql

### Data Persistence Testing

To verify data persists after container removal:

1. Create a test post in WordPress
2. Run make down
3. Run make up
4. Check if the test post still exists

**Expected result:** The post should still be present because data is stored in named volumes.

### Volume Backup Script Example

#!/bin/bash
# save as backup.sh

DATE=$(date +%Y%m%d_%H%M%S)
BACKUP_DIR="/home/mwelfrin/backups"
LOGIN="mwelfrin"

mkdir -p $BACKUP_DIR

# Backup WordPress files
tar -czf $BACKUP_DIR/wordpress_$DATE.tar.gz /home/$LOGIN/data/wordpress

# Backup database
docker exec inception-mariadb-1 mysqldump -u root -p$MYSQL_ROOT_PASSWORD wordpress_db > $BACKUP_DIR/database_$DATE.sql

echo "Backup completed: $BACKUP_DIR/inception_backup_$DATE.tar.gz"

### Data Directory Structure

**Expected structure after successful build:**
<pre style="font-family: monospace; line-height: 1.2;">
<code>
/home/mwelfrin/data/
├── wordpress/
│   ├── wp-config.php
│   ├── wp-content/
│   │   ├── themes/
│   │   ├── plugins/
│   │   └── uploads/
│   ├── wp-includes/
│   └── ...
└── mariadb/
    ├── ibdata1
    ├── ib_logfile0
    ├── ib_logfile1
    ├── wordpress_db/
    │   ├── wp_posts.ibd
    │   ├── wp_users.ibd
    │   └── ...
    └── ...

</code>
</pre>
    
---



## Troubleshooting for Developers

### Common Build Issues

| Issue | Solution |
|-------|----------|
| Permission denied on /home/login/data | Run sudo chown -R $USER:$USER /home/$USER/data |
| Port 443 already in use | Stop host nginx: sudo systemctl stop nginx |
| Docker daemon not running | Start docker: sudo systemctl start docker |
| Network conflict | Remove old network: docker network rm inception |
| Volume mount error | Check paths in docker-compose.yml |

### Debug Mode

To run containers with verbose logging:

docker compose -f srcs/docker-compose.yml up --debug

### Checking Container Files

**List files in WordPress container:**

docker exec inception-wordpress-1 ls -la /var/www/html/wordpress

**Check PHP configuration:**

docker exec inception-wordpress-1 php -i | grep -i "extension"

**Check MariaDB configuration:**

docker exec inception-mariadb-1 cat /etc/mysql/mariadb.conf.d/50-server.cnf

### Environment Variable Verification

**Check environment variables in container:**

docker exec inception-wordpress-1 env | grep -E "(MYSQL|WP_)"
docker exec inception-mariadb-1 env | grep MYSQL

---

## Quick Reference for Developers

### Project Structure Reminder
<pre style="font-family: monospace; line-height: 1.2;">
<code>
inception/
├── Makefile
├── README.md
├── USER_DOC.md
├── DEV_DOC.md
└── srcs/
    ├── docker-compose.yml
    ├── .env
    ├── .env.example
    └── requirements/
        ├── nginx/
        │   ├── Dockerfile
        │   └── conf/
        │       └── nginx.conf
        ├── wordpress/
        │   ├── Dockerfile
        │   ├── conf/
        │   │   └── www.conf
        │   └── tools/
        │       └── entrypoint.sh
        └── mariadb/
            ├── Dockerfile
            ├── conf/
            │   └── 50-server.cnf
            └── tools/
                └── entrypoint.sh

</code>
</pre>

### Port Mapping Summary

| Service | Container Port | Host Port | External Access |
|---------|---------------|-----------|-----------------|
| NGINX | 443 | 443 | Yes (HTTPS) |
| WordPress | 9000 | None | No (internal) |
| MariaDB | 3306 | None | No (internal) |

### Network Configuration

| Setting | Value |
|---------|-------|
| Network name | inception |
| Driver | bridge |
| Internal communication | Container names as hostnames |

### Volume Configuration

| Volume | Host Path | Container Path |
|--------|-----------|----------------|
| wordpress_data | /home/login/data/wordpress | /var/www/html |
| mariadb_data | /home/login/data/mariadb | /var/lib/mysql |

---

## Validation Checklist for Developers

Before submitting, verify:

- [ ] All Dockerfiles use Debian bullseye (penultimate stable)
- [ ] No "latest" tags used in any Dockerfile
- [ ] No passwords hardcoded in Dockerfiles
- [ ] .env file exists in srcs/ directory
- [ ] .env is in .gitignore
- [ ] Makefile is at root directory
- [ ] make command builds and starts all containers
- [ ] All 3 containers are running after make up
- [ ] Volumes are named volumes (not bind mounts)
- [ ] Volumes store data in /home/login/data/
- [ ] Docker network "inception" exists
- [ ] No network: host or --link used
- [ ] No infinite loop commands (tail -f, sleep infinity, etc.)
- [ ] NGINX uses TLSv1.2 or TLSv1.3 only
- [ ] NGINX is the only entrypoint on port 443
- [ ] WordPress container has no nginx
- [ ] MariaDB container has no nginx
- [ ] WordPress has 2 users (admin + regular)
- [ ] Admin username contains no "admin" keyword
- [ ] Containers restart on crash (restart: always)

---

*Documentation version: 1.0 | For Inception project at 42*
