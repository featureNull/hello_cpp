> [!WARNING]
> **DE:** Dieses Repository enthält **ABSICHTLICH** Sicherheitslücken (veraltete gRPC-Version mit bekannten CVEs, Speicherfehler, Command Injection, eingechecktes Secret). Es dient **ausschließlich** dazu, die Sicherheitsfunktionen von GitHub zu demonstrieren (Dependabot, CodeQL, Secret Scanning). Nicht produktiv verwenden, nicht im öffentlichen Netz betreiben, keine echten Zugangsdaten einchecken.
>
> **EN:** This repository **INTENTIONALLY** contains security vulnerabilities (outdated gRPC version with known CVEs, memory errors, command injection, a checked-in secret). It exists **solely** to demonstrate GitHub's security features (Dependabot, CodeQL, Secret Scanning). Do not use in production, do not expose to a public network, do not commit real credentials.

# Insecure gRPC demo (C++17)

## 1. Zweck und Architektur

Ein minimaler gRPC-Client (`sender`) schickt Textnachrichten an einen gRPC-Server (`receiver`, Port 50051, bewusst **ohne TLS**). Der Code ist über mehrere Übersetzungseinheiten verteilt und enthält gezielt Schwachstellen, die CodeQL finden soll. Im Happy Path (normaler Text) läuft alles fehlerfrei; die Schwachstellen werden nur durch präparierte Eingaben ausgelöst (z. B. Nachrichten, die mit `/` beginnen, sehr lange Namen, `Upload`-Chunks mit manipuliertem `offset`).

```mermaid
flowchart LR
    S["sender<br/>(gRPC client)"] -- "MessageService.Send / Upload<br/>plaintext HTTP/2, port 50051" --> R["receiver<br/>(gRPC server)"]
    R --> C["common (static lib)<br/>auth, logger, parser,<br/>message_store, file_ops"]
    S --> C
```

Targets: `sender`, `receiver`, statische Lib `common` (plus `message_proto` für den generierten Protobuf/gRPC-Code aus [proto/message.proto](proto/message.proto)).

## 2. Bauen unter Windows und Starten

Voraussetzungen: Visual Studio 2022 (Workload „Desktop development with C++“), CMake >= 3.21, Git, [vcpkg](https://github.com/microsoft/vcpkg) (vollständiger Klon, **nicht** `--depth 1`, weil `builtin-baseline` und der gRPC-Override ältere vcpkg-Historie brauchen).

```powershell
git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
C:\vcpkg\bootstrap-vcpkg.bat -disableMetrics
$env:VCPKG_ROOT = "C:\vcpkg"

cmake -B build -G "Visual Studio 17 2022" -A x64 `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_ROOT\scripts\buildsystems\vcpkg.cmake"
cmake --build build --config Release
```

Der erste Build kompiliert gRPC, Protobuf, Abseil usw. aus dem Quellcode und dauert lange. Unter Linux (GCC/Clang) funktioniert derselbe Ablauf mit `-G Ninja` bzw. ohne `-G/-A`; das wurde **nicht** getestet. Hinweis: `ping_host` nutzt `ping -n` bzw. `-c` je nach Plattform.

Starten (zwei Terminals):

```powershell
mkdir uploads                                   # Zielordner für Upload/save_attachment
.\build\Release\receiver.exe
.\build\Release\sender.exe localhost:50051 alice "hello world"
```

Erwartete Ausgabe: Der Receiver loggt `[msg] alice: hello world`, der Sender zeigt `reply: ok=1 info=received (1 stored)`.

### gRPC-Version / vcpkg-Pinning

- `vcpkg.json`: `builtin-baseline` = `021ba042f230ba730a4385ae4bbda55107b8288d` (vcpkg-Commit „grpc: Update to 1.51.1 (#28964)“ vom 2023-01-16; dort ist die Baseline-Version von grpc 1.51.1 und protobuf 3.21.12) plus `overrides` für `grpc` = `1.51.1`.
- Verifiziert in `versions/g-/grpc.json` (microsoft/vcpkg): 1.51.1 existiert mit port-version 0 (git-tree `7c026ebb0835a3e342a5aad8e0c2674d3ec77a67`) sowie 1, 2, 3. Der Override ohne `port-version` verwendet port-version 0, passend zur Baseline.
- Weitere Overrides (protobuf, abseil, re2, c-ares, openssl) sind **nicht** gesetzt, weil die Baseline bereits den Stand von Januar 2023 liefert. Meldet vcpkg Versionskonflikte, müssen sie ergänzt werden.

## 3. Absichtliche Schwachstellen

Jede Stelle trägt im Code den Kommentar `// VULNERABLE (intentional): ...`. Die Spalte „CodeQL-Query“ ist nur befüllt, wo die ID bekannt ist; ob CodeQL jede Stelle tatsächlich meldet, ist **nicht verifiziert** (Dataflow durch gRPC-Objekte wird nicht immer als Quelle erkannt).

| Datei | Funktion | Art | CWE | Erwartete CodeQL-Query-ID |
|---|---|---|---|---|
| [src/common/logger.cpp](src/common/logger.cpp) | `log_user_message` | Stack-Buffer-Overflow (`sprintf`) | CWE-120/121 | `cpp/unbounded-write` (TBD) |
| [src/common/logger.cpp](src/common/logger.cpp) | `log_user_message` | Format-String (`printf(line)`) | CWE-134 | `cpp/tainted-format-string` / `cpp/non-constant-format` (TBD) |
| [src/common/parser.cpp](src/common/parser.cpp) | `parse_message` | Stack-Buffer-Overflow (`strcpy`) | CWE-120/121 | `cpp/unbounded-write` (TBD) |
| [src/common/parser.cpp](src/common/parser.cpp) | `get_priority` | Nicht initialisierte Variable | CWE-457 | `cpp/uninitialized-local` |
| [src/common/parser.cpp](src/common/parser.cpp) | `store_tag` | Heap-OOB-Write (Index ungeprüft) | CWE-787 | TBD |
| [src/common/message_store.cpp](src/common/message_store.cpp) | `MessageStore::last_text` | Use-after-free | CWE-416 | TBD |
| [src/common/message_store.cpp](src/common/message_store.cpp) | `MessageStore::~MessageStore` | Double free | CWE-415 | TBD |
| [src/common/message_store.cpp](src/common/message_store.cpp) | `MessageStore::describe` | Null-Pointer-Dereferenz | CWE-476 | TBD |
| [src/common/message_store.cpp](src/common/message_store.cpp) | `MessageStore::make_batch` | Integer-Overflow vor `malloc` | CWE-190 | TBD |
| [src/common/file_ops.cpp](src/common/file_ops.cpp) | `save_attachment` | Path Traversal (`fopen`) | CWE-22 | `cpp/path-injection` (TBD) |
| [src/common/file_ops.cpp](src/common/file_ops.cpp) | `archive_attachment` | Command Injection (`system`) | CWE-78 | `cpp/command-line-injection` (TBD) |
| [src/common/file_ops.cpp](src/common/file_ops.cpp) | `ping_host` | Command Injection (`popen`/`_popen`) | CWE-78 | `cpp/command-line-injection` (TBD) |
| [src/common/auth.cpp](src/common/auth.cpp) | `check_token` | Hartcodiertes Passwort/Token | CWE-798 | TBD |
| [src/common/credentials.h](src/common/credentials.h) | `kApiToken` | Hartcodiertes Secret (Secret Scanning) | CWE-798 | – (Secret Scanning) |
| [src/receiver/message_service.cpp](src/receiver/message_service.cpp) | `MessageServiceImpl::Upload` | Heap-Buffer-Overflow (`offset` ungeprüft) | CWE-787 | TBD |

Auslöser (nur zur Demonstration, **nicht** im Happy Path): `/ping <host>`, `/archive <datei>`, `/describe <name>`, `/drop`, `/last`, `/batch <count> <size>`, `/tag <len> <index>` als Nachrichtentext.

### Secret (manueller Schritt)

[src/common/credentials.h](src/common/credentials.h) enthält nur den Platzhalter `REPLACE_ME_WITH_TEST_TOKEN`. Für die Secret-Scanning-Demo setzt du **selbst** einen Test-Token ein (und passt den String in [src/common/auth.cpp](src/common/auth.cpp) an). Vorher muss **Push Protection** für das Repository deaktiviert oder bewusst umgangen werden, sonst blockiert GitHub den Push. Nutze keinen echten, produktiv gültigen Token.

## 4. Veraltete Abhängigkeit

| Paket | Version | CVEs | Quellen |
|---|---|---|---|
| gRPC C++ (vcpkg `grpc`) | 1.51.1 | CVE-2023-33953 (HPACK-Parser, DoS; betroffen u. a. alle Versionen < 1.53.2, laut OSV/NVD), CVE-2023-1428 (Reachable Assertion/`abort()`, CWE-617; **je nach Quelle** betroffen ab 1.51.0 bzw. 1.52.0 bis < 1.53.0) | [OSV CVE-2023-33953](https://osv.dev/vulnerability/CVE-2023-33953), [GHSA-496j-2rq6-j6cc](https://github.com/advisories/GHSA-496j-2rq6-j6cc), [OSV CVE-2023-1428](https://osv.dev/vulnerability/CVE-2023-1428), [GHSA-6628-q6j9-w8vg](https://github.com/advisories/GHSA-6628-q6j9-w8vg) |

Die Angaben wurden gegen die OSV-API geprüft (Stand der Erstellung). 1.51.1 ist in beiden Fällen betroffen; es wurde keine Abweichung von 1.51.1 nötig.

## 5. Anleitung für die GitHub-Demo

1. **Dependency Graph und Dependabot:** *Settings → Advanced Security* (bzw. *Code security*): *Dependency graph* aktivieren, *Dependabot alerts* und *Dependabot security updates* aktivieren. [.github/dependabot.yml](.github/dependabot.yml) steuert Version Updates (`github-actions`, `nuget` für `/dependency-demo`, `vcpkg`; `vcpkg` ist laut aktueller Dependabot-Doku als `package-ecosystem` aufgeführt). Ergebnisse: *Security → Dependabot* bzw. *Insights → Dependency graph*.
2. **vcpkg-Abhängigkeiten melden (experimentell):** Workflow [vcpkg-dependency-graph.yml](.github/workflows/vcpkg-dependency-graph.yml) setzt `VCPKG_FEATURE_FLAGS=dependencygraph` und benötigt `contents: write`. **Dieses vcpkg-Feature ist experimentell**, sein Verhalten kann sich ändern. Manuell per *Actions → Run workflow* starten.
3. **CodeQL:** [codeql.yml](.github/workflows/codeql.yml) läuft bei Push, Pull Request und wöchentlich (Windows, expliziter Build, Suite `security-and-quality`). Ergebnisse: *Security → Code scanning*. Der erste Lauf ist wegen des gRPC-Builds langsam; danach hilft der vcpkg-Binary-Cache.
4. **Secret Scanning:** *Secret scanning* aktivieren, **Push Protection vorher ausschalten oder bewusst umgehen** (siehe oben), Test-Token einsetzen, pushen. Ergebnisse: *Security → Secret scanning*.

## 6. NuGet-Anker (nur für den Dependency Graph)

> [!IMPORTANT]
> [dependency-demo/packages.config](dependency-demo/packages.config) referenziert `Grpc.Core` 2.46.6 (`targetFramework="native"`). Die Datei ist **nur ein Anker für den GitHub Dependency Graph**. Sie wird weder gebaut noch von CMake eingebunden. Ob dafür ein Dependabot-Alert erscheint, hängt davon ab, ob für `Grpc.Core` ein GitHub-reviewed Advisory existiert. **TODO:** auf [github.com/advisories](https://github.com/advisories) prüfen. Eine Abfrage der Advisory-API (ecosystem=nuget, affects=Grpc.Core) lieferte bei der Erstellung keinen Treffer; es ist also gut möglich, dass kein Alert entsteht.

## 7. Bekannte Grenzen

- Dependabot-Alerts für C++/vcpkg-Abhängigkeiten sind nicht garantiert; der NuGet-Anker ist ein Hilfsmittel.
- Der vcpkg-Dependency-Graph-Upload ist experimentell.
- Nicht jede eingebaute Schwachstelle wird zwingend von CodeQL gemeldet; Query-IDs mit „TBD“ sind nicht verifiziert.
- Der Windows-Build (MSVC, Ninja, vcpkg, grpc 1.51.1) wurde lokal erfolgreich getestet, inkl. Happy-Path-Lauf. Wichtig: Es muss dieselbe MSVC-Toolset-Version wie beim vcpkg-Build verwendet werden, sonst Linkerfehler (`__std_find_first_not_of_trivial_pos_1`). Der Linux-Build (GCC/Clang) und die GitHub-Workflows wurden nicht ausgeführt.
