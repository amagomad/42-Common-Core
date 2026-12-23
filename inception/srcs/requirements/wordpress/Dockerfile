FROM debian:12-slim

RUN apt-get update && apt-get install -y \
    php-fpm php-mysql wget curl tar \
 && rm -rf /var/lib/apt/lists/*

RUN mkdir -p /usr/src/wordpress /var/www/html

RUN wget -O /tmp/wp.tar.gz https://wordpress.org/wordpress-6.7.1.tar.gz \
 && tar -xzf /tmp/wp.tar.gz -C /usr/src \
 && rm /tmp/wp.tar.gz \
 && chown -R www-data:www-data /usr/src/wordpress /var/www/html

COPY conf/www.conf /tmp/www.conf
RUN cp /tmp/www.conf /etc/php/*/fpm/pool.d/www.conf && rm /tmp/www.conf

COPY tools/entrypoint.sh /usr/local/bin/entrypoint.sh
RUN chmod +x /usr/local/bin/entrypoint.sh

EXPOSE 9000
ENTRYPOINT ["entrypoint.sh"]
