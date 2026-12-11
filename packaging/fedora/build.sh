#!/usr/bin/env bash
# Gera o pacote .rpm (Fedora, RHEL, Rocky...).
# Uso: packaging/fedora/build.sh [--install]
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
SPEC="$ROOT/packaging/fedora/minepricecalc.spec"
VERSION="$(sed -n 's/^Version:[[:space:]]*//p' "$SPEC")"
TOP="$ROOT/build-rpm"

if ! command -v rpmbuild >/dev/null; then
    echo ">> Instalando ferramentas de build (sudo)..."
    sudo dnf install -y rpm-build rpmdevtools dnf-plugins-core
fi
sudo dnf builddep -y "$SPEC"

mkdir -p "$TOP"/{BUILD,RPMS,SOURCES,SPECS,SRPMS}
tar --exclude='./build*' --exclude='./.git' --exclude='./.qtcreator' \
    --transform "s,^\.,minepricecalc-$VERSION," \
    -czf "$TOP/SOURCES/minepricecalc-$VERSION.tar.gz" -C "$ROOT" .

rpmbuild --define "_topdir $TOP" -ba "$SPEC"

RPM="$(ls -t "$TOP"/RPMS/*/minepricecalc-"$VERSION"-*.rpm | grep -v debug | head -n1)"
echo ">> Pacote gerado: $RPM"

if [[ "${1:-}" == "--install" ]]; then
    sudo dnf install -y "$RPM"
fi
