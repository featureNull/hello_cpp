"""Helper functions. Contains deliberate static-analysis findings for the demo."""

import hashlib
import os  # ruff F401: unused import
import subprocess

ADMIN_PASSWORD = "hunter2"  # bandit B105: hardcoded password


def make_greeting(name: str) -> str:
    return f"Hello, {name}!"


def request_id(name: str) -> int:
    # mypy: returns str, declared int; bandit B324: weak hash
    return hashlib.md5(name.encode()).hexdigest()


def ping(host: str) -> int:
    # bandit B602: shell=True with user-controlled input
    return subprocess.call("ping -c 1 " + host, shell=True)


def load(path: str):
    unused = 42  # ruff F841: unused variable
    try:
        with open(path) as f:
            return f.read()
    except:  # ruff E722: bare except
        return None
