#!/usr/bin/env bash
# Gera o pacote .deb (Debian, Ubuntu, Linux Mint...).
# Uso: packaging/debian/build.sh [--install]
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD="$ROOT/build-deb"

if ! command -v cmake >/dev/null || ! dpkg -s qt6-base-dev >/dev/null 2>&1; then
    echo ">> Instalando dependências de build (sudo)..."
    sudo apt-get update
    sudo apt-get install -y build-essential cmake qt6-base-dev libgl-dev dpkg-dev file
fi

cmake -S "$ROOT" -B "$BUILD" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build "$BUILD" --parallel
(cd "$BUILD" && cpack -G DEB)

DEB="$(ls -t "$BUILD"/minepricecalc_*.deb | head -n1)"
echo ">> Pacote gerado: $DEB"

if [[ "${1:-}" == "--install" ]]; then
    sudo apt-get install -y "$DEB"
fi
