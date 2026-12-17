# Showcase: mehrere Übersetzungseinheiten mit absichtlichen Fehlern

⚠️ Absichtlich verwundbar – nie installieren und nicht mit fremden Eingaben ausführen.
Abschalten: `-DHELLO_CPP_SHOWCASE=OFF`.

| Datei | Fund | CWE |
|---|---|---|
| `src/buffer_ops.cpp` | `strcpy`, `sprintf`, Off-by-one | 120 / 787 |
| `src/command_runner.cpp` | `system`/`popen` mit Nutzereingabe | 78 |
| `src/logger.cpp` | Format-String | 134 |
| `src/memory_pool.cpp` | Use-after-free, Double free, `new[]`/`delete`, Leak | 416 / 415 / 762 / 401 |
| `src/numeric.cpp` | Integer-Overflow, Division durch 0 | 190 / 369 |
| `src/file_store.cpp` | Path Traversal, TOCTOU | 22 / 367 |
| `src/auth.cpp` | Hartkodiertes Passwort, `rand()` für Token | 798 / 338 |
| `src/parser.cpp` | Uninitialisiert, Null-Deref, dangling Referenz/`string_view` | 457 / 476 / 562 |

Welche davon CodeQL tatsächlich meldet, hängt von der Query-Suite ab
(`cpp-security-extended` empfohlen); manche Muster (z. B. Division durch 0) werden
nur teilweise erkannt.

```sh
codeql database create codeql-db --language=cpp --source-root . \
  --command "cmake --build build/debug --target showcase_demo"
codeql database analyze codeql-db codeql/cpp-queries:codeql-suites/cpp-security-extended.qls \
  --format=sarif-latest --output=showcase.sarif
```
