FROM alpine:3.25@sha256:69447917796609cfd4bc55d0e4989e311549510ca3c5ee4eb768e25dce5f78bc
# The cloud container's proxy re-signs TLS: trust its CA for apk (local build only, not in CI).
COPY ca-bundle.crt /etc/ssl/certs/proxy-ca.crt
RUN cat /etc/ssl/certs/proxy-ca.crt >> /etc/ssl/certs/ca-certificates.crt && \
    apk add --no-cache clang21 musl-dev binutils gcc nodejs mpfr-dev gmp-dev
