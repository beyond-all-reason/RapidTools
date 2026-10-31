# Build the RapidTools .deb packages, driven by ./build.sh
ARG BASE_IMAGE=docker.io/library/debian:13

FROM ${BASE_IMAGE} AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
      build-essential \
      debhelper \
      devscripts \
      ninja-build \
      g++ \
      liblua5.1-0-dev \
      libgit2-dev \
      libzip-dev \
      zlib1g-dev \
      libssl-dev \
      pkg-config \
      cmake \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY . .

ARG VERSION=0.0.0
ARG DISTRO_TAG=debian13

RUN cmake -S . -B /build \
      -DBUILD_SHARED_LIBS=YES \
      -DRAPIDTOOLS_VERSION="${VERSION}" \
      -DCMAKE_BUILD_TYPE=RelWithDebInfo \
      -DCPACK_DEBIAN_PACKAGE_RELEASE="0+${DISTRO_TAG}" \
      -G Ninja \
    && cmake --build /build

RUN cd /build && cpack -G DEB \
    && mkdir /pkg && mv /build/*.deb /build/*.ddeb /pkg/

FROM scratch
COPY --from=builder /pkg/ /
