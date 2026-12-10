"""Prepare an unmodified-code copy of the legacy Arm Compiler CMSIS library."""

from pathlib import Path
import subprocess


def normalize_cmsis(archive: Path, destination: Path, gcc_path: str) -> Path:
    """Strip legacy debug metadata and rebuild the GNU archive symbol index."""
    # Arm Compiler 5 places some LOCAL entries after the ELF symbol table's
    # declared first non-local symbol; GNU ld rejects these objects. GNU
    # objcopy rewrites the metadata without changing allocatable sections.
    # Use the tools from the same GCC distribution, including on Windows.
    compiler = Path(gcc_path)
    stem = compiler.stem
    prefix, separator, _ = stem.rpartition("gcc")
    if not separator or not stem.endswith("gcc"):
        raise ValueError(f"expected an Arm GNU gcc executable, got {compiler.name}")
    staged = destination / (archive.stem + ".a")
    objcopy = compiler.with_name(prefix + "objcopy" + compiler.suffix)
    ranlib = compiler.with_name(prefix + "ranlib" + compiler.suffix)
    subprocess.run([str(objcopy), "--strip-debug", str(archive), str(staged)], check=True)
    subprocess.run([str(ranlib), str(staged)], check=True)
    return staged
