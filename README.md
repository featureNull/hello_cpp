# hello_cpp

Kleines C++20-Testprojekt, um [GitHub CodeQL](https://codeql.github.com/) auszuprobieren.

## Aufbau

- `src/` – Bibliothek `hello_lib` (`greet()`) und Executable `hello_cpp`
- `tests/` – einfacher Test mit `assert`/CTest
- `demo/vulnerable/` – Target `vulnerable_demo` (siehe Warnung unten)
- `demo/showcase/` – größeres Multi-Datei-Beispiel mit vielen absichtlichen Funden (siehe dessen README)
- `codeql/` – eigene CodeQL-Query (`NoStrcpy.ql`)
- `.github/workflows/` – CI (`build.yml`) und CodeQL-Analyse (`codeql.yml`)

## Bauen und testen

Voraussetzungen: CMake ≥ 3.21, Ninja, ein C++20-Compiler.

```sh
cmake --preset debug && cmake --build --preset debug && ctest --preset debug
```

Weitere Presets: `release` und `asan` (AddressSanitizer + UBSan, nur GCC/Clang).
Build-Ordner: `build/<preset>`.

```sh
./build/debug/hello_cpp Welt
```

## ⚠️ Absichtlich verwundbarer Demo-Code

`demo/vulnerable/` enthält **absichtlich** Schwachstellen (CWE-120, CWE-78, CWE-134,
CWE-416, CWE-190), damit CodeQL Treffer liefert. Der Code ist nur eine Demo, wird nie
installiert und darf nicht mit nicht vertrauenswürdigen Eingaben ausgeführt werden.
Abschalten: `cmake --preset debug -DHELLO_CPP_VULNERABLE_DEMO=OFF`.
Für den `asan`-Lauf in der CI ist die Demo ebenfalls deaktiviert.

## CodeQL lokal ausprobieren

Die [CodeQL CLI](https://github.com/github/codeql-cli-binaries/releases) installieren
und in den `PATH` aufnehmen. Dann im Projektordner:

```sh
codeql database create codeql-db --language=cpp --command="cmake --build --preset release"
codeql database analyze codeql-db codeql/cpp-queries:codeql-suites/cpp-security-extended.qls --format=sarif-latest --output=results.sarif
```

Hinweis: Vorher einmal `cmake --preset release` ausführen; der Build-Ordner sollte für
eine vollständige Extraktion frisch sein (`build/release` löschen und im `--command`
auch das Konfigurieren ausführen).

Die SARIF-Datei lässt sich z. B. mit der VS-Code-Erweiterung „SARIF Viewer“ öffnen.

### Eigene Query

```sh
cd codeql && codeql pack install && cd ..
codeql database analyze codeql-db codeql/queries/NoStrcpy.ql --format=sarif-latest --output=nostrcpy.sarif
```

## Lizenz

MIT, siehe [LICENSE](LICENSE).
