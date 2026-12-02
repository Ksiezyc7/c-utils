#!/usr/bin/bash
:>package.shl
find . -name "*.shl" -and -not -name "package.shl" -exec cat {} \; > package.shl
sed package.shl -i -e 's/ROOT/https:\/\/raw.githubusercontent.com\/Ksiezyc7\/c-utils\/refs\/heads\/master/g'