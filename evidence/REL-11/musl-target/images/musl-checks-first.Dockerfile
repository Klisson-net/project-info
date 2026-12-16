FROM alpine:3.25
# The cloud container's proxy re-signs TLS: trust its CA for apk (build only).
COPY ca-bundle.crt /etc/ssl/certs/proxy-ca.crt
RUN cat /etc/ssl/certs/proxy-ca.crt >> /etc/ssl/certs/ca-certificates.crt && \
    apk add --no-cache clang21 lld21 compiler-rt musl-dev binutils gcc nodejs mpfr-dev
