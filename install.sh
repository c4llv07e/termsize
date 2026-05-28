#!/bin/sh
set -eu
./build.sh
PREFIX=${PREFIX:-"/usr/"}
BINDIR=${BINDIR:-"${PREFIX}/bin/"}
install ./termsize "${BINDIR}"
