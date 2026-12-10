#!/usr/bin/env python3
"""Validate a 48 kHz A2-Lite model and generate a C coefficient header."""
import argparse
import json
import math
from pathlib import Path
import struct

KERNELS = [6]*14 + [15]*2 + [6]*7
DILATIONS = [1,3,7,17,41,101,239]*2 + [1,13] + [1,3,7,17,41,101,239]
COUNT = 1871

def require(condition, message):
    if not condition:
        raise ValueError(message)

def load(model, *, allow_container=True):
    require(isinstance(model, dict) and model.get("version") == "0.7.0" and
            model.get("sample_rate") == 48000, "need a v0.7.0, 48 kHz model")
    if model.get("architecture") == "SlimmableContainer":
        require(allow_container, "nested A2 containers are not supported")
        subs = model["config"]["submodels"]
        require(len(subs)==2 and [s["max_value"] for s in subs]==[0.5,1.0],
                "expected standard Lite/Full submodels")
        return load(subs[0]["model"], allow_container=False)
    require(model.get("architecture") == "WaveNet", "expected WaveNet")
    config = model["config"]
    require(config.get("condition_dsp") is None and config.get("head") is None and
            config.get("in_channels",1)==1 and config.get("out_channels",1)==1,
            "unsupported top-level shape")
    scale = config.get("head_scale")
    require(type(scale) in (float, int) and math.isfinite(scale), "expected finite head_scale")
    layers = config["layers"]
    require(len(layers)==1, "expected one layer array")
    layer = layers[0]
    for key in ("input_size", "condition_size", "groups_input", "groups_input_mixin"):
        value = layer.get(key, 1 if key.startswith("groups_") else None)
        require(type(value) is int and value == 1, "unsupported " + key)
    require(layer["channels"]==layer["bottleneck"]==3 and
            layer["kernel_sizes"]==KERNELS and layer["dilations"]==DILATIONS,
            "expected A2-Lite layer geometry")
    require(layer["activation"]==[{"type":"LeakyReLU","negative_slope":0.01}]*23,
            "expected 23 LeakyReLU activations")
    require(layer.get("gating_mode",["none"]*23)==["none"]*23 and
            layer.get("gated",False) is False and
            layer.get("secondary_activation",[None]*23)==[None]*23 and
            layer.get("slimmable") is None, "unsupported gating or slimmability")
    for key in ("head1x1", *(key for key in layer if key.endswith("_film"))):
        setting = layer.get(key)
        require(setting is None or setting is False or
                (isinstance(setting,dict) and setting.get("active") is False),
                "unsupported "+key)
    require(layer["layer1x1"]["active"] is True and layer["layer1x1"].get("groups",1)==1,
            "expected ungrouped residual mixer")
    head = layer["head"]
    require(head["out_channels"]==1 and head["kernel_size"]==16 and
            head.get("head_dilation",1)==1 and head["bias"] is True,
            "expected biased 16-tap mono head")
    weights = model["weights"]
    require(isinstance(weights,list) and len(weights)==COUNT, "expected 1871 weights")
    require(all(type(x) in (float,int) and math.isfinite(x) for x in weights),
            "weights must be finite")
    return struct.unpack("<1871f",struct.pack("<1871f",*weights))

def pack_for_device(weights):
    """Store convolution coefficients in the inner loop's tap-major order."""
    packed = list(weights)
    off = 3
    for kernel in KERNELS:
        for tap in range(kernel):
            for channel_pair in range(9):
                packed[off + tap * 9 + channel_pair] = weights[off + channel_pair * kernel + tap]
        off += 9 * kernel + 18
    return packed


def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input",type=Path)
    parser.add_argument("output",type=Path)
    parser.add_argument("--device", action="store_true", help="emit tap-major firmware coefficients")
    args=parser.parse_args()
    try:
        weights=load(json.loads(args.input.read_text(encoding="utf-8")))
        if args.device:
            weights = pack_for_device(weights)
        lines=["#ifndef AMPERO_NAM_A2_MODEL_WEIGHTS_H","#define AMPERO_NAM_A2_MODEL_WEIGHTS_H",
               '#include "nam_a2.h"', "static const float nam_a2_weights[NAM_A2_WEIGHTS] = {"]
        for i in range(0,len(weights),6):
            lines.append("    "+", ".join(x.hex()+"f" for x in weights[i:i+6])+",")
        args.output.write_text("\n".join(lines+["};","#endif",""]),encoding="utf-8")
    except (ValueError,TypeError,KeyError,AttributeError,OverflowError,OSError,struct.error) as exc:
        parser.exit(2,f"NAM import failed: {exc}\n")

if __name__=="__main__":
    main()
