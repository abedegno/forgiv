#!/bin/sh
# Runs one command in the bmssim-armel container (32-bit ARM, soft float).
# The forgiv tree and the StdPeriph library are mounted read-only at the same paths as on the
# host, so nothing in the container can write into the firmware sources. Only sim/build is
# writable. The command runs in the current directory.
set -eu

SIM=$(cd "$(dirname "$0")" && pwd)
ROOT=$(git -C "$SIM" rev-parse --show-toplevel)
GITDIR=$(cd "$ROOT" && cd "$(git rev-parse --git-common-dir)" && pwd)
IMAGE=bmssim-armel

# The StdPeriph 3.5.0 library: STDPERIPH35, else stdperiph35 in sim/toolchain.local.toml,
# else ~/toolchains/stdperiph35.
if [ -z "${STDPERIPH35:-}" ] && [ -f "$SIM/toolchain.local.toml" ]; then
    STDPERIPH35=$(sed -n 's/^[[:space:]]*stdperiph35[[:space:]]*=[[:space:]]*"\(.*\)".*/\1/p' \
        "$SIM/toolchain.local.toml" | head -n 1)
fi
STDPERIPH35=${STDPERIPH35:-$HOME/toolchains/stdperiph35}
case $STDPERIPH35 in "~"/*) STDPERIPH35=$HOME/${STDPERIPH35#"~"/} ;; esac
if [ ! -d "$STDPERIPH35/Libraries/STM32F10x_StdPeriph_Driver/inc" ]; then
    echo "run.sh: StdPeriph 3.5.0 not found at $STDPERIPH35 (see sim/README.md)" >&2
    exit 1
fi

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
    docker build --platform linux/arm/v5 -t "$IMAGE" "$SIM" >&2
fi

mkdir -p "$SIM/build"
case $PWD in "$ROOT"|"$ROOT"/*) WORK=$PWD ;; *) WORK=$SIM ;; esac
TTY=
[ -t 0 ] && [ -t 1 ] && TTY=-t

exec docker run --rm -i $TTY --platform linux/arm/v5 \
    --user "$(id -u):$(id -g)" \
    -v "$ROOT:$ROOT:ro" \
    -v "$GITDIR:$GITDIR:ro" \
    -v "$SIM/build:$SIM/build" \
    -v "$STDPERIPH35:/opt/stdperiph35:ro" \
    -e HOME=/tmp \
    -e STDPERIPH35=/opt/stdperiph35 \
    -e PYTHONDONTWRITEBYTECODE=1 \
    -e PYTEST_ADDOPTS="-p no:cacheprovider" \
    -e GIT_CONFIG_COUNT=1 -e GIT_CONFIG_KEY_0=safe.directory -e GIT_CONFIG_VALUE_0='*' \
    -w "$WORK" \
    "$IMAGE" "$@"
