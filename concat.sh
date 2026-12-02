#!/usr/bin/bash
:>package.shl

#fix newline
for file in $(find . -name shl -and -not -name "package.shl"); do
    if ! [[ $(tail -c1 "$file" | wc -l) -gt 0 ]] then
        echo >> "$file"
    fi
done

find . -name shl -and -not -name "package.shl" -exec cat {} \; > package.shl
sed package.shl -i -e 's/ROOT/https:\/\/raw.githubusercontent.com\/Ksiezyc7\/c-utils\/refs\/heads\/master/g'