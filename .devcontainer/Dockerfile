FROM mcr.microsoft.com/devcontainers/cpp:trixie

ENV DEBIAN_FRONTEND=noninteractive

# Install packages
RUN apt-get update && apt-get install -y --no-install-recommends \ 
    build-essential ca-certificates wget curl git doxygen python3 python3-venv \ 
    qemu-user qemu-user-binfmt lld clang clang-tidy \ 
    gcc-arm-linux-gnueabihf g++-arm-linux-gnueabihf \ 
    gcc-i686-linux-gnu g++-i686-linux-gnu \ 
    gcc-x86-64-linux-gnu g++-x86-64-linux-gnu \ 
    gcc-powerpc64le-linux-gnu g++-powerpc64le-linux-gnu \ 
    gcc-riscv64-linux-gnu g++-riscv64-linux-gnu \ 
    gcc-s390x-linux-gnu g++-s390x-linux-gnu \ 
    && rm -rf /var/lib/apt/lists/*
