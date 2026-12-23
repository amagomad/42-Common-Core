DC = docker compose -f srcs/docker-compose.yml
LOGIN = $(or $(shell awk -F= '/^LOGIN=/{print $$2}' srcs/.env),$(shell whoami))

all: up
build:
	$(DC) build --no-cache
up: prepare
	$(DC) up -d --build
down:
	$(DC) down
prepare:
	mkdir -p /home/$(LOGIN)/data/mariadb /home/$(LOGIN)/data/wordpress
	@test -f secrets/db_root_password.txt || (echo "Missing secrets/db_root_password.txt"; exit 1)
	@test -f secrets/db_password.txt || (echo "Missing secrets/db_password.txt"; exit 1)
clean:
	$(DC) down -v
fclean: clean
	docker image prune -fa
	rm -rf secrets/*
re: fclean all
