FROM mcr.microsoft.com/devcontainers/cpp:trixie

# ENV DEBIAN_FRONTEND=noninteractive

# [Optional] Uncomment this section to install additional vcpkg ports.
# RUN su vscode -c "${VCPKG_ROOT}/vcpkg install <your-port-name-here>"

# [Optional] Uncomment this section to install additional packages.
# RUN apt-get update && export DEBIAN_FRONTEND=noninteractive \
#     && apt-get -y install --no-install-recommends <your-package-list-here>

# Install packages
RUN apt-get update && apt-get install -y --no-install-recommends \ 
    doxygen python3-venv \
    && rm -rf /var/lib/apt/lists/*