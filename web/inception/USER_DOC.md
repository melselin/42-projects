# User Documentation - Inception WordPress Infrastructure

## 📋 Table of Contents
1. [Services Provided](#services-provided)
2. [Starting and Stopping the Project](#starting-and-stopping-the-project)
3. [Accessing the Website and Administration Panel](#accessing-the-website-and-administration-panel)
4. [Locating and Managing Credentials](#locate-and-manage-credentials) 
5. [Checking Services Status](#checking-services-status)

---

## Services Provided

This stack provides a complete WordPress website running in isolated Docker containers. Below is what each service does and how you interact with it:

| Service | What It Does | Do You Need to Access It? | How To Access |
|---------|--------------|---------------------------|----------------|
| **NGINX** | Web server that handles HTTPS requests, manages SSL certificates, and serves your website | No - runs automatically | Automatically runs in background |
| **WordPress** | Content Management System (CMS) for creating posts, pages, and managing website content | Yes - via web browser | `https://mwelfrin.42.fr` |
| **MariaDB** | Database that stores all your posts, pages, user information, and website settings | No - WordPress connects automatically | Runs in background (no direct access needed for normal use) |
| **Static Website (Bonus)** | Simple HTML/CSS showcase portfolio site | Yes - via web browser | `http://mwelfrin.42.fr:8080` |

### How They Work Together

Your Browser → NGINX (Port 443) → WordPress → MariaDB (Database)

  ↓

Your Website Content


**Important Notes:**
- 🔒 **Only port 443 is exposed** to the outside world for security
- 🌐 **Static website** runs separately on port 8080 (bonus)
- 💾 **All data persists** even after containers stop (saved in volumes)
- 🔄 **Services restart automatically** if they crash

---

## Starting and Stopping the Project

### Prerequisites
Before starting, ensure you have:
- ✅ Docker installed (`docker --version`)
- ✅ Docker Compose installed (`docker-compose --version`)
- ✅ Your user has Docker permissions (not requiring `sudo`)
- ✅ Port 443 is available on your machine (no other web server using it)
- ✅ `/etc/hosts` configured with `127.0.0.1 mwelfrin.42.fr`

### Navigation
First, navigate to the project directory:

cd ~/inception

## Available Commands

### Main Commands

| Command | What It Does | When To Use |
|---------|--------------|-------------|
| `make` or `make all` | Builds Docker images and starts all containers | First time setup or after `make clean` |
| `make build` | Builds Docker images only (without starting) | When you modified Dockerfiles but containers are stopped |
| `make up` | Starts existing containers | Normal daily start after `make down` |
| `make down` | Stops all containers gracefully | End of work session or before system shutdown |
| `make restart` | Restarts all containers (down + up) | After changing configuration files or `.env` |
| `make clean` | Removes containers, images, volumes AND deletes data | Complete reset (⚠️ backups your data first!) |
| `make re` | Cleans everything then rebuilds from scratch | When you want a completely fresh installation |

### Monitoring Commands

| Command | What It Does | When To Use |
|---------|--------------|-------------|
| `make status` | Shows running containers with their status | Quick health check before accessing website |
| `make logs` | Shows real-time logs from all services (Ctrl+C to exit) | Debugging issues or monitoring live activity |
| `make ps` | Shows all containers (including stopped ones) | When you need to see why a container isn't running |
| `make stats` | Shows CPU and Memory usage of running containers | Performance monitoring or troubleshooting slowness |
| `make volumes` | Lists all Docker volumes used by the project | Checking if volumes are properly created |
| `make network` | Inspects the Docker network configuration | Verifying container connectivity |

### Debugging Commands

| Command | What It Does | When To Use |
|---------|--------------|-------------|
| `make wp-shell` | Opens a bash shell inside WordPress container | Manual debugging or running WP-CLI commands |
| `make db-shell` | Opens a bash shell inside MariaDB container | Manual database debugging |
| `make db-cli` | Opens MySQL CLI connected to MariaDB | Running SQL queries directly |

### Bonus Commands

| Command | What It Does | When To Use |
|---------|--------------|-------------|
| `make bonus` | Builds and starts all bonus services | After completing mandatory part |
| `make build-bonus` | Builds bonus Docker images only | When you modified bonus Dockerfiles |
| `make up-bonus` | Starts bonus services only | When bonus services are stopped |

### Utility Commands

| Command | What It Does | When To Use |
|---------|--------------|-------------|
| `make backup` | Creates a tar.gz backup of WordPress data | Before doing `make clean` or major changes |
| `make help` | Shows all available commands with descriptions | When you forget what commands are available |

---


## Accessing the Website and Administration Panel

### Main Website (WordPress)

**URL:** `https://mwelfrin.42.fr` 

#### SSL Certificate Warning

Since the project uses a self-signed SSL certificate (not issued by a trusted authority), your browser will show a security warning. This is **NORMAL** for development environments.

**How to proceed by browser:**

| Browser | Instructions |
|---------|--------------|
| **Chrome/Edge** | Click `Advanced` → `Proceed to $(LOGIN).42.fr (unsafe)` |
| **Firefox** | Click `Advanced` → `Accept the Risk and Continue` |
| **Safari** | Click `Show Details` → `visit this website` |

> ⚠️ **Security Note:** In production, you would use a certificate from a trusted CA like Let's Encrypt. For this project, self-signed is acceptable.

### WordPress Administration Panel (WP-Admin)

**URL:** `https://mwelfrin.42.fr/wp-admin`

**What you can do in WP-Admin:**

| Feature | Description |
|---------|-------------|
| ✍️ **Posts** | Create, edit, and delete blog posts |
| 📄 **Pages** | Create and manage static pages (About, Contact, etc.) |
| 🖼️ **Media** | Upload images, videos, and documents |
| 👥 **Users** | Manage user accounts and permissions |
| 🎨 **Appearance** | Change themes, customize menus, add widgets |
| 🔌 **Plugins** | Install and manage WordPress plugins |
| ⚙️ **Settings** | Configure general website settings |

### Static Website (Bonus)

**URL:** `http://mwelfrin.42.fr:8080`

**Note:** The static site uses HTTP (not HTTPS) and runs on port 8080.

**What it is:** A simple HTML/CSS showcase/portfolio site independent of WordPress.

## Locate and Manage Credentials

### Where Credentials Are Stored

All sensitive information (passwords, usernames, database names, and API keys) is stored in the **`.env` file** located at:

```bash
~/inception/srcs/.env
```

⚠️ CRITICAL SECURITY NOTE:

This file is excluded from Git (via .gitignore)


## Credentials Overview

Here's what each credential does and who uses it:

| Variable | Purpose | Who Uses It | Can I Change It? |
|----------|---------|-------------|-------------------|
| `DOMAIN_NAME` | Your website domain | NGINX, WordPress | ⚠️ Requires rebuild |
| `MYSQL_ROOT_PASSWORD` | MariaDB admin password | Database administrator | ✅ Yes |
| `MYSQL_USER` | WordPress database username | WordPress container | ⚠️ Requires config update |
| `MYSQL_PASSWORD` | WordPress database password | WordPress container | ✅ Yes |
| `MYSQL_DATABASE` | Name of WordPress database | MariaDB container | ⚠️ Requires rebuild |
| `WP_ADMIN` | WordPress administrator username | You (to login) | ✅ Yes |
| `WP_ADMIN_PASSWORD` | WordPress administrator password | You (to login) | ✅ Yes |
| `WP_ADMIN_EMAIL` | Admin email address | WordPress | ✅ Yes |
| `WP_USER` | Regular WordPress user | Website visitors | ✅ Yes |
| `WP_USER_PASSWORD` | Regular user password | Registered users | ✅ Yes |
| `WP_USER_EMAIL` | Regular user email | WordPress | ✅ Yes |

## Viewing Credentials

### Method 1: Command Line (Quick View)

Navigate to your project directory and use these commands to view credentials:

```bash
# Navigate to project
cd ~/inception

# View entire .env file
cat srcs/.env
```

## Checking Services Status

### Quick Health Check

The fastest way to check if all services are running:

```bash
cd ~/inception
make status
````

### Expected Output

When you run `make status`, you should see output similar to this:

```bash
NAME                    IMAGE                 STATUS          PORTS
inception-nginx-1       inception-nginx       Up 2 minutes    0.0.0.0:443->443/tcp
inception-wordpress-1   inception-wordpress   Up 2 minutes    9000/tcp
inception-mariadb-1     inception-mariadb     Up 2 minutes    3306/tcp
```

## Understanding Container Status

| Status | Meaning | What To Do |
|--------|---------|------------|
| `Up X minutes` | ✅ Running normally | Nothing - everything is fine |
| `Up X seconds` | ✅ Just started | Wait a moment for services to initialize |
| `Up (health: starting)` | ⚠️ Starting up | Wait 30-60 seconds |
| `Restarting (X)` | ❌ Crashing repeatedly | Check logs immediately |
| `Exited (X)` | ❌ Stopped or failed | Run `make up` or check logs |
| `Created` | ⚠️ Built but not started | Run `make up` |

## Success Indicators by Service

### NGINX Success Indicators

| Test | Success Indicator |
|------|-------------------|
| HTTPS Connection | Returns WordPress HTML content |
| Port 443 | `LISTEN` state on `0.0.0.0:443` |
| Config Syntax | `configuration file test is successful` |
| SSL Certificate | `inception.crt` and `inception.key` exist |

### WordPress Success Indicators

| Test | Success Indicator |
|------|-------------------|
| PHP-FPM | Master process + at least 2 worker processes running |
| Database Connection | `Success: Database check completed` |
| WordPress Version | Version number displayed (e.g., `6.4.2`) |
| Users | At least 2 users (admin + regular user) |

### MariaDB Success Indicators

| Test | Success Indicator |
|------|-------------------|
| Database Process | `mariadbd` process is running |
| Database Connection | `mysqld is alive` |
| WordPress Database | `wordpress_db` exists in database list |
| WordPress Tables | `wp_users`, `wp_posts`, `wp_options` tables exist |

### Quick Success Check

```bash
# One-liner to check all services
make status && echo "✅ All containers running"

# Check NGINX
curl -k -s -o /dev/null -w "NGINX: %{http_code}\n" https://mwelfrin.42.fr

# Check WordPress
docker exec inception-wordpress-1 wp db check --allow-root 2>&1 | grep -q Success && echo "✅ WordPress: OK"

# Check MariaDB
docker exec inception-mariadb-1 mysqladmin ping -s && echo "✅ MariaDB: OK"
```

### Expected Healthy Output

When all services are running correctly, you should see the following outputs:

#### Container Status

Command:
$ make status

Output:
NAME                    STATUS
inception-nginx-1       Up 2 minutes
inception-wordpress-1   Up 2 minutes
inception-mariadb-1     Up 2 minutes

#### NGINX Test

Command:
$ curl -k https://mwelfrin.42.fr -o /dev/null -w "HTTP Status: %{http_code}\n"

Output:
HTTP Status: 200 OK

#### WordPress Test

Command:
$ docker exec inception-wordpress-1 wp db check --allow-root

Output:
Success: Database check completed.

#### MariaDB Test

Command:
$ docker exec inception-mariadb-1 mysqladmin ping

Output:
mysqld is alive

### Summary Table

| Service | Test Command | Expected Output |
|---------|--------------|-----------------|
| NGINX | curl -k https://mwelfrin.42.fr -I | HTTP/1.1 200 OK |
| WordPress | wp db check --allow-root | Success: Database check completed |
| MariaDB | mysqladmin ping | mysqld is alive |

### All Clear Indicator

Run all tests at once:

make status && \
curl -k -s -o /dev/null -w "HTTP: %{http_code}\n" https://mwelfrin.42.fr && \
docker exec inception-wordpress-1 wp db check --allow-root 2>&1 | grep Success && \
docker exec inception-mariadb-1 mysqladmin ping -s && echo "✅ ALL SERVICES HEALTHY"

Expected final output:

NAME                    STATUS
inception-nginx-1       Up 2 minutes
inception-wordpress-1   Up 2 minutes
inception-mariadb-1     Up 2 minutes
HTTP: 200 OK
Success: Database check completed.
mysqld is alive
✅ ALL SERVICES HEALTHY
