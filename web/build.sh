#!/bin/bash
# build.sh : web/dist/pocket-dreamcast-chd-converter.html, the whole page in ONE file (the scripts bundled and inlined) that opens by double click, from disk, offline.
# Needs node and esbuild (npx esbuild). The page itself (index.html + modules) is what GitHub Pages serves; this file is for the release.
set -e
cd "$(dirname "$0")"
mkdir -p dist
npx --yes esbuild app.js --bundle --format=iife --target=es2020 --minify --legal-comments=none --outfile=dist/app.bundle.js >/dev/null
python3 - <<'PY'
import re
html = open('index.html').read()
js = open('dist/app.bundle.js').read().replace('</script', '<\\/script')
html = html.replace('<script type="module" src="app.js"></script>', '<script>' + js + '</script>')
open('dist/pocket-dreamcast-chd-converter.html', 'w').write(html)
PY
rm dist/app.bundle.js
ls -la dist/pocket-dreamcast-chd-converter.html
