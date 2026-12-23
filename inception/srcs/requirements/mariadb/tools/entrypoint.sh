#!/bin/sh
set -eu

if [ -n "${MYSQL_ROOT_PASSWORD_FILE:-}" ] && [ -f "$MYSQL_ROOT_PASSWORD_FILE" ]; then
  MYSQL_ROOT_PASSWORD="$(cat "$MYSQL_ROOT_PASSWORD_FILE")"
fi
if [ -n "${MYSQL_PASSWORD_FILE:-}" ] && [ -f "$MYSQL_PASSWORD_FILE" ]; then
  MYSQL_PASSWORD="$(cat "$MYSQL_PASSWORD_FILE")"
fi

: "${MYSQL_DATABASE:=wordpress}"
: "${MYSQL_USER:=wp_user}"
: "${MYSQL_PASSWORD:=wp_pass}"
: "${MYSQL_ROOT_PASSWORD:=rootpass}"

mkdir -p /run/mysqld
chown -R mysql:mysql /run/mysqld /var/lib/mysql

if [ ! -d "/var/lib/mysql/mysql" ]; then
  echo "[mariadb] Initialisation du datadir..."
  mariadb-install-db --user=mysql --datadir=/var/lib/mysql --skip-test-db >/dev/null
fi

mysqld --user=mysql --datadir=/var/lib/mysql --skip-networking &
pid="$!"

ROOT_AUTH=""
for i in $(seq 1 60); do
  if mariadb -uroot -p"${MYSQL_ROOT_PASSWORD}" --socket=/run/mysqld/mysqld.sock -e "SELECT 1" >/dev/null 2>&1; then
    ROOT_AUTH="password"
    break
  fi
  if mariadb -uroot --socket=/run/mysqld/mysqld.sock -e "SELECT 1" >/dev/null 2>&1; then
    ROOT_AUTH="nopass"
    break
  fi
  sleep 1
done

if [ -z "$ROOT_AUTH" ]; then
  echo "[mariadb] ERROR: impossible de s'authentifier en root pour le bootstrap."
  kill "$pid"; wait "$pid" 2>/dev/null || true
  exit 1
fi

echo "[mariadb] Synchronisation DB/utilisateur..."
if [ "$ROOT_AUTH" = "password" ]; then
  mariadb -uroot -p"${MYSQL_ROOT_PASSWORD}" --socket=/run/mysqld/mysqld.sock <<-SQL
    ALTER USER 'root'@'localhost' IDENTIFIED BY '${MYSQL_ROOT_PASSWORD}';
    CREATE DATABASE IF NOT EXISTS \`${MYSQL_DATABASE}\` CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
    DELETE FROM mysql.global_priv WHERE User='${MYSQL_USER}' AND Host NOT IN ('%', 'localhost');
    CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
    CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'localhost' IDENTIFIED BY '${MYSQL_PASSWORD}';
    ALTER USER '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
    ALTER USER '${MYSQL_USER}'@'localhost' IDENTIFIED BY '${MYSQL_PASSWORD}';
    GRANT ALL PRIVILEGES ON \`${MYSQL_DATABASE}\`.* TO '${MYSQL_USER}'@'%';
    GRANT ALL PRIVILEGES ON \`${MYSQL_DATABASE}\`.* TO '${MYSQL_USER}'@'localhost';
    FLUSH PRIVILEGES;
SQL
else
  mariadb -uroot --socket=/run/mysqld/mysqld.sock <<-SQL
    ALTER USER 'root'@'localhost' IDENTIFIED BY '${MYSQL_ROOT_PASSWORD}';
    CREATE DATABASE IF NOT EXISTS \`${MYSQL_DATABASE}\` CHARACTER SET utf8mb4 COLLATE utf8mb4_unicode_ci;
    DELETE FROM mysql.global_priv WHERE User='${MYSQL_USER}' AND Host NOT IN ('%', 'localhost');
    CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
    CREATE USER IF NOT EXISTS '${MYSQL_USER}'@'localhost' IDENTIFIED BY '${MYSQL_PASSWORD}';
    ALTER USER '${MYSQL_USER}'@'%' IDENTIFIED BY '${MYSQL_PASSWORD}';
    ALTER USER '${MYSQL_USER}'@'localhost' IDENTIFIED BY '${MYSQL_PASSWORD}';
    GRANT ALL PRIVILEGES ON \`${MYSQL_DATABASE}\`.* TO '${MYSQL_USER}'@'%';
    GRANT ALL PRIVILEGES ON \`${MYSQL_DATABASE}\`.* TO '${MYSQL_USER}'@'localhost';
    FLUSH PRIVILEGES;
SQL
fi

kill "$pid"; wait "$pid" 2>/dev/null || true

exec mysqld --user=mysql --datadir=/var/lib/mysql --console
