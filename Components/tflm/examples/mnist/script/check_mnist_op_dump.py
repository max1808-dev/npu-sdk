#!/usr/bin/env python3
"""Inspect or compare raw MNIST operator dumps starting at 0x70050000."""

import argparse
from pathlib import Path
import struct

from check_nxnn_dump import difference


HEADER = struct.Struct("<5I")
RECORD = struct.Struct("<7I")
TENSOR = struct.Struct("<4I")
OPS = {1: "AVERAGE_POOL_2D", 3: "CONV_2D", 4: "DEPTHWISE_CONV_2D",
       6: "DEQUANTIZE", 9: "FULLY_CONNECTED", 22: "RESHAPE", 25: "SOFTMAX",
       40: "MEAN", 114: "QUANTIZE"}


def read_dump(path):
    data = Path(path).read_bytes()
    magic, version, used, count, dropped = HEADER.unpack_from(data)
    if magic != 0x504F4E4D or version != 1 or not HEADER.size <= used <= min(len(data), 0x20000):
        raise ValueError(f"{path}: invalid operator dump header")

    offset = HEADER.size
    records = []
    for _ in range(count):
        size, subgraph, op, builtin, phase, status, tensor_count = RECORD.unpack_from(data, offset)
        cursor, end = offset + RECORD.size, offset + size
        if not cursor <= end <= used or phase not in (0, 1):
            raise ValueError(f"{path}: invalid operator record")
        tensors = []
        for _ in range(tensor_count):
            index, dtype, rank, length = TENSOR.unpack_from(data, cursor)
            dims_start = cursor + TENSOR.size
            payload_start = dims_start + rank * 4
            cursor = payload_start + ((length + 3) & ~3)
            if cursor > end:
                raise ValueError(f"{path}: truncated tensor record")
            dims = struct.unpack_from(f"<{rank}i", data, dims_start)
            tensors.append(((index, dtype, dims), data[payload_start:payload_start + length]))
        if cursor != end:
            raise ValueError(f"{path}: invalid tensor payload length")
        records.append(((subgraph, op, builtin, phase, status), tensors))
        offset = end
    if offset != used:
        raise ValueError(f"{path}: record count does not match captured size")
    return records, dropped


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("dump")
    parser.add_argument("--baseline")
    args = parser.parse_args()
    try:
        records, dropped = read_dump(args.dump)
        reference, reference_dropped = read_dump(args.baseline) if args.baseline else (None, 0)
    except (OSError, ValueError, struct.error) as error:
        parser.error(str(error))

    print(f"{len(records)} operator input/output records, {dropped} dropped")
    failed = not records or bool(dropped or reference_dropped)
    if reference is not None and len(records) != len(reference):
        print(f"Baseline has {len(reference)} records, {reference_dropped} dropped")
        failed = True
    for i, (key, tensors) in enumerate(records):
        graph, op, builtin, phase, status = key
        name = OPS.get(builtin, f"builtin={builtin}")
        phase_name = ("input", "output")[phase]
        print(f"graph {graph} op {op} {name} {phase_name}: "
              f"{len(tensors)} tensors, {sum(len(data) for _, data in tensors)} bytes, status={status}")
        failed |= status != 0
        if reference is None or i >= len(reference):
            continue
        ref_key, ref_tensors = reference[i]
        if key != ref_key or len(tensors) != len(ref_tensors):
            print(f"  Baseline record differs: {ref_key}, {len(ref_tensors)} tensors")
            failed = True
            continue
        for slot, ((metadata, actual), (ref_metadata, expected)) in enumerate(zip(tensors, ref_tensors)):
            if metadata != ref_metadata:
                print(f"  Tensor slot {slot}: tensor ID, type or dimensions differ")
                failed = True
                continue
            index, dtype, dims = metadata
            shape = dims[-2:] if dtype in (3, 9) and len(dims) == 4 and all(dims[-2:]) else None
            issue = difference(f"tensor {index} (slot {slot})", actual, expected, shape)
            if issue:
                print(f"  {issue}")
                failed = True
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
