# Standard Bosch brake-ECU toolchain image (illustrative).
# Build once, push to your Azure Container Registry, and reference it by digest in every pipeline:
#   docker build -t <acr>.azurecr.io/brake-toolchain:1.0.0 toolchain/
#   docker push <acr>.azurecr.io/brake-toolchain:1.0.0
# Pin the base image by digest in production:  FROM gcc:13.3.0@sha256:<digest>
FROM gcc:13.3.0

# Analysis + coverage + cache tools; pin versions so every team gets the same ones
RUN apt-get update \
 && apt-get install -y --no-install-recommends cppcheck ccache python3-pip python3-venv sudo \
 && python3 -m venv /opt/venv && /opt/venv/bin/pip install --no-cache-dir gcovr==8.2 \
 && ln -s /opt/venv/bin/gcovr /usr/local/bin/gcovr \
 && rm -rf /var/lib/apt/lists/*

LABEL org.opencontainers.image.title="brake-toolchain" \
      org.opencontainers.image.version="1.0.0" \
      org.opencontainers.image.description="Pinned GCC + cppcheck + gcovr + ccache for brake ECU CI"
