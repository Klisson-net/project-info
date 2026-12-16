FROM ubuntu:24.04
# The cloud container's proxy re-signs TLS and refuses plain HTTP: use HTTPS
# sources and trust the proxy's CA (local build only).
COPY ca-bundle.crt /etc/ssl/certs/ca-certificates.crt
RUN sed -i 's|http://ports.ubuntu.com|https://ports.ubuntu.com|g; s|http://archive.ubuntu.com|https://archive.ubuntu.com|g; s|http://security.ubuntu.com|https://security.ubuntu.com|g' /etc/apt/sources.list.d/ubuntu.sources && \
    apt-get update && apt-get install --yes --no-install-recommends clang && rm -rf /var/lib/apt/lists/*
