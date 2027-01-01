"""Compare a Go policy to the preceding round or run it with the usual GTP flags."""

import argparse
import csv
import difflib
import hashlib
import lzma
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent


def read_artifact(path, digest, *, allow_pointer=False):
    data = path.read_bytes()
    if data.startswith(b"version https://git-lfs.github.com/spec/v1\n"):
        if path.suffix == ".h" or (
            path.suffix == ".bin"
            and f"oid sha256:{digest}" not in data.decode().splitlines()
        ):
            raise ValueError(f"Unexpected LFS pointer: {path}")
        if allow_pointer:
            return None
        raise SystemExit(f"Run git lfs pull --include={path.relative_to(ROOT.parent)}")
    if path.suffix == ".xz":
        data = lzma.decompress(data)
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError(f"SHA-256 mismatch: {path}")
    return data


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("version", choices=["6.2", "6.3"])
    parser.add_argument("round", type=int)
    parser.add_argument(
        "--diff", action="store_true", help="Show the change since the previous round"
    )
    args, flags = parser.parse_known_args()
    base = ROOT / args.version
    with (base / "lineage.csv").open() as f:
        rows = list(csv.DictReader(f))
    if not 0 <= args.round < len(rows):
        parser.error("Choose a round from 0 to 300")
    if "--policy" in flags:
        parser.error("The round determines the policy file")
    row = rows[args.round]
    source = read_artifact(base / row["source"], row["source_sha256"])
    if args.diff:
        if not args.round or flags:
            parser.error("Use --diff with a round from 1 to 300 and no player flags")
        prev = rows[args.round - 1]
        before = read_artifact(base / prev["source"], prev["source_sha256"])
        first = int(row["first_seen"])
        if first == args.round:
            print("First appearance of this player")
        else:
            print(f"Same code and weights as round {first}")
        if prev["weights_sha256"] == row["weights_sha256"]:
            print(
                "Weights unchanged" if row["weights"] else "No weights in either round"
            )
        else:
            print(f"Weights: {prev['weights'] or 'none'} -> {row['weights'] or 'none'}")
        if source == before:
            print("Source unchanged")
        else:
            sys.stdout.writelines(
                difflib.unified_diff(
                    before.decode().splitlines(True),
                    source.decode().splitlines(True),
                    prev["source"],
                    row["source"],
                )
            )
        return

    with tempfile.TemporaryDirectory() as tmp:
        player = Path(tmp) / "player"
        (player.parent / "solution.h").write_bytes(source)
        if row["weights"]:
            data = read_artifact(base / row["weights"], row["weights_sha256"])
            policy = player.parent / "policy.bin"
            policy.write_bytes(data)
            flags.extend(["--policy", str(policy)])
        subprocess.run(
            ["make", "-s", "-C", ROOT, player], check=True, stdout=sys.stderr
        )
        sys.exit(subprocess.call([player, *flags]))


if __name__ == "__main__":
    main()
