#!/usr/bin/bash
:>package.shl
find . -name "*.shl" -and -not -name "package.shl" -exec cat {} \; > package.shl