# Use the VitaSDK base image
FROM vitasdk/vitasdk:2026.08-minimal-20261204 AS builder

RUN vdpm install --noconfirm curl openssl libvita2d libzip zlib xz zstd libjpeg-turbo libpng

# copy the source code to the container
COPY work/romm-vita-skeleton/assets /workspace/assets
COPY work/romm-vita-skeleton/CMakeLists.txt /workspace/CMakeLists.txt
COPY work/romm-vita-skeleton/scripts /workspace/scripts
COPY work/romm-vita-skeleton/src /workspace/src

# run cmake
WORKDIR /workspace
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build --verbose -j1

FROM scratch AS output
COPY --from=builder /workspace/build/vita_romm.vpk /
