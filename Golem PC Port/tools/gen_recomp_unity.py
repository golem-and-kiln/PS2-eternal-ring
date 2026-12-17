#!/usr/bin/env python3
"""Generate deterministic C++ unity translation units for out-of-tree PS2Recomp sources."""

import argparse
from pathlib import Path


def main() -> int:
    parser = argparse.ArgumentParser(description="Generate unity C++ shards from recompiled PS2 sources.")
    parser.add_argument("--src", required=True, help="Directory containing recompiled .cpp files")
    parser.add_argument("--out", required=True, help="Output directory for generated unity shards")
    parser.add_argument("--shards", type=int, default=32, help="Number of unity shards to generate")
    args = parser.parse_args()

    src_dir = Path(args.src).resolve()
    out_dir = Path(args.out).resolve()
    out_dir.mkdir(parents=True, exist_ok=True)

    if not src_dir.is_dir():
        raise SystemExit(f"Recomp source directory not found: {src_dir}")

    cpp_files = sorted(
        p for p in src_dir.glob("*.cpp")
        if p.name.lower() != "register_functions.cpp"
    )
    if not cpp_files:
        raise SystemExit(f"No recompiled .cpp files found in: {src_dir}")

    shard_count = max(1, min(args.shards, len(cpp_files)))
    buckets: list[list[Path]] = [[] for _ in range(shard_count)]
    for idx, path in enumerate(cpp_files):
        buckets[idx % shard_count].append(path)

    for shard_idx in range(args.shards):
        shard_path = out_dir / f"recomp_unity_{shard_idx:02d}.cpp"
        lines = [
            f"// Auto-generated unity shard {shard_idx:02d}/{args.shards:02d}\n",
            "#include <algorithm>\n",
        ]
        if shard_idx < shard_count:
            for cpp in buckets[shard_idx]:
                lines.append(f'#include "{cpp.as_posix()}"\n')
        new_text = "".join(lines)
        if shard_path.exists():
            try:
                if shard_path.read_text(encoding="utf-8") == new_text:
                    continue
            except OSError:
                pass
        shard_path.write_text(new_text, encoding="utf-8")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
