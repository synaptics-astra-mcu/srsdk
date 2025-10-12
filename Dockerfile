ARG TARGETARCH
FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive
ENV TOOLCHAIN_DIR=/opt/gcc-arm-none-eabi
ENV ARM_TOOLS_DIR=/opt/arm/ac6
ENV GCC_TOOLCHAIN_13_2_1="${TOOLCHAIN_DIR}/bin"

ENV PATH="${ARM_TOOLS_DIR}/bin:${TOOLCHAIN_DIR}/bin:/opt/ninja:${PATH}"

# ---------- Base packages ----------
RUN apt-get update -y && apt-get install -y -qq --no-install-recommends \
    ca-certificates bash coreutils tar make gcc g++ file \
    software-properties-common build-essential autoconf automake libtool unzip zip \
    git wget curl python3 python3-pip python-is-python3 \
    libncurses5 libncursesw5 bash-completion \
 && rm -rf /var/lib/apt/lists/*

RUN pip3 install --no-cache-dir pycryptodome

ARG TARGETARCH
# ---------- ARM GNU Toolchain (arch-aware) ----------
RUN if [ "$TARGETARCH" = "arm64" ]; then \
      TOOLCHAIN_URL="https://developer.arm.com/-/media/Files/downloads/gnu/13.2.rel1/binrel/arm-gnu-toolchain-13.2.rel1-aarch64-arm-none-eabi.tar.xz"; \
    elif [ "$TARGETARCH" = "amd64" ]; then \
      TOOLCHAIN_URL="https://developer.arm.com/-/media/Files/downloads/gnu/13.2.rel1/binrel/arm-gnu-toolchain-13.2.rel1-x86_64-arm-none-eabi.tar.xz"; \
    else \
      echo "Unsupported architecture: $TARGETARCH" && exit 1; \
    fi && \
    mkdir -p ${TOOLCHAIN_DIR} && \
    wget -q $TOOLCHAIN_URL -O /tmp/arm-toolchain.tar.xz && \
    tar -xf /tmp/arm-toolchain.tar.xz -C ${TOOLCHAIN_DIR} --strip-components=1 && \
    rm /tmp/arm-toolchain.tar.xz

# ---------- CMake (arch-aware download) ----------
ARG TARGETARCH

RUN ARCH_ALIAS="" && \
    if [ "$TARGETARCH" = "amd64" ]; then ARCH_ALIAS="x86_64"; \
    elif [ "$TARGETARCH" = "arm64" ]; then ARCH_ALIAS="aarch64"; \
    else echo "Unsupported arch: $TARGETARCH" && exit 1; fi && \
    wget -q https://github.com/Kitware/CMake/releases/download/v3.26.0-rc4/cmake-3.26.0-rc4-linux-${ARCH_ALIAS}.sh -O cmake.sh && \
    bash cmake.sh --skip-license --exclude-subdir --prefix=/usr/local && \
    rm cmake.sh


# ---------- Ninja (prebuilt, arch-aware, no build) ----------
# Replaces the whole "Ninja from source" section
RUN git clone https://github.com/ninja-build/ninja.git /tmp/ninja && \
    cd /tmp/ninja && \
    git checkout v1.11.1 && \
    cmake -Bbuild-cmake -H. -DCMAKE_BUILD_TYPE=Release && \
    cmake --build build-cmake && \
    mkdir -p /opt/ninja && \
    cp build-cmake/ninja /opt/ninja/ninja && \
    chmod +x /opt/ninja/ninja && \
    rm -rf /tmp/ninja

# ---------- Arm Compiler 6 (optional; skipped if tarball absent) ----------
# Requires BuildKit (Docker Desktop enables it by default)

# FIX: Set the default shell to bash to use features like pipefail
SHELL ["/bin/bash", "-c"]

RUN --mount=type=bind,source=.,target=/ctx,ro \
    set -euo pipefail; \
    arch="${TARGETARCH:-$(dpkg --print-architecture)}"; \
    case "$arch" in \
      amd64) patt='ARMCompiler6.*linux-x86_64.tar.gz'; inst='install_x86_64.sh' ;; \
      arm64) patt='ARMCompiler6.*linux-aarch64.tar.gz'; inst='install_aarch64.sh' ;; \
      *) echo "Unsupported architecture: $arch" >&2; exit 1 ;; \
    esac; \
    tarball="$(ls /ctx/$patt 2>/dev/null | head -n1 || true)"; \
    if [ -z "$tarball" ]; then \
      echo "==> AC6 tarball not found in build context (expected: $patt). Skipping Arm Compiler 6 installation."; \
    else \
      echo "==> Installing Arm Compiler 6 from: $tarball"; \
      mkdir -p /tmp/ac6; \
      tar -xzf "$tarball" -C /tmp/ac6; \
      cd /tmp/ac6; \
      ./"$inst" --i-agree-to-the-contained-eula --no-interactive -d "${ARM_TOOLS_DIR}"; \
      rm -rf /tmp/ac6; \
      test -x "${ARM_TOOLS_DIR}/bin/armclang"; \
      mkdir -p "${ARM_TOOLS_DIR}/license"; \
    fi


# ---------- Bash completion ----------
RUN echo '[[ -f /etc/bash_completion ]] && . /etc/bash_completion' >> /etc/bash.bashrc

WORKDIR /workspace
CMD ["/bin/bash"]