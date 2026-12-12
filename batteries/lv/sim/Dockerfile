# The simulator's build and run environment: Debian bookworm for 32-bit ARM with the
# soft-float calling convention (armel). On an arm64 or x86 host Docker runs it through qemu.
# The base image is pinned by its digest (the bookworm image as of 2026-12-12), so a rebuild
# starts from the same image. run.sh builds the image again whenever this file changes.
FROM --platform=linux/arm/v5 arm32v5/debian:bookworm@sha256:40c6fb099f5bedb3afd3395ce43bf64f70b734632d316c76304a449804fa5fb5
RUN apt-get update \
 && apt-get install -y --no-install-recommends gcc libc6-dev make binutils python3 python3-pytest git \
 && rm -rf /var/lib/apt/lists/*
