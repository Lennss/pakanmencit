# Jalankan setiap kali index.html diubah: python gen_html.py
from pathlib import Path

here = Path(__file__).parent
html = (here / "index.html").read_text(encoding="utf-8")
if ')HTML"' in html:
    raise SystemExit("index.html mengandung penutup raw string )HTML\"")
out = (
    "// File ini dibuat otomatis dari index.html oleh gen_html.py. Jangan edit langsung.\n"
    "#pragma once\n#include <pgmspace.h>\n"
    'const char INDEX_HTML[] PROGMEM = R"HTML(' + html + ')HTML";\n'
)
(here / "index_html.h").write_text(out, encoding="utf-8", newline="\n")
print(f"index_html.h dibuat ({len(html.encode('utf-8'))} byte)")
