# **************************************************************************** #
#                                 Makefile                                     #
# **************************************************************************** #

# Variables
LOGIN := mwelfrin
DOCKER_COMPOSE := docker compose -f ./srcs/docker-compose.yml
DATA_PATH := /home/$(LOGIN)/data

# Colors (optional, emojisiz versiyon)
RED := \033[0;31m
GREEN := \033[0;32m
YELLOW := \033[1;33m
NC := \033[0m

# **************************************************************************** #
#                                 Mandatory                                    #
# **************************************************************************** #

all: build up
	@echo "$(GREEN)[OK] Inception project is fully running$(NC)"
	@echo "Website: https://$(LOGIN).42.fr"

build:
	mkdir -p $(DATA_PATH)/wordpress
	mkdir -p $(DATA_PATH)/mariadb
	@echo "$(GREEN)[BUILD] Building Docker images...$(NC)"
	$(DOCKER_COMPOSE) build

up:
	@echo "$(GREEN)[START] Starting containers...$(NC)"
	$(DOCKER_COMPOSE) up -d
	@echo "$(GREEN)[OK] Containers are running$(NC)"

down:
	@echo "$(YELLOW)[STOP] Stopping containers...$(NC)"
	$(DOCKER_COMPOSE) down
	@echo "$(GREEN)[OK] Containers stopped$(NC)"

restart: down up

status:
	@echo "$(GREEN)[STATUS] Container status:$(NC)"
	cd srcs && docker compose ps

logs:
	@echo "$(GREEN)[LOGS] Showing logs (Ctrl+C to exit):$(NC)"
	cd srcs && docker compose logs -f

clean: down
	@echo "$(YELLOW)[CLEAN] Removing containers and images...$(NC)"
	$(DOCKER_COMPOSE) down --rmi all
	@echo "$(GREEN)[OK] Clean complete$(NC)"

fclean: clean
	@echo "$(YELLOW)[CLEAN] Removing volumes...$(NC)"
	sudo -v
	$(DOCKER_COMPOSE) down --volumes --rmi all
	@echo "$(YELLOW)[CLEAN] Removing host data directories...$(NC)"
	sudo rm -rf $(DATA_PATH)
	@echo "$(GREEN)[OK] Full clean complete$(NC)"

re: fclean all
	sudo -v
	@echo "$(GREEN)[OK] Rebuild complete$(NC)"

# **************************************************************************** #
#                                   Bonus                                      #
# **************************************************************************** #

bonus:
	@echo "$(GREEN)[BONUS] Building bonus services...$(NC)"
	mkdir -p $(DATA_PATH)/static_website
	$(DOCKER_COMPOSE) --profile bonus build
	$(DOCKER_COMPOSE) --profile bonus up -d
	@echo "$(GREEN)[OK] Bonus services running$(NC)"
	@echo "Static website: http://$(LOGIN).42.fr:8080"

# **************************************************************************** #
#                                  Utilities                                   #
# **************************************************************************** #

ps:
	docker ps -a

stats:
	@echo "$(GREEN)[STATS] Resource usage:$(NC)"
	docker stats --no-stream

volumes:
	@echo "$(GREEN)[VOLUMES] Docker volumes:$(NC)"
	docker volume ls | grep inception || echo "No inception volumes found"

network:
	@echo "$(GREEN)[NETWORK] Docker network:$(NC)"
	docker network inspect inception 2>/dev/null || echo "Network not found"

wp-shell:
	docker exec -it inception-wordpress-1 bash

db-shell:
	docker exec -it inception-mariadb-1 bash

db-cli:
	docker exec -it inception-mariadb-1 mysql -u root -p

backup:
	@echo "$(GREEN)[BACKUP] Creating backup...$(NC)"
	mkdir -p $(DATA_PATH)/../backups
	tar -czf $(DATA_PATH)/../backups/backup_$(shell date +%Y%m%d_%H%M%S).tar.gz $(DATA_PATH) 2>/dev/null || echo "No data to backup"
	@echo "$(GREEN)[OK] Backup complete$(NC)"

help:
	@echo "============================================================"
	@echo "     INCEPTION PROJECT MAKEFILE"
	@echo "============================================================"
	@echo ""
	@echo "[MAIN COMMANDS]"
	@echo "  make, make all  - Build and start all containers"
	@echo "  make build      - Build Docker images only"
	@echo "  make up         - Start containers"
	@echo "  make down       - Stop containers"
	@echo "  make restart    - Restart containers"
	@echo "  make clean      - Remove containers and images (preserves data)"
	@echo "  make fclean     - Remove containers, images, and volumes"
	@echo "  make re         - Full rebuild from scratch"
	@echo ""
	@echo "[MONITORING]"
	@echo "  make status     - Show container status"
	@echo "  make logs       - Show real-time logs"
	@echo "  make ps         - Show all containers"
	@echo "  make stats      - Show CPU/Memory usage"
	@echo ""
	@echo "[DEBUGGING]"
	@echo "  make volumes    - List Docker volumes"
	@echo "  make network    - Inspect Docker network"
	@echo "  make wp-shell   - Access WordPress container"
	@echo "  make db-shell   - Access MariaDB container"
	@echo "  make db-cli     - MariaDB command line"
	@echo ""
	@echo "[BONUS]"
	@echo "  make bonus      - Build and start bonus services"
	@echo ""
	@echo "[UTILITIES]"
	@echo "  make backup     - Backup WordPress data"
	@echo "  make help       - Show this menu"
	@echo ""
	@echo "Current LOGIN = $(LOGIN)"
	@echo "Data path = $(DATA_PATH)"

# **************************************************************************** #
#                                 PHONY                                       #
# **************************************************************************** #

.PHONY: all build up down restart status logs clean fclean re \
        bonus \
        ps stats volumes network wp-shell db-shell db-cli backup help
