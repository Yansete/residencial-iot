#!/usr/bin/env python3
"""
Genera firmware/edificio/pagina.h a partir de web/index.html.

La pagina es la misma para el ESP32 (modo local, http) y para Vercel
(modo nube, https). Solo se edita web/index.html y luego se ejecuta:

    python3 tools/generar_pagina.py           # regenera pagina.h
    python3 tools/generar_pagina.py --check   # falla si pagina.h esta desactualizado
"""
import sys
from pathlib import Path

RAIZ = Path(__file__).resolve().parent.parent
ORIGEN = RAIZ / "web" / "index.html"
DESTINO = RAIZ / "firmware" / "edificio" / "pagina.h"
DELIM = "rawliteral"


def generar() -> str:
    html = ORIGEN.read_text(encoding="utf-8").replace("\r\n", "\n")
    if f"){DELIM}\"" in html:
        sys.exit(f"ERROR: index.html contiene ){DELIM}\" y romperia el literal de C++")
    return (
        "// ARCHIVO GENERADO por tools/generar_pagina.py a partir de web/index.html\n"
        "// No lo edites a mano: edita web/index.html y vuelve a ejecutar el script.\n"
        "#pragma once\n"
        "#include <Arduino.h>\n\n"
        f"const char PAGINA[] PROGMEM = R\"{DELIM}({html}){DELIM}\";\n"
    )


def main() -> None:
    contenido = generar()
    if "--check" in sys.argv:
        actual = DESTINO.read_text(encoding="utf-8") if DESTINO.exists() else ""
        if actual != contenido:
            sys.exit("pagina.h no coincide con web/index.html. Ejecuta: python3 tools/generar_pagina.py")
        print("OK: pagina.h coincide con web/index.html")
        return
    DESTINO.write_text(contenido, encoding="utf-8", newline="\n")
    print(f"Generado {DESTINO.relative_to(RAIZ)} ({len(contenido.encode())} bytes)")


if __name__ == "__main__":
    main()
