# GitHub Actions Demo: gRPC + Python

Small gRPC "hello" service used to demonstrate what GitHub Actions can do.

**This repo is intentionally flawed:**

| Check | Where | What it shows |
|---|---|---|
| Ruff | [src/helpers.py](src/helpers.py) | unused variable, bare `except` |
| Mypy | [src/helpers.py](src/helpers.py) | return type mismatch |
| Bandit | [src/helpers.py](src/helpers.py), [src/server.py](src/server.py) | hardcoded password, `shell=True`, MD5, bind `0.0.0.0` |
| pip-audit / Dependabot | [requirements.txt](requirements.txt) | `grpcio==1.53.0` has known CVEs |
| CodeQL | whole repo | results in the Security tab |

Workflows: [.github/workflows](.github/workflows). Ruff and Bandit upload SARIF to *Security → Code scanning*.

## Run locally

Python 3.11 is recommended (`grpcio==1.53.0` has no wheels for 3.12+).

```powershell
python -m venv .venv
.venv\Scripts\activate
pip install -r requirements-dev.txt
python -m grpc_tools.protoc -Iproto --python_out=src --grpc_python_out=src proto/hello.proto

pytest
ruff check .
mypy src tests
bandit -r src
pip-audit -r requirements.txt

python src/server.py        # terminal 1
python src/client.py Bob    # terminal 2
```
