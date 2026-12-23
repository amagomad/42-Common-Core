*This project has been created as part of the 42 curriculum by amagomad*

## Description
This project sets up a small web infrastructure with Docker Compose for the 42 Inception project.

The stack contains:
- `nginx` as the only public entrypoint on HTTPS (`443`)
- `wordpress` with `php-fpm`
- `mariadb` as the database backend
- persistent volumes for WordPress files and MariaDB data
- one dedicated Docker network for inter-service communication

Main design choices:
- one service per container
- custom Dockerfiles for each service
- secrets mounted from files instead of hardcoding passwords in Dockerfiles
- host persistence under `/home/<login>/data/`

### Comparison notes
- Virtual Machines vs Docker:
  - VMs virtualize full OS instances and are heavier.
  - Docker isolates processes in containers and is lighter/faster for this use case.
- Secrets vs Environment Variables:
  - Environment variables are convenient but can leak in process/environment inspection.
  - Secrets files are better for sensitive values and avoid embedding credentials in images.
- Docker Network vs Host Network:
  - Docker bridge network isolates services and provides service-name DNS resolution.
  - Host network removes isolation and is forbidden by the subject.
- Docker Volumes vs Bind Mounts:
  - Volumes are managed by Docker and portable.
  - This project uses named volumes mapped to `/home/<login>/data/` to satisfy subject persistence requirements.

## Instructions
Prerequisites:
- Linux VM (Ubuntu for defense environment)
- Docker Engine + Docker Compose plugin
- Domain entry in `/etc/hosts` pointing `<login>.42.fr` to your VM IP (or `127.0.0.1` for local tests)

Basic usage:
```bash
make up
```

Stop services:
```bash
make down
```

Rebuild from scratch:
```bash
make build
make up
```

Cleanup:
```bash
make clean
```

Website:
- `https://amagomad.42.fr`
- Admin login: `https://amagomad.42.fr/wp-login.php`

## Resources
- Docker documentation: https://docs.docker.com/
- Docker Compose documentation: https://docs.docker.com/compose/
- NGINX documentation: https://nginx.org/en/docs/
- MariaDB documentation: https://mariadb.com/kb/en/documentation/
- WordPress documentation: https://wordpress.org/documentation/
- PHP-FPM documentation: https://www.php.net/manual/en/install.fpm.php

### AI usage
AI was used as a support tool for :
- documentation and understanding of Dockers and Docker Compose.
- Docker troubleshooting, wording docs, command suggestions.
