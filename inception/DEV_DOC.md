# DEV_DOC

## Environment Setup From Scratch
Prerequisites:
- Ubuntu VM
- Docker Engine
- Docker Compose plugin
- Make

Project layout:
- `srcs/docker-compose.yml` for orchestration
- `srcs/requirements/*` for each service Dockerfile/config
- `secrets/` for DB password files
- host persistence path: `/home/<login>/data/`

Create required folders/secrets:
```bash
make prepare
```

## Build and Launch
Build images:
```bash
make build
```

Launch stack:
```bash
make up
```

Stop stack:
```bash
make down
```

Full cleanup:
```bash
make clean
```

## Useful Developer Commands
Containers status:
```bash
docker compose -f srcs/docker-compose.yml ps
```

Logs:
```bash
docker compose -f srcs/docker-compose.yml logs --tail=200
```

Recreate services after config change:
```bash
docker compose -f srcs/docker-compose.yml up -d --build --force-recreate
```

## Data Location and Persistence
Named volumes are mapped to:
- `/home/<login>/data/wordpress`
- `/home/<login>/data/mariadb`

This ensures WordPress content and database data persist across:
- container restart
- `docker compose down` / `up`
- VM reboot

Persistence check:
1. Edit WordPress content from admin panel.
2. Restart VM.
3. Run `make up`.
4. Confirm edited content is still present.
