# Sicherheitshinweis

Dieses Repository ist ein Testprojekt für GitHub CodeQL. Der Code unter
`demo/vulnerable/` ist **absichtlich verwundbar** (Buffer Overflow, Command
Injection, Format-String, Use-after-free, Integer Overflow). Diese Stellen sind mit
`// INTENTIONALLY VULNERABLE (CodeQL demo)` markiert und sind **keine** echten
Sicherheitslücken, die gemeldet werden müssen.

Der Demo-Code wird nie installiert und darf nicht produktiv oder mit
nicht vertrauenswürdigen Eingaben verwendet werden.

Echte Schwachstellen im restlichen Code (`src/`, `tests/`) bitte als privaten
Security Advisory auf GitHub melden.
