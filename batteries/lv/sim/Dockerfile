# The simulator's build and run environment: Debian bookworm for 32-bit ARM with the
# soft-float calling convention (armel). On an arm64 or x86 host Docker runs it through qemu.
FROM --platform=linux/arm/v5 arm32v5/debian:bookworm
RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc libc6-dev make binutils python3 python3-pytest git \
 && rm -rf /var/lib/apt/lists/*
