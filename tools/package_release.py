#!/usr/bin/env python3
"""Package a built NeoDS with its exact source identity and retained notices."""
import argparse
import hashlib
import io
import json
import os
from pathlib import Path
import re
import subprocess
import tarfile
import zipfile

ROOT = Path(__file__).resolve().parents[1]


def git(*args):
    return subprocess.check_output(["git", *args], cwd=ROOT, text=True).strip()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--version", required=True)
    parser.add_argument("--out", type=Path, default=ROOT / "dist")
    args = parser.parse_args()
    if not re.fullmatch(r"v\d+\.\d+\.\d+(?:-[A-Za-z0-9.]+)?", args.version):
        parser.error("Use a semantic version tag, for example v0.3.0-rc.1")
    if git("status", "--porcelain", "--untracked-files=normal"):
        parser.error("Commit source changes before packaging")
    binary = ROOT / "NeoDS.nds"
    if not binary.is_file() or not all((ROOT / f"build/arm{cpu}.elf").is_file() for cpu in (7, 9)):
        parser.error("Build both processors with make first")
    out = args.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    stem = f"NeoDS-{args.version}"
    names = ["NeoDS.nds", f"{stem}.zip", f"{stem}-source.tar.gz", "licenses.zip", "BUILD-INFO.json", "SHA256SUMS"]
    if any((out / name).exists() for name in names):
        parser.error("Output already exists; choose a fresh directory")
    compiler = Path(os.environ.get("ARM_NONE_EABI_PATH", "/opt/wonderful/toolchain/gcc-arm-none-eabi/bin")) / "arm-none-eabi-gcc"
    info = {
        "version": args.version, "commit": git("rev-parse", "HEAD"),
        "repository": "https://github.com/nextcode4u/NeoDS",
        "upstream": "https://github.com/DS-Homebrew/NeoDS",
        "upstream_commit": "6cd27250b217f244f31b31c33304a87ae35a518e",
        "sdk": "BlocksDS 1.25.0", "sdk_commit": "da93ad5cda6f3aea01769959b3ef7b3c5dd93673",
        "compiler": subprocess.check_output([str(compiler), "--version"], text=True).splitlines()[0],
        "binary_sha256": hashlib.sha256(binary.read_bytes()).hexdigest(),
    }
    manifest = (json.dumps(info, indent=2) + "\n").encode()
    notices = {p.relative_to(ROOT).as_posix(): p.read_bytes()
               for p in sorted((ROOT / "release-notices").rglob("*")) if p.is_file()}
    notices["readme.md"] = (ROOT / "readme.md").read_bytes()
    (out / "NeoDS.nds").write_bytes(binary.read_bytes())
    (out / "BUILD-INFO.json").write_bytes(manifest)
    for name, files in [(f"{stem}.zip", {"NeoDS.nds": binary.read_bytes(), "BUILD-INFO.json": manifest, **notices}),
                        ("licenses.zip", notices)]:
        with zipfile.ZipFile(out / name, "w", zipfile.ZIP_DEFLATED) as archive:
            for path, data in sorted(files.items()):
                record = zipfile.ZipInfo(path, (2026, 1, 1, 0, 0, 0))
                record.external_attr = 0o100644 << 16
                archive.writestr(record, data, compress_type=zipfile.ZIP_DEFLATED)
    source = subprocess.check_output(["git", "archive", "--format=tar", "--prefix=NeoDS/", "HEAD"], cwd=ROOT)
    with tarfile.open(fileobj=io.BytesIO(source)) as archive:
        assert "NeoDS/arm9/source/LaunchPath.c" in archive.getnames()
        assert not any(p.name.endswith(".exe") for p in archive)
    import gzip
    (out / f"{stem}-source.tar.gz").write_bytes(gzip.compress(source, mtime=0))
    (out / "SHA256SUMS").write_text("".join(
        f"{hashlib.sha256((out / name).read_bytes()).hexdigest()}  {name}\n"
        for name in sorted(names) if name != "SHA256SUMS"))
    print(f"Prepared {args.version} from {info['commit']} in {out}")


if __name__ == "__main__":
    main()
