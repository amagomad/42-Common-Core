# USER_DOC

## What Services Are Provided
- HTTPS web entrypoint via NGINX on port `443`
- WordPress application (PHP-FPM backend)
- MariaDB database for WordPress

## Start / Stop
Start the full stack:
```bash
make up
```

Stop containers:
```bash
make down
```

## Access the Website and Admin Panel
- Public site: `https://amagomad.42.fr`
- WordPress login page: `https://amagomad.42.fr/wp-login.php`
- WordPress admin panel: `https://amagomad.42.fr/wp-admin/`

If browser DNS is not configured, add the domain in `/etc/hosts` first.

## Credentials Management
- Database secret files are stored in:
  - `secrets/db_password.txt`
  - `secrets/db_root_password.txt`
- WordPress users are managed from:
  - `Users > All Users` in the WordPress admin panel

Important project rule:
- Admin username must not contain `admin` or `administrator`.

## Basic Health Checks
Check containers:
```bash
docker compose -f srcs/docker-compose.yml ps
```

Check logs:
```bash
docker compose -f srcs/docker-compose.yml logs --tail=100
```

Check HTTPS only:
- `https://amagomad.42.fr` must work.
- `http://amagomad.42.fr` must not provide the expected website behavior for evaluation.
