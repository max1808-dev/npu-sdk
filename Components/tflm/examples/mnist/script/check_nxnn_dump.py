#!/usr/bin/env python3
"""Compare the tensors captured by a MNIST_NXNN_DUMP firmware build."""

import argparse
from pathlib import Path
import struct


HEADER = struct.Struct("<5I")
RECORD = struct.Struct("<23I")
LABELS = ("IFM", "WGT", "BIA", "QM", "QS", "NXNN OFM", "scalar OFM")


def read_dump(path):
    data = Path(path).read_bytes()
    if len(data) < HEADER.size:
        raise ValueError(f"{path}: truncated header")
    magic, version, used, count, dropped = HEADER.unpack_from(data)
    if magic != 0x4E584E44 or version != 1 or not HEADER.size <= used <= min(len(data), 65536):
        raise ValueError(f"{path}: invalid NXNN dump header")
    records = []
    offset = HEADER.size
    for _ in range(count):
        if offset + RECORD.size > used:
            raise ValueError(f"{path}: truncated record header")
        size, outcome, *fields = RECORD.unpack_from(data, offset)
        lengths = fields[-6:]
        cursor = offset + RECORD.size
        tensors = []
        for length in (*lengths, lengths[-1]):
            tensors.append(data[cursor:cursor + length])
            cursor += (length + 3) & ~3
        if cursor != offset + size or cursor > used:
            raise ValueError(f"{path}: invalid record length")
        records.append((outcome, fields, tensors))
        offset = cursor
    if offset != used:
        raise ValueError(f"{path}: record count does not match captured size")
    return records, dropped


def difference(label, actual, expected, shape=None):
    if len(actual) != len(expected):
        return f"{label}: length {len(actual)} vs {len(expected)}"
    for index, (a, b) in enumerate(zip(actual, expected)):
        if a != b:
            location = f"byte {index}"
            if shape:
                width, channels = shape
                pixel, channel = divmod(index, channels)
                y, x = divmod(pixel, width)
                location += f" (y={y}, x={x}, c={channel})"
            return f"{label}: {location}, 0x{a:02x} vs 0x{b:02x}"
    return None


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dump", help="raw DLM dump starting at 0x70070000")
    parser.add_argument("--baseline", help="optional second dump from the same ELF")
    args = parser.parse_args()
    try:
        records, dropped = read_dump(args.dump)
        baseline, baseline_dropped = read_dump(args.baseline) if args.baseline else (None, 0)
    except (OSError, ValueError) as error:
        parser.error(str(error))

    print(f"{len(records)} convolution records, {dropped} dropped")
    failed = not records or bool(dropped or baseline_dropped)
    if baseline is not None and len(records) != len(baseline):
        print(f"Baseline contains {len(baseline)} records, {baseline_dropped} dropped")
        failed = True
    for index, (outcome, fields, tensors) in enumerate(records, 1):
        shape = (fields[1] & 0xFFFF, fields[2] & 0xFFFF)
        issue = None
        if outcome in (1, 2):
            issue = difference("NXNN vs scalar OFM", tensors[5], tensors[6], shape)
        if outcome != 1 and not issue:
            issue = f"record outcome {outcome}"
        print(f"Conv {index}: {issue or f'{len(tensors[5])} output bytes match scalar'}")
        failed |= issue is not None
        if baseline is not None and index <= len(baseline):
            other_outcome, other_fields, other_tensors = baseline[index - 1]
            # Compare configuration and lengths independently of runtime pointers.
            if fields[:9] != other_fields[:9] or fields[-6:] != other_fields[-6:]:
                print("  Baseline configuration differs")
                failed = True
            for n, (a, b) in enumerate(zip(tensors, other_tensors)):
                if n >= 5 and (outcome not in (1, 2) or other_outcome not in (1, 2)):
                    continue
                issue = difference(LABELS[n], a, b, shape if n >= 5 else None)
                if issue:
                    print(f"  Baseline {issue}")
                    failed = True
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
