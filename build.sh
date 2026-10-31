#!/usr/bin/env bash
# Build the RapidTools .deb packages in a podman container and drop them in ./out
set -euo pipefail

VERSION="${VERSION:-0.0.0}"
# Debian based images matching docker.io/library/<DISTRO>:<DISTRO_VERSION> e.g. DISTRO=ubuntu DISTRO_VERSION=24.04.
DISTRO="${DISTRO:-debian}"
DISTRO_VERSION="${DISTRO_VERSION:-13}"

cd "$(dirname "$0")"
OUTDIR="${OUTDIR:-$PWD/out}"

echo "==> Building rapidtools ${VERSION} for ${DISTRO} ${DISTRO_VERSION} (output: ${OUTDIR})"
podman build \
  --build-arg "BASE_IMAGE=docker.io/library/${DISTRO}:${DISTRO_VERSION}" \
  --build-arg "DISTRO_TAG=${DISTRO}${DISTRO_VERSION}" \
  --build-arg "VERSION=${VERSION}" \
  --output "type=local,dest=${OUTDIR}" \
  -f Containerfile \
  "$@" \
  .
