import os
from flask import jsonify
import sys

def get_metrics():
    metrics = []
    try:
        for fname in os.listdir('/mnt/rami_pool'):
            if fname.startswith("rami_index_") and fname.endswith(".map"):
                path = os.path.join("/mnt/rami_pool", fname)
                with open(path) as f:
                    lines = f.readlines()
                    total = len(lines)
                    refs = sum(1 for line in lines if "REF" in line)
                    parts = fname.split("_")
                    if len(parts) > 2:
                        metrics.append({
                            "pid": parts[2],
                            "total_blocks": total,
                            "ref_blocks": refs
                        })
    except Exception as e:
        print(f"Error processing metrics: {e}", file=sys.stderr)
    return jsonify(metrics)

