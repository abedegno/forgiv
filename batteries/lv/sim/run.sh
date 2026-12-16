#!/bin/sh
# Runs one command in the bmssim-armel container (32-bit ARM, soft float), or with
# BMSSIM_ARCH=native32 in the bmssim-native32 container (x86-64 Debian with gcc -m32, for
# make ARCH=native32; Dockerfile.native32).
# The forgiv tree and the StdPeriph library are mounted read-only at the same paths as on the
# host, so nothing in the container can write into the firmware sources. Only sim/build is
# writable. The command runs in the current directory.
#
# BMSSIM_PUBLISH=PORT publishes that TCP port of the container on the host's 127.0.0.1 only,
# for a Modbus master outside the container. Docker forwards a published port to the
# container's own network address, so bmssim inside must then listen there too:
#   BMSSIM_PUBLISH=5020 ./run.sh build/3020/bmssim --version 3020 --tcp 5020 --bind 0.0.0.0 \
#       --realtime
# The 0.0.0.0 is inside the container; on the host only 127.0.0.1:5020 is open.
set -eu

SIM=$(cd "$(dirname "$0")" && pwd)
ROOT=$(git -C "$SIM" rev-parse --show-toplevel)
GITDIR=$(cd "$ROOT" && cd "$(git rev-parse --git-common-dir)" && pwd)
case ${BMSSIM_ARCH:-armel} in
armel) IMAGE=bmssim-armel DOCKERFILE=Dockerfile PLATFORM=linux/arm/v5 ;;
native32) IMAGE=bmssim-native32 DOCKERFILE=Dockerfile.native32 PLATFORM=linux/amd64 ;;
*) echo "run.sh: BMSSIM_ARCH is armel or native32" >&2; exit 1 ;;
esac

# The StdPeriph 3.5.0 library: STDPERIPH35, else stdperiph35 in sim/toolchain.local.toml,
# else ~/toolchains/stdperiph35, else inverters/gen3-lv/a316/lib/stdperiph35 in this tree
# (where docs/development/toolchains.md puts it).
if [ -z "${STDPERIPH35:-}" ] && [ -f "$SIM/toolchain.local.toml" ]; then
    STDPERIPH35=$(sed -n 's/^[[:space:]]*stdperiph35[[:space:]]*=[[:space:]]*"\(.*\)".*/\1/p' \
        "$SIM/toolchain.local.toml" | head -n 1)
fi
if [ -z "${STDPERIPH35:-}" ]; then
    STDPERIPH35=$HOME/toolchains/stdperiph35
    [ -d "$STDPERIPH35" ] || STDPERIPH35=$ROOT/inverters/gen3-lv/a316/lib/stdperiph35
fi
case $STDPERIPH35 in "~"/*) STDPERIPH35=$HOME/${STDPERIPH35#"~"/} ;; esac
if [ ! -d "$STDPERIPH35/Libraries/STM32F10x_StdPeriph_Driver/inc" ]; then
    echo "run.sh: StdPeriph 3.5.0 not found at $STDPERIPH35 (see sim/README.md)" >&2
    exit 1
fi

# The image carries the hash of the Dockerfile it was built from, as a label; a changed
# Dockerfile (or no image) builds it again.
WANT=$(git hash-object "$SIM/$DOCKERFILE")
HAVE=$(docker image inspect -f '{{index .Config.Labels "bmssim.dockerfile"}}' "$IMAGE" \
    2>/dev/null || true)
if [ "$HAVE" != "$WANT" ]; then
    docker build --platform "$PLATFORM" --label "bmssim.dockerfile=$WANT" -t "$IMAGE" \
        -f "$SIM/$DOCKERFILE" "$SIM" >&2
fi

mkdir -p "$SIM/build"
case $PWD in "$ROOT"|"$ROOT"/*) WORK=$PWD ;; *) WORK=$SIM ;; esac
TTY=
[ -t 0 ] && [ -t 1 ] && TTY=-t
PUBLISH=
if [ -n "${BMSSIM_PUBLISH:-}" ]; then
    case $BMSSIM_PUBLISH in
    *[!0-9]*) echo "run.sh: BMSSIM_PUBLISH must be a port number" >&2; exit 1 ;;
    esac
    PUBLISH="-p 127.0.0.1:$BMSSIM_PUBLISH:$BMSSIM_PUBLISH"
fi

exec docker run --rm -i $TTY $PUBLISH --platform "$PLATFORM" \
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
