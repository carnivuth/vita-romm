# Use the VitaSDK base image
FROM vitasdk/vitasdk:2026.08-minimal-20261204 AS deps

RUN vdpm install --noconfirm curl openssl libvita2d libzip zlib xz zstd libjpeg-turbo libpng

COPY work/romm-vita-skeleton/assets /workspace/assets
COPY work/romm-vita-skeleton/CMakeLists.txt /workspace/CMakeLists.txt
COPY work/romm-vita-skeleton/scripts /workspace/scripts
COPY work/romm-vita-skeleton/src /workspace/src

FROM deps AS builder
WORKDIR /workspace
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build --verbose -j1


FROM  deps AS generate-commands
WORKDIR /workspace
RUN cmake -S . -DCMAKE_EXPORT_COMPILE_COMMANDS=1

FROM scratch AS vita_romm.vpk
COPY --from=builder /workspace/build/vita_romm.vpk /

FROM scratch AS compile_commands.json
COPY --from=generate-commands /workspace/compile_commands.json /


