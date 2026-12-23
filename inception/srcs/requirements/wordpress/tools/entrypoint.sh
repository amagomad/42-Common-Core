#!/bin/bash
set -e

mkdir -p /run/php

# If the volume is stale/incomplete, restore a valid WordPress tree.
if [ ! -f /var/www/html/wp-load.php ] || [ ! -d /var/www/html/wp-includes ]; then
  echo "[wp] WordPress core missing/incomplete -> syncing files"
  cp -a /usr/src/wordpress/* /var/www/html/
  chown -R www-data:www-data /var/www/html
else
  echo "[wp] Existing WordPress files detected"
fi

# Remove default landing pages from previous Apache/Nginx images.
rm -f /var/www/html/index.nginx-debian.html

DB_HOST="${WORDPRESS_DB_HOST:-mariadb}"
DB_NAME="${WORDPRESS_DB_NAME:-wordpress}"
DB_USER="${WORDPRESS_DB_USER:-wpuser}"
DB_PASSWORD=""

if [ -n "${WORDPRESS_DB_PASSWORD_FILE:-}" ] && [ -f "$WORDPRESS_DB_PASSWORD_FILE" ]; then
  DB_PASSWORD="$(cat "$WORDPRESS_DB_PASSWORD_FILE")"
elif [ -n "${WORDPRESS_DB_PASSWORD:-}" ]; then
  DB_PASSWORD="$WORDPRESS_DB_PASSWORD"
fi

if [ -z "$DB_PASSWORD" ]; then
  echo "[wp] Missing database password. Set WORDPRESS_DB_PASSWORD or WORDPRESS_DB_PASSWORD_FILE."
  exit 1
fi

WP_CONFIG="/var/www/html/wp-config.php"
if [ ! -f "$WP_CONFIG" ] && [ -f "/var/www/html/wp-config-sample.php" ]; then
  cp /var/www/html/wp-config-sample.php "$WP_CONFIG"
fi

if [ -f "$WP_CONFIG" ]; then
  esc_name="$(printf '%s' "$DB_NAME" | sed 's/[\\/&]/\\&/g')"
  esc_user="$(printf '%s' "$DB_USER" | sed 's/[\\/&]/\\&/g')"
  esc_pass="$(printf '%s' "$DB_PASSWORD" | sed 's/[\\/&]/\\&/g')"
  esc_host="$(printf '%s' "$DB_HOST" | sed 's/[\\/&]/\\&/g')"

  sed -i -E "s/define\\( *'DB_NAME', *'[^']*' *\\);/define( 'DB_NAME', '${esc_name}' );/" "$WP_CONFIG"
  sed -i -E "s/define\\( *'DB_USER', *'[^']*' *\\);/define( 'DB_USER', '${esc_user}' );/" "$WP_CONFIG"
  sed -i -E "s/define\\( *'DB_PASSWORD', *'[^']*' *\\);/define( 'DB_PASSWORD', '${esc_pass}' );/" "$WP_CONFIG"
  sed -i -E "s/define\\( *'DB_HOST', *'[^']*' *\\);/define( 'DB_HOST', '${esc_host}' );/" "$WP_CONFIG"
fi

for i in $(seq 1 60); do
  if php -r '
    $host = getenv("WORDPRESS_DB_HOST") ?: "mariadb";
    $db   = getenv("WORDPRESS_DB_NAME") ?: "wordpress";
    $user = getenv("WORDPRESS_DB_USER") ?: "wpuser";
    $pass = "";
    $passFile = getenv("WORDPRESS_DB_PASSWORD_FILE");
    if ($passFile && file_exists($passFile)) { $pass = trim(file_get_contents($passFile)); }
    elseif (getenv("WORDPRESS_DB_PASSWORD")) { $pass = getenv("WORDPRESS_DB_PASSWORD"); }
    mysqli_report(MYSQLI_REPORT_OFF);
    $mysqli = @new mysqli($host, $user, $pass, $db);
    if ($mysqli->connect_errno) { fwrite(STDERR, $mysqli->connect_error . PHP_EOL); exit(1); }
    $mysqli->close();
  '; then
    echo "[wp] Database connection OK"
    break
  fi
  if [ "$i" -eq 60 ]; then
    echo "[wp] Database connection failed after 60 retries"
    exit 1
  fi
  sleep 1
done

PHP_FPM_BIN="$(command -v php-fpm || true)"
if [ -z "$PHP_FPM_BIN" ]; then
  PHP_FPM_BIN="$(command -v php-fpm8.2 || true)"
fi
if [ -z "$PHP_FPM_BIN" ]; then
  PHP_FPM_BIN="$(find /usr/sbin -maxdepth 1 -type f -name 'php-fpm*' | head -n 1)"
fi
if [ -z "$PHP_FPM_BIN" ]; then
  echo "[wp] php-fpm binary not found"
  exit 1
fi

exec "$PHP_FPM_BIN" -F
