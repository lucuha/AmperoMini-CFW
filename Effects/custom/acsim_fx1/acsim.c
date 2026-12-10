/* C transcription of AcSim. Stock FX1 SHA-256: dc1dff9a8b24db0215bc68df692a017e17a5b4ef0290e8fa52b7d5b617f7f8be */
#include "ampero_effect.h"
#include "../stock_thumb_math.h"
#pragma clang fp contract(off)

static float state[160];

static const float knob_curve[] = {
    0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f, 0x0.0p+0f,
    0x0.0p+0f, 0x1.07314c0000000p-9f, 0x1.07314c0000000p-8f, 0x1.8ac9f20000000p-8f,
    0x1.07314c0000000p-7f, 0x1.48fda00000000p-7f, 0x1.8ac9f20000000p-7f, 0x1.cc96460000000p-7f,
    0x1.07314c0000000p-6f, 0x1.2817760000000p-6f, 0x1.48fda00000000p-6f, 0x1.69e3ca0000000p-6f,
    0x1.8ac9f20000000p-6f, 0x1.abb01c0000000p-6f, 0x1.cc96460000000p-6f, 0x1.ed7c700000000p-6f,
    0x1.0733660000000p-5f, 0x1.17a67a0000000p-5f, 0x1.2819900000000p-5f, 0x1.388ca40000000p-5f,
    0x1.48ffb80000000p-5f, 0x1.5972ce0000000p-5f, 0x1.69e5e20000000p-5f, 0x1.7a58f80000000p-5f,
    0x1.8acc0c0000000p-5f, 0x1.9b3f200000000p-5f, 0x1.abb2360000000p-5f, 0x1.bc254a0000000p-5f,
    0x1.cc98600000000p-5f, 0x1.dd0b740000000p-5f, 0x1.ed7e880000000p-5f, 0x1.fdf19e0000000p-5f,
    0x1.07325a0000000p-4f, 0x1.0f6be40000000p-4f, 0x1.17a56e0000000p-4f, 0x1.1fdef80000000p-4f,
    0x1.2819900000000p-4f, 0x1.30531a0000000p-4f, 0x1.388ca40000000p-4f, 0x1.40c62e0000000p-4f,
    0x1.48ffb80000000p-4f, 0x1.5139440000000p-4f, 0x1.5973da0000000p-4f, 0x1.61ad640000000p-4f,
    0x1.69e6ee0000000p-4f, 0x1.72207a0000000p-4f, 0x1.7a5b100000000p-4f, 0x1.82949a0000000p-4f,
    0x1.8acf320000000p-4f, 0x1.9308bc0000000p-4f, 0x1.9b43520000000p-4f, 0x1.a37cdc0000000p-4f,
    0x1.abb7740000000p-4f, 0x1.b3f20a0000000p-4f, 0x1.bc2ca20000000p-4f, 0x1.c4662c0000000p-4f,
    0x1.cca1ce0000000p-4f, 0x1.d4dc660000000p-4f, 0x1.dd16fc0000000p-4f, 0x1.e551940000000p-4f,
    0x1.ed8d360000000p-4f, 0x1.f5c8da0000000p-4f, 0x1.fe047e0000000p-4f, 0x1.0320100000000p-3f,
    0x1.073de20000000p-3f, 0x1.0b5c3a0000000p-3f, 0x1.0f7a920000000p-3f, 0x1.1398ea0000000p-3f,
    0x1.17b7420000000p-3f, 0x1.1bd6200000000p-3f, 0x1.1ff4fe0000000p-3f, 0x1.2413dc0000000p-3f,
    0x1.2833400000000p-3f, 0x1.2c52a40000000p-3f, 0x1.30728e0000000p-3f, 0x1.34927a0000000p-3f,
    0x1.38b2640000000p-3f, 0x1.3cd35a0000000p-3f, 0x1.40f3cc0000000p-3f, 0x1.4515480000000p-3f,
    0x1.4936c60000000p-3f, 0x1.4d58420000000p-3f, 0x1.517acc0000000p-3f, 0x1.559d560000000p-3f,
    0x1.59c0660000000p-3f, 0x1.5de3fc0000000p-3f, 0x1.6208180000000p-3f, 0x1.662c340000000p-3f,
    0x1.6a515c0000000p-3f, 0x1.6e770c0000000p-3f, 0x1.729dc80000000p-3f, 0x1.76c4820000000p-3f,
    0x1.7aec4a0000000p-3f, 0x1.7f14980000000p-3f, 0x1.833df20000000p-3f, 0x1.8767d40000000p-3f,
    0x1.8b92c00000000p-3f, 0x1.8fbeba0000000p-3f, 0x1.93eb3a0000000p-3f, 0x1.9818c60000000p-3f,
    0x1.9c47e40000000p-3f, 0x1.a0778a0000000p-3f, 0x1.a4a8c20000000p-3f, 0x1.a8db060000000p-3f,
    0x1.ad0edc0000000p-3f, 0x1.b143c00000000p-3f, 0x1.b579b00000000p-3f, 0x1.b9b1b80000000p-3f,
    0x1.bdeb520000000p-3f, 0x1.c226800000000p-3f, 0x1.c663420000000p-3f, 0x1.caa1940000000p-3f,
    0x1.cee2000000000p-3f, 0x1.d324860000000p-3f, 0x1.d769220000000p-3f, 0x1.dbaf540000000p-3f,
    0x1.dff8220000000p-3f, 0x1.e443920000000p-3f, 0x1.e891180000000p-3f, 0x1.ece1400000000p-3f,
    0x1.f134040000000p-3f, 0x1.f589f00000000p-3f, 0x1.f9e1f40000000p-3f, 0x1.fe3da20000000p-3f,
    0x1.014e3c0000000p-2f, 0x1.037ef60000000p-2f, 0x1.05b1c80000000p-2f, 0x1.07e62e0000000p-2f,
    0x1.0a1c680000000p-2f, 0x1.0c547a0000000p-2f, 0x1.0e8ea40000000p-2f, 0x1.10cae60000000p-2f,
    0x1.1309420000000p-2f, 0x1.1549fa0000000p-2f, 0x1.178cca0000000p-2f, 0x1.19d1f60000000p-2f,
    0x1.1c19c20000000p-2f, 0x1.1e642c0000000p-2f, 0x1.20b1780000000p-2f, 0x1.2301220000000p-2f,
    0x1.2553f00000000p-2f, 0x1.27a9a00000000p-2f, 0x1.2a02b80000000p-2f, 0x1.2c5eb40000000p-2f,
    0x1.2ebe160000000p-2f, 0x1.3120e20000000p-2f, 0x1.33875a0000000p-2f, 0x1.35f17c0000000p-2f,
    0x1.385f4a0000000p-2f, 0x1.3ad14a0000000p-2f, 0x1.3d47380000000p-2f, 0x1.3fc1580000000p-2f,
    0x1.423fee0000000p-2f, 0x1.44c2f80000000p-2f, 0x1.474aba0000000p-2f, 0x1.49d7340000000p-2f,
    0x1.4c68ec0000000p-2f, 0x1.4effa00000000p-2f, 0x1.519b900000000p-2f, 0x1.543d040000000p-2f,
    0x1.56e43a0000000p-2f, 0x1.5991360000000p-2f, 0x1.5c443a0000000p-2f, 0x1.5efd440000000p-2f,
    0x1.61bcdc0000000p-2f, 0x1.6483020000000p-2f, 0x1.67503c0000000p-2f, 0x1.6a24460000000p-2f,
    0x1.6cff640000000p-2f, 0x1.6fe21e0000000p-2f, 0x1.72cc700000000p-2f, 0x1.75bee40000000p-2f,
    0x1.78b9340000000p-2f, 0x1.7bbbe80000000p-2f, 0x1.7ec7860000000p-2f, 0x1.81dbca0000000p-2f,
    0x1.84f93c0000000p-2f, 0x1.88201c0000000p-2f, 0x1.8b506e0000000p-2f, 0x1.8e8af80000000p-2f,
    0x1.91cfbc0000000p-2f, 0x1.951efc0000000p-2f, 0x1.9878fa0000000p-2f, 0x1.9bddfc0000000p-2f,
    0x1.9f4e880000000p-2f, 0x1.a2cade0000000p-2f, 0x1.a653440000000p-2f, 0x1.a9e7fc0000000p-2f,
    0x1.ad898c0000000p-2f, 0x1.b137f40000000p-2f, 0x1.b4f3fe0000000p-2f, 0x1.b8bdaa0000000p-2f,
    0x1.bc957c0000000p-2f, 0x1.c07bfe0000000p-2f, 0x1.c471720000000p-2f, 0x1.c875d60000000p-2f,
    0x1.cc8a380000000p-2f, 0x1.d0ae960000000p-2f, 0x1.d4e37a0000000p-2f, 0x1.d929680000000p-2f,
    0x1.dd80a20000000p-2f, 0x1.e1e9b00000000p-2f, 0x1.e665160000000p-2f, 0x1.eaf31c0000000p-2f,
    0x1.ef94420000000p-2f, 0x1.f449120000000p-2f, 0x1.f912120000000p-2f, 0x1.fdefc80000000p-2f,
    0x1.01715c0000000p-1f, 0x1.03f5940000000p-1f, 0x1.0684f00000000p-1f, 0x1.091f920000000p-1f,
    0x1.0bc6000000000p-1f, 0x1.0e783a0000000p-1f, 0x1.1136a40000000p-1f, 0x1.1401a40000000p-1f,
    0x1.16d95a0000000p-1f, 0x1.19be2c0000000p-1f, 0x1.1cb07e0000000p-1f, 0x1.1fb04e0000000p-1f,
    0x1.22be480000000p-1f, 0x1.25da8c0000000p-1f, 0x1.29057e0000000p-1f, 0x1.2c3f820000000p-1f,
    0x1.2f88dc0000000p-1f, 0x1.32e1ce0000000p-1f, 0x1.364ae00000000p-1f, 0x1.39c4540000000p-1f,
    0x1.3d4e900000000p-1f, 0x1.40e9f60000000p-1f, 0x1.4496cc0000000p-1f, 0x1.4855980000000p-1f,
    0x1.4c26bc0000000p-1f, 0x1.500a9e0000000p-1f, 0x1.5401820000000p-1f, 0x1.580bee0000000p-1f,
    0x1.5c2a660000000p-1f, 0x1.605d320000000p-1f, 0x1.64a4b20000000p-1f, 0x1.69018e0000000p-1f,
    0x1.6d740c0000000p-1f, 0x1.71fcd20000000p-1f, 0x1.769c240000000p-1f, 0x1.7b52860000000p-1f,
    0x1.8020820000000p-1f, 0x1.85069a0000000p-1f, 0x1.8a05360000000p-1f, 0x1.8f1cfc0000000p-1f,
    0x1.944e300000000p-1f, 0x1.99999a0000000p-1f, 0x1.99999a0000000p-1f, 0x1.99999a0000000p-1f,
    0x0.0p+0f, 0x1.36e71c0000000p-9f, 0x1.36d6560000000p-8f, 0x1.d249e40000000p-8f,
    0x1.36d6560000000p-7f, 0x1.84901e0000000p-7f, 0x1.d241800000000p-7f, 0x1.0ffda40000000p-6f,
    0x1.36d6560000000p-6f, 0x1.5db33a0000000p-6f, 0x1.848bec0000000p-6f, 0x1.ab68ce0000000p-6f,
    0x1.d241800000000p-6f, 0x1.f91e640000000p-6f, 0x1.0ffda40000000p-5f, 0x1.2369fc0000000p-5f,
    0x1.36d86e0000000p-5f, 0x1.4a44c80000000p-5f, 0x1.5db33a0000000p-5f, 0x1.711f920000000p-5f,
    0x1.848e040000000p-5f, 0x1.97fa5e0000000p-5f, 0x1.ab68ce0000000p-5f, 0x1.bed5280000000p-5f,
    0x1.d2439a0000000p-5f, 0x1.e5b20c0000000p-5f, 0x1.f91e640000000p-5f, 0x1.06466c0000000p-4f,
    0x1.0ffc980000000p-4f, 0x1.19b3d00000000p-4f, 0x1.2369fc0000000p-4f, 0x1.2d21360000000p-4f,
    0x1.36d86e0000000p-4f, 0x1.408e9c0000000p-4f, 0x1.4a45d40000000p-4f, 0x1.53fc000000000p-4f,
    0x1.5db33a0000000p-4f, 0x1.676a720000000p-4f, 0x1.71209e0000000p-4f, 0x1.7ad7d80000000p-4f,
    0x1.848f100000000p-4f, 0x1.8e453e0000000p-4f, 0x1.97fc760000000p-4f, 0x1.a1b3ae0000000p-4f,
    0x1.ab6ae80000000p-4f, 0x1.b522200000000p-4f, 0x1.bed95a0000000p-4f, 0x1.c890920000000p-4f,
    0x1.d247cc0000000p-4f, 0x1.dbff040000000p-4f, 0x1.e5b63e0000000p-4f, 0x1.ef6d760000000p-4f,
    0x1.f924b00000000p-4f, 0x1.016e7a0000000p-3f, 0x1.064a160000000p-3f, 0x1.0b263a0000000p-3f,
    0x1.10025c0000000p-3f, 0x1.14de7e0000000p-3f, 0x1.19baa20000000p-3f, 0x1.1e96c40000000p-3f,
    0x1.2372e60000000p-3f, 0x1.284f900000000p-3f, 0x1.2d2c380000000p-3f, 0x1.3208e20000000p-3f,
    0x1.36e58a0000000p-3f, 0x1.3bc2ba0000000p-3f, 0x1.409fe80000000p-3f, 0x1.457d180000000p-3f,
    0x1.4a5a460000000p-3f, 0x1.4f37fc0000000p-3f, 0x1.5416380000000p-3f, 0x1.58f3ec0000000p-3f,
    0x1.5dd2280000000p-3f, 0x1.62b0ea0000000p-3f, 0x1.678fac0000000p-3f, 0x1.6c6ef40000000p-3f,
    0x1.714e3c0000000p-3f, 0x1.762e0a0000000p-3f, 0x1.7b0e5e0000000p-3f, 0x1.7fef3a0000000p-3f,
    0x1.84d0140000000p-3f, 0x1.89b1740000000p-3f, 0x1.8e935c0000000p-3f, 0x1.9375c80000000p-3f,
    0x1.9858360000000p-3f, 0x1.9d3bb00000000p-3f, 0x1.a21fb00000000p-3f, 0x1.a704bc0000000p-3f,
    0x1.abe9c80000000p-3f, 0x1.b0cfe20000000p-3f, 0x1.b5b6800000000p-3f, 0x1.ba9e2c0000000p-3f,
    0x1.bf865e0000000p-3f, 0x1.c46f9c0000000p-3f, 0x1.c959e60000000p-3f, 0x1.ce44b60000000p-3f,
    0x1.d3311a0000000p-3f, 0x1.d81e8a0000000p-3f, 0x1.dd0c800000000p-3f, 0x1.e1fc900000000p-3f,
    0x1.e6ed240000000p-3f, 0x1.ebdf4c0000000p-3f, 0x1.f0d3060000000p-3f, 0x1.f5c7ce0000000p-3f,
    0x1.fabeae0000000p-3f, 0x1.ffb69a0000000p-3f, 0x1.0258500000000p-2f, 0x1.04d61c0000000p-2f,
    0x1.0754f40000000p-2f, 0x1.09d4960000000p-2f, 0x1.0c55440000000p-2f, 0x1.0ed7400000000p-2f,
    0x1.115a080000000p-2f, 0x1.13de1e0000000p-2f, 0x1.1663840000000p-2f, 0x1.18ea3a0000000p-2f,
    0x1.1b723e0000000p-2f, 0x1.1dfb940000000p-2f, 0x1.2086380000000p-2f, 0x1.2312b20000000p-2f,
    0x1.25a07c0000000p-2f, 0x1.28301a0000000p-2f, 0x1.2ac14c0000000p-2f, 0x1.2d54540000000p-2f,
    0x1.2fe9740000000p-2f, 0x1.3280280000000p-2f, 0x1.3519380000000p-2f, 0x1.37b41c0000000p-2f,
    0x1.3a515c0000000p-2f, 0x1.3cf0fa0000000p-2f, 0x1.3f92b00000000p-2f, 0x1.4237040000000p-2f,
    0x1.44ddf80000000p-2f, 0x1.47878c0000000p-2f, 0x1.4a33be0000000p-2f, 0x1.4ce3160000000p-2f,
    0x1.4f954e0000000p-2f, 0x1.524a6a0000000p-2f, 0x1.5502ee0000000p-2f, 0x1.57be980000000p-2f,
    0x1.5a7dee0000000p-2f, 0x1.5d40aa0000000p-2f, 0x1.6007140000000p-2f, 0x1.62d16c0000000p-2f,
    0x1.659fb20000000p-2f, 0x1.68722a0000000p-2f, 0x1.6b48d40000000p-2f, 0x1.6e23f20000000p-2f,
    0x1.7103860000000p-2f, 0x1.73e7d20000000p-2f, 0x1.76d1180000000p-2f, 0x1.79bf5a0000000p-2f,
    0x1.7cb2960000000p-2f, 0x1.7fab960000000p-2f, 0x1.82a9d60000000p-2f, 0x1.85ae1c0000000p-2f,
    0x1.88b8280000000p-2f, 0x1.8bc87e0000000p-2f, 0x1.8ededa0000000p-2f, 0x1.91fc080000000p-2f,
    0x1.9520080000000p-2f, 0x1.984a940000000p-2f, 0x1.9b7cbc0000000p-2f, 0x1.9eb5f60000000p-2f,
    0x1.a1f70e0000000p-2f, 0x1.a540040000000p-2f, 0x1.a891180000000p-2f, 0x1.abea4e0000000p-2f,
    0x1.af4c6e0000000p-2f, 0x1.b2b7340000000p-2f, 0x1.b62b6a0000000p-2f, 0x1.b9a8ce0000000p-2f,
    0x1.bd2fe40000000p-2f, 0x1.c0c1340000000p-2f, 0x1.c45c780000000p-2f, 0x1.c802c00000000p-2f,
    0x1.cbb3840000000p-2f, 0x1.cf6fd20000000p-2f, 0x1.d337640000000p-2f, 0x1.d70b060000000p-2f,
    0x1.daeab80000000p-2f, 0x1.ded6fe0000000p-2f, 0x1.e2d01c0000000p-2f, 0x1.e6d6980000000p-2f,
    0x1.eaea740000000p-2f, 0x1.ef0cba0000000p-2f, 0x1.f33d2a0000000p-2f, 0x1.f77c460000000p-2f,
    0x1.fbca960000000p-2f, 0x1.0014500000000p-1f, 0x1.024b560000000p-1f, 0x1.048a7a0000000p-1f,
    0x1.06d2240000000p-1f, 0x1.0922740000000p-1f, 0x1.0b7bae0000000p-1f, 0x1.0dddf40000000p-1f,
    0x1.1049aa0000000p-1f, 0x1.12bef00000000p-1f, 0x1.153e0c0000000p-1f, 0x1.17c73e0000000p-1f,
    0x1.1a5acc0000000p-1f, 0x1.1cf91a0000000p-1f, 0x1.1fa2280000000p-1f, 0x1.2256580000000p-1f,
    0x1.2516120000000p-1f, 0x1.27e1760000000p-1f, 0x1.2ab8e80000000p-1f, 0x1.2d9cae0000000p-1f,
    0x1.308d080000000p-1f, 0x1.338a5c0000000p-1f, 0x1.3694cc0000000p-1f, 0x1.39acde0000000p-1f,
    0x1.3cd2d40000000p-1f, 0x1.4006f20000000p-1f, 0x1.4349be0000000p-1f, 0x1.469b5a0000000p-1f,
    0x1.49fc2a0000000p-1f, 0x1.4d6c940000000p-1f, 0x1.50ed1c0000000p-1f, 0x1.547de60000000p-1f,
    0x1.581f540000000p-1f, 0x1.5bd1ee0000000p-1f, 0x1.5f95f60000000p-1f, 0x1.636bf40000000p-1f,
    0x1.67544c0000000p-1f, 0x1.6b4f400000000p-1f, 0x1.6f5d780000000p-1f, 0x1.737f180000000p-1f,
    0x1.77b4e60000000p-1f, 0x1.7bff040000000p-1f, 0x1.805e1c0000000p-1f, 0x1.84d2920000000p-1f,
    0x1.895cc80000000p-1f, 0x1.8dfd480000000p-1f, 0x1.92b4b80000000p-1f, 0x1.97835a0000000p-1f,
    0x1.9c69b60000000p-1f, 0x1.a168720000000p-1f, 0x1.a67ff60000000p-1f, 0x1.abb0e60000000p-1f,
    0x1.b0fba80000000p-1f, 0x1.b660e60000000p-1f, 0x1.bbe1000000000p-1f, 0x1.c17cc40000000p-1f,
    0x1.c734940000000p-1f, 0x1.cd09180000000p-1f, 0x1.d2faf80000000p-1f, 0x1.d90abc0000000p-1f,
    0x1.df38e60000000p-1f, 0x1.e586440000000p-1f, 0x1.ebf37c0000000p-1f, 0x1.f281120000000p-1f,
    0x1.f92fb20000000p-1f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f, 0x1.0000000000000p+0f,
    0x1.99999a0000000p-5f, 0x1.99999a0000000p-5f, 0x1.99999a0000000p-5f, 0x1.a363b20000000p-5f,
    0x1.ad2dcc0000000p-5f, 0x1.b6f9fc0000000p-5f, 0x1.c0c4160000000p-5f, 0x1.ca8e2e0000000p-5f,
    0x1.d458460000000p-5f, 0x1.de24780000000p-5f, 0x1.e7ee920000000p-5f, 0x1.f1b8aa0000000p-5f,
    0x1.fb82c20000000p-5f, 0x1.02a66e0000000p-4f, 0x1.078c860000000p-4f, 0x1.0c71920000000p-4f,
    0x1.1156a00000000p-4f, 0x1.163bac0000000p-4f, 0x1.1b21c40000000p-4f, 0x1.2006d00000000p-4f,
    0x1.24ebde0000000p-4f, 0x1.29d0ea0000000p-4f, 0x1.2eb5f60000000p-4f, 0x1.339c0e0000000p-4f,
    0x1.38811c0000000p-4f, 0x1.3d66280000000p-4f, 0x1.424b340000000p-4f, 0x1.47314c0000000p-4f,
    0x1.4c165a0000000p-4f, 0x1.50fb660000000p-4f, 0x1.55e0720000000p-4f, 0x1.5ac57e0000000p-4f,
    0x1.5fab960000000p-4f, 0x1.6490a40000000p-4f, 0x1.6975b00000000p-4f, 0x1.6e5abc0000000p-4f,
    0x1.7340d40000000p-4f, 0x1.7825e20000000p-4f, 0x1.7d0aee0000000p-4f, 0x1.81effa0000000p-4f,
    0x1.86d6120000000p-4f, 0x1.8bbb200000000p-4f, 0x1.90a02c0000000p-4f, 0x1.9586440000000p-4f,
    0x1.9a6b500000000p-4f, 0x1.9f516a0000000p-4f, 0x1.a436760000000p-4f, 0x1.a91b820000000p-4f,
    0x1.ae019c0000000p-4f, 0x1.b2e6a80000000p-4f, 0x1.b7ccc00000000p-4f, 0x1.bcb1cc0000000p-4f,
    0x1.c197e60000000p-4f, 0x1.c67dfe0000000p-4f, 0x1.cb630a0000000p-4f, 0x1.d049240000000p-4f,
    0x1.d52f3c0000000p-4f, 0x1.da15540000000p-4f, 0x1.defb6e0000000p-4f, 0x1.e3e1860000000p-4f,
    0x1.e8c7a00000000p-4f, 0x1.edaec40000000p-4f, 0x1.f294de0000000p-4f, 0x1.f77c020000000p-4f,
    0x1.fc63280000000p-4f, 0x1.00a4a00000000p-3f, 0x1.0318320000000p-3f, 0x1.058c4c0000000p-3f,
    0x1.07ffde0000000p-3f, 0x1.0a73f80000000p-3f, 0x1.0ce8100000000p-3f, 0x1.0f5c280000000p-3f,
    0x1.11d0420000000p-3f, 0x1.1444e00000000p-3f, 0x1.16b9800000000p-3f, 0x1.192e1e0000000p-3f,
    0x1.1ba2be0000000p-3f, 0x1.1e17e40000000p-3f, 0x1.208d8e0000000p-3f, 0x1.23033a0000000p-3f,
    0x1.2578e60000000p-3f, 0x1.27ee920000000p-3f, 0x1.2a654a0000000p-3f, 0x1.2cdc020000000p-3f,
    0x1.2f52ba0000000p-3f, 0x1.31c9f80000000p-3f, 0x1.3441360000000p-3f, 0x1.36b9800000000p-3f,
    0x1.3931ca0000000p-3f, 0x1.3baa9c0000000p-3f, 0x1.3e236c0000000p-3f, 0x1.409d4a0000000p-3f,
    0x1.4317260000000p-3f, 0x1.4592100000000p-3f, 0x1.480cfa0000000p-3f, 0x1.4a88f00000000p-3f,
    0x1.4d056c0000000p-3f, 0x1.4f826e0000000p-3f, 0x1.51fff80000000p-3f, 0x1.547e8c0000000p-3f,
    0x1.56fda80000000p-3f, 0x1.597d4a0000000p-3f, 0x1.5bfe7e0000000p-3f, 0x1.5e7fb20000000p-3f,
    0x1.61027a0000000p-3f, 0x1.6385c60000000p-3f, 0x1.660aa60000000p-3f, 0x1.68900c0000000p-3f,
    0x1.6b17040000000p-3f, 0x1.6d9e840000000p-3f, 0x1.70281c0000000p-3f, 0x1.72b23a0000000p-3f,
    0x1.753dea0000000p-3f, 0x1.77cb2e0000000p-3f, 0x1.7a5a040000000p-3f, 0x1.7ce9e60000000p-3f,
    0x1.7f7be20000000p-3f, 0x1.820ee80000000p-3f, 0x1.84a4900000000p-3f, 0x1.873b420000000p-3f,
    0x1.89d4960000000p-3f, 0x1.8c6f7a0000000p-3f, 0x1.8f0c780000000p-3f, 0x1.91ab8e0000000p-3f,
    0x1.944d440000000p-3f, 0x1.96f1120000000p-3f, 0x1.9996fa0000000p-3f, 0x1.9c40080000000p-3f,
    0x1.9eebb40000000p-3f, 0x1.a199fe0000000p-3f, 0x1.a44ae80000000p-3f, 0x1.a6ff7e0000000p-3f,
    0x1.a9b6b20000000p-3f, 0x1.ac710c0000000p-3f, 0x1.af2f120000000p-3f, 0x1.b1f0c40000000p-3f,
    0x1.b4b59a0000000p-3f, 0x1.b77ea20000000p-3f, 0x1.ba4b560000000p-3f, 0x1.bd1c3a0000000p-3f,
    0x1.bff1520000000p-3f, 0x1.c2ca9a0000000p-3f, 0x1.c5a89c0000000p-3f, 0x1.c88ace0000000p-3f,
    0x1.cb72c60000000p-3f, 0x1.ce5eee0000000p-3f, 0x1.d150da0000000p-3f, 0x1.d448060000000p-3f,
    0x1.d744f60000000p-3f, 0x1.da47aa0000000p-3f, 0x1.dd50220000000p-3f, 0x1.e05ee60000000p-3f,
    0x1.e373f40000000p-3f, 0x1.e68fd20000000p-3f, 0x1.e9b2800000000p-3f, 0x1.ecdc880000000p-3f,
    0x1.f00d5e0000000p-3f, 0x1.f346140000000p-3f, 0x1.f686a40000000p-3f, 0x1.f9cf140000000p-3f,
    0x1.fd1fe60000000p-3f, 0x1.003cd20000000p-2f, 0x1.01ede20000000p-2f, 0x1.03a3a80000000p-2f,
    0x1.055e280000000p-2f, 0x1.071da40000000p-2f, 0x1.08e21a0000000p-2f, 0x1.0aab8a0000000p-2f,
    0x1.0c7a7c0000000p-2f, 0x1.0e4ef00000000p-2f, 0x1.1029280000000p-2f, 0x1.1208e20000000p-2f,
    0x1.13eee60000000p-2f, 0x1.15db340000000p-2f, 0x1.17cd8a0000000p-2f, 0x1.19c6b00000000p-2f,
    0x1.1bc6a80000000p-2f, 0x1.1dcd700000000p-2f, 0x1.1fdb900000000p-2f, 0x1.21f1060000000p-2f,
    0x1.240e180000000p-2f, 0x1.2632c20000000p-2f, 0x1.285f8e0000000p-2f, 0x1.2a94bc0000000p-2f,
    0x1.2cd24e0000000p-2f, 0x1.2f18860000000p-2f, 0x1.3167ec0000000p-2f, 0x1.33c03c0000000p-2f,
    0x1.36223e0000000p-2f, 0x1.388df40000000p-2f, 0x1.3b039e0000000p-2f, 0x1.3d83840000000p-2f,
    0x1.400de40000000p-2f, 0x1.42a3480000000p-2f, 0x1.4543ae0000000p-2f, 0x1.47ef5a0000000p-2f,
    0x1.4aa6d20000000p-2f, 0x1.4d6a5a0000000p-2f, 0x1.5039f00000000p-2f, 0x1.53165e0000000p-2f,
    0x1.55ffe60000000p-2f, 0x1.58f68c0000000p-2f, 0x1.5bfad20000000p-2f, 0x1.5f0cfe0000000p-2f,
    0x1.622d940000000p-2f, 0x1.655cda0000000p-2f, 0x1.689b520000000p-2f, 0x1.6be9000000000p-2f,
    0x1.6f46aa0000000p-2f, 0x1.72b4960000000p-2f, 0x1.7633060000000p-2f, 0x1.79c23c0000000p-2f,
    0x1.7d63460000000p-2f, 0x1.8115e00000000p-2f, 0x1.84dad40000000p-2f, 0x1.88b2640000000p-2f,
    0x1.8c9d5a0000000p-2f, 0x1.909bb60000000p-2f, 0x1.94ae000000000p-2f, 0x1.98d4fe0000000p-2f,
    0x1.9d11380000000p-2f, 0x1.a162ae0000000p-2f, 0x1.a5ca2a0000000p-2f, 0x1.aa48300000000p-2f,
    0x1.aedd480000000p-2f, 0x1.b389f80000000p-2f, 0x1.b84ec60000000p-2f, 0x1.bd2bf60000000p-2f,
    0x1.c222920000000p-2f, 0x1.c732e00000000p-2f, 0x1.cc5d640000000p-2f, 0x1.d1a2e80000000p-2f,
    0x1.d703f20000000p-2f, 0x1.dc814e0000000p-2f, 0x1.e21af80000000p-2f, 0x1.e7d2420000000p-2f,
    0x1.eda7b00000000p-2f, 0x1.f39b880000000p-2f, 0x1.f9ae920000000p-2f, 0x1.ffe1da0000000p-2f,
    0x1.031ad20000000p-1f, 0x1.06555c0000000p-1f, 0x1.09a1120000000p-1f, 0x1.0cfe160000000p-1f,
    0x1.106cca0000000p-1f, 0x1.13edb80000000p-1f, 0x1.1781200000000p-1f, 0x1.1b27680000000p-1f,
    0x1.1ee0f40000000p-1f, 0x1.22ae2a0000000p-1f, 0x1.268f8e0000000p-1f, 0x1.2a85660000000p-1f,
    0x1.2e90140000000p-1f, 0x1.32b0200000000p-1f, 0x1.32b0200000000p-1f, 0x1.32b0200000000p-1f,
};

static void init(uint16_t *knob, uint16_t *tap)
{
    (void)tap;
    uintptr_t r0 = 0, r1 = 0, r2 = 0, r3 = 0;
    float s0 = 0, s1 = 0;
    int c = 0, n = 0, v = 0, z = 0;
    r0 = (uintptr_t)knob;
    r1 = *(uint16_t *)(r0 + (0)); /* 0x23958: ldrh r1, [r0] */
    r3 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x2395a: ldr r3, [pc, #0x244] */
    r2 = (uintptr_t)((uint8_t *)state + 0); /* 0x2395c: ldr r2, [pc, #0x23c] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x2395e: add.w r1, r3, r1, lsl #2 */
    r3 = r3 - (0x400); /* 0x23962: sub.w r3, r3, #0x400 */
    s1 = *(float *)(r1 + (0)); /* 0x23966: vldr s1, [r1] */
    s0 = 1.000000e+00f; /* 0x2396a: vmov.f32 s0, #1.000000e+00 */
    *(float *)(r2 + (8)) = s1; /* 0x2396e: vstr s1, [r2, #8] */
    r1 = *(uint16_t *)(r0 + (0x2)); /* 0x23972: ldrh r1, [r0, #0x2] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x23974: add.w r1, r3, r1, lsl #2 */
    r3 = r3 - (0x400); /* 0x23978: sub.w r3, r3, #0x400 */
    s1 = *(float *)(r1 + (0)); /* 0x2397c: vldr s1, [r1] */
    *(float *)(r2 + (16)) = s1; /* 0x23980: vstr s1, [r2, #16] */
    r1 = *(uint16_t *)(r0 + (0x4)); /* 0x23984: ldrh r1, [r0, #0x4] */
    r1 = r3 + (((uint32_t)r1 << 2)); /* 0x23986: add.w r1, r3, r1, lsl #2 */
    s1 = *(float *)(r1 + (0)); /* 0x2398a: vldr s1, [r1] */
    *(float *)(r2 + (24)) = s1; /* 0x2398e: vstr s1, [r2, #24] */
    r0 = *(uint16_t *)(r0 + (0x6)); /* 0x23992: ldrh r0, [r0, #0x6] */
    flags_sub(r0, 0x0, &n, &z, &c, &v); /* 0x23994: cmp r0, #0x0 */
    ; /* 0x23996: itt eq */
    if (z) { s1 = 0x0.0p+0f; } /* 0x23998: vldreq s1, [pc, #520] */
    if (z) { *(float *)(r2 + (32)) = s1; } /* 0x2399c: vstreq s1, [r2, #32] */
    if (z) { goto L239c4; } /* 0x239a0: beq 0x239c4 */
    flags_sub(r0, 0x1, &n, &z, &c, &v); /* 0x239a2: cmp r0, #0x1 */
    ; /* 0x239a4: it eq */
    if (z) { *(float *)(r2 + (32)) = s0; } /* 0x239a6: vstreq s0, [r2, #32] */
    if (z) { goto L239c4; } /* 0x239aa: beq 0x239c4 */
    flags_sub(r0, 0x2, &n, &z, &c, &v); /* 0x239ac: cmp r0, #0x2 */
    ; /* 0x239ae: it eq */
    if (z) { s1 = 2.000000e+00f; } /* 0x239b0: vmoveq.f32 s1, #2.000000e+00 */
    if (z) { goto L239c0; } /* 0x239b4: beq 0x239c0 */
    flags_sub(r0, 0x4, &n, &z, &c, &v); /* 0x239b6: cmp r0, #0x4 */
    ; /* 0x239b8: it eq */
    if (z) { s1 = 3.000000e+00f; } /* 0x239ba: vmoveq.f32 s1, #3.000000e+00 */
    if (!z) { goto L239c4; } /* 0x239be: bne 0x239c4 */
L239c0: *(float *)(r2 + (32)) = s1; /* 0x239c0: vstr s1, [r2, #32] */
L239c4: r1 = (uintptr_t)((uint8_t *)state + 172); /* 0x239c4: ldr r1, [pc, #0x1e0] */
    r0 = 0x0; z = (r0 == 0); n = ((int32_t)r0 < 0); /* 0x239c6: movs r0, #0x0 */
    *(uint8_t *)(r2 + (0)) = r0; /* 0x239c8: strb r0, [r2] */
    *(AliasWord *)(r1 + (0)) = r0; /* 0x239ca: str r0, [r1] */
    *(AliasWord *)(r1 + (0x4)) = r0; /* 0x239cc: str r0, [r1, #0x4] */
    *(AliasWord *)(r1 + (0x8)) = r0; /* 0x239ce: str r0, [r1, #0x8] */
    *(AliasWord *)(r1 + (0xc)) = r0; /* 0x239d0: str r0, [r1, #0xc] */
    *(AliasWord *)(r1 + (0x10)) = r0; /* 0x239d2: str r0, [r1, #0x10] */
    *(AliasWord *)(r1 + (0x14)) = r0; /* 0x239d4: str r0, [r1, #0x14] */
    *(AliasWord *)(r1 + (0x18)) = r0; /* 0x239d6: str r0, [r1, #0x18] */
    *(AliasWord *)(r1 + (0x1c)) = r0; /* 0x239d8: str r0, [r1, #0x1c] */
    *(AliasWord *)(r1 + (0x20)) = r0; /* 0x239da: str r0, [r1, #0x20] */
    *(AliasWord *)(r1 + (0x24)) = r0; /* 0x239dc: str r0, [r1, #0x24] */
    *(AliasWord *)(r1 + (0x28)) = r0; /* 0x239de: str r0, [r1, #0x28] */
    *(AliasWord *)(r1 + (0x2c)) = r0; /* 0x239e0: str r0, [r1, #0x2c] */
    *(AliasWord *)(r1 + (0x30)) = r0; /* 0x239e2: str r0, [r1, #0x30] */
    *(AliasWord *)(r1 + (0x34)) = r0; /* 0x239e4: str r0, [r1, #0x34] */
    *(AliasWord *)(r1 + (0x38)) = r0; /* 0x239e6: str r0, [r1, #0x38] */
    *(AliasWord *)(r1 + (0x3c)) = r0; /* 0x239e8: str r0, [r1, #0x3c] */
    *(AliasWord *)(r1 + (0x40)) = r0; /* 0x239ea: str r0, [r1, #0x40] */
    *(AliasWord *)(r1 + (0x44)) = r0; /* 0x239ec: str r0, [r1, #0x44] */
    *(AliasWord *)(r1 + (0x48)) = r0; /* 0x239ee: str r0, [r1, #0x48] */
    *(AliasWord *)(r1 + (0x4c)) = r0; /* 0x239f0: str r0, [r1, #0x4c] */
    *(AliasWord *)(r1 + (0x50)) = r0; /* 0x239f2: str r0, [r1, #0x50] */
    *(AliasWord *)(r1 + (0x54)) = r0; /* 0x239f4: str r0, [r1, #0x54] */
    *(AliasWord *)(r1 + (0x58)) = r0; /* 0x239f6: str r0, [r1, #0x58] */
    *(AliasWord *)(r1 + (0x5c)) = r0; /* 0x239f8: str r0, [r1, #0x5c] */
    *(AliasWord *)(r1 + (0x60)) = r0; /* 0x239fa: str r0, [r1, #0x60] */
    *(AliasWord *)(r1 + (0x64)) = r0; /* 0x239fc: str r0, [r1, #0x64] */
    *(AliasWord *)(r1 + (0x68)) = r0; /* 0x239fe: str r0, [r1, #0x68] */
    *(AliasWord *)(r1 + (0x6c)) = r0; /* 0x23a00: str r0, [r1, #0x6c] */
    *(AliasWord *)(r1 + (0x70)) = r0; /* 0x23a02: str r0, [r1, #0x70] */
    *(AliasWord *)(r1 + (0x74)) = r0; /* 0x23a04: str r0, [r1, #0x74] */
    *(AliasWord *)(r1 + (0x78)) = r0; /* 0x23a06: str r0, [r1, #0x78] */
    *(AliasWord *)(r1 + (0x7c)) = r0; /* 0x23a08: str r0, [r1, #0x7c] */
    *(AliasWord *)(r1 + (0x80)) = r0; /* 0x23a0a: str.w r0, [r1, #0x80] */
    *(AliasWord *)(r1 + (0x84)) = r0; /* 0x23a0e: str.w r0, [r1, #0x84] */
    *(AliasWord *)(r1 + (0x88)) = r0; /* 0x23a12: str.w r0, [r1, #0x88] */
    *(AliasWord *)(r1 + (0x8c)) = r0; /* 0x23a16: str.w r0, [r1, #0x8c] */
    *(AliasWord *)(r1 + (0x90)) = r0; /* 0x23a1a: str.w r0, [r1, #0x90] */
    *(AliasWord *)(r1 + (0x94)) = r0; /* 0x23a1e: str.w r0, [r1, #0x94] */
    *(AliasWord *)(r1 + (0x98)) = r0; /* 0x23a22: str.w r0, [r1, #0x98] */
    *(AliasWord *)(r1 + (0x9c)) = r0; /* 0x23a26: str.w r0, [r1, #0x9c] */
    *(AliasWord *)(r1 + (0xa0)) = r0; /* 0x23a2a: str.w r0, [r1, #0xa0] */
    *(AliasWord *)(r1 + (0xa4)) = r0; /* 0x23a2e: str.w r0, [r1, #0xa4] */
    *(AliasWord *)(r1 + (0xa8)) = r0; /* 0x23a32: str.w r0, [r1, #0xa8] */
    *(AliasWord *)(r1 + (0xac)) = r0; /* 0x23a36: str.w r0, [r1, #0xac] */
    *(AliasWord *)(r1 + (0xb0)) = r0; /* 0x23a3a: str.w r0, [r1, #0xb0] */
    *(AliasWord *)(r1 + (0xb4)) = r0; /* 0x23a3e: str.w r0, [r1, #0xb4] */
    *(AliasWord *)(r1 + (0xb8)) = r0; /* 0x23a42: str.w r0, [r1, #0xb8] */
    *(AliasWord *)(r1 + (0xbc)) = r0; /* 0x23a46: str.w r0, [r1, #0xbc] */
    *(AliasWord *)(r1 + (0xc0)) = r0; /* 0x23a4a: str.w r0, [r1, #0xc0] */
    *(AliasWord *)(r1 + (0xc4)) = r0; /* 0x23a4e: str.w r0, [r1, #0xc4] */
    *(AliasWord *)(r1 + (0xc8)) = r0; /* 0x23a52: str.w r0, [r1, #0xc8] */
    *(AliasWord *)(r1 + (0xcc)) = r0; /* 0x23a56: str.w r0, [r1, #0xcc] */
    *(AliasWord *)(r1 + (0xd0)) = r0; /* 0x23a5a: str.w r0, [r1, #0xd0] */
    *(AliasWord *)(r1 + (0xd4)) = r0; /* 0x23a5e: str.w r0, [r1, #0xd4] */
    *(AliasWord *)(r1 + (0xd8)) = r0; /* 0x23a62: str.w r0, [r1, #0xd8] */
    *(AliasWord *)(r1 + (0xdc)) = r0; /* 0x23a66: str.w r0, [r1, #0xdc] */
    *(AliasWord *)(r1 + (0xe0)) = r0; /* 0x23a6a: str.w r0, [r1, #0xe0] */
    *(AliasWord *)(r1 + (0xe4)) = r0; /* 0x23a6e: str.w r0, [r1, #0xe4] */
    *(AliasWord *)(r1 + (0xe8)) = r0; /* 0x23a72: str.w r0, [r1, #0xe8] */
    *(AliasWord *)(r1 + (0xec)) = r0; /* 0x23a76: str.w r0, [r1, #0xec] */
    *(AliasWord *)(r2 + (0x2c)) = r0; /* 0x23a7a: str r0, [r2, #0x2c] */
    *(AliasWord *)(r2 + (0x30)) = r0; /* 0x23a7c: str r0, [r2, #0x30] */
    *(AliasWord *)(r2 + (0x34)) = r0; /* 0x23a7e: str r0, [r2, #0x34] */
    *(AliasWord *)(r2 + (0x38)) = r0; /* 0x23a80: str r0, [r2, #0x38] */
    *(AliasWord *)(r2 + (0x3c)) = r0; /* 0x23a82: str r0, [r2, #0x3c] */
    *(AliasWord *)(r2 + (0x40)) = r0; /* 0x23a84: str r0, [r2, #0x40] */
    *(AliasWord *)(r2 + (0x44)) = r0; /* 0x23a86: str r0, [r2, #0x44] */
    *(AliasWord *)(r2 + (0x48)) = r0; /* 0x23a88: str r0, [r2, #0x48] */
    *(AliasWord *)(r2 + (0x4c)) = r0; /* 0x23a8a: str r0, [r2, #0x4c] */
    *(AliasWord *)(r2 + (0x50)) = r0; /* 0x23a8c: str r0, [r2, #0x50] */
    *(AliasWord *)(r2 + (0x54)) = r0; /* 0x23a8e: str r0, [r2, #0x54] */
    *(AliasWord *)(r2 + (0x58)) = r0; /* 0x23a90: str r0, [r2, #0x58] */
    *(AliasWord *)(r1 + (0xf0)) = r0; /* 0x23a92: str.w r0, [r1, #0xf0] */
    *(AliasWord *)(r1 + (0xf4)) = r0; /* 0x23a96: str.w r0, [r1, #0xf4] */
    *(AliasWord *)(r1 + (0xf8)) = r0; /* 0x23a9a: str.w r0, [r1, #0xf8] */
    *(AliasWord *)(r1 + (0xfc)) = r0; /* 0x23a9e: str.w r0, [r1, #0xfc] */
    *(AliasWord *)(r1 + (0x100)) = r0; /* 0x23aa2: str.w r0, [r1, #0x100] */
    *(AliasWord *)(r1 + (0x104)) = r0; /* 0x23aa6: str.w r0, [r1, #0x104] */
    *(AliasWord *)(r1 + (0x108)) = r0; /* 0x23aaa: str.w r0, [r1, #0x108] */
    *(AliasWord *)(r1 + (0x10c)) = r0; /* 0x23aae: str.w r0, [r1, #0x10c] */
    *(AliasWord *)(r1 + (0x110)) = r0; /* 0x23ab2: str.w r0, [r1, #0x110] */
    *(AliasWord *)(r1 + (0x114)) = r0; /* 0x23ab6: str.w r0, [r1, #0x114] */
    *(AliasWord *)(r1 + (0x118)) = r0; /* 0x23aba: str.w r0, [r1, #0x118] */
    *(AliasWord *)(r1 + (0x11c)) = r0; /* 0x23abe: str.w r0, [r1, #0x11c] */
    *(AliasWord *)(r1 + (0x120)) = r0; /* 0x23ac2: str.w r0, [r1, #0x120] */
    *(AliasWord *)(r1 + (0x124)) = r0; /* 0x23ac6: str.w r0, [r1, #0x124] */
    *(AliasWord *)(r1 + (0x128)) = r0; /* 0x23aca: str.w r0, [r1, #0x128] */
    *(AliasWord *)(r1 + (0x12c)) = r0; /* 0x23ace: str.w r0, [r1, #0x12c] */
    *(AliasWord *)(r1 + (0x130)) = r0; /* 0x23ad2: str.w r0, [r1, #0x130] */
    *(AliasWord *)(r1 + (0x134)) = r0; /* 0x23ad6: str.w r0, [r1, #0x134] */
    *(AliasWord *)(r2 + (0x5c)) = r0; /* 0x23ada: str r0, [r2, #0x5c] */
    *(AliasWord *)(r2 + (0x60)) = r0; /* 0x23adc: str r0, [r2, #0x60] */
    *(AliasWord *)(r2 + (0x64)) = r0; /* 0x23ade: str r0, [r2, #0x64] */
    *(AliasWord *)(r2 + (0x68)) = r0; /* 0x23ae0: str r0, [r2, #0x68] */
    *(AliasWord *)(r2 + (0x6c)) = r0; /* 0x23ae2: str r0, [r2, #0x6c] */
    *(AliasWord *)(r2 + (0x70)) = r0; /* 0x23ae4: str r0, [r2, #0x70] */
    *(AliasWord *)(r2 + (0x74)) = r0; /* 0x23ae6: str r0, [r2, #0x74] */
    *(AliasWord *)(r2 + (0x78)) = r0; /* 0x23ae8: str r0, [r2, #0x78] */
    *(AliasWord *)(r2 + (0x7c)) = r0; /* 0x23aea: str r0, [r2, #0x7c] */
    *(AliasWord *)(r2 + (0x80)) = r0; /* 0x23aec: str.w r0, [r2, #0x80] */
    *(AliasWord *)(r2 + (0x84)) = r0; /* 0x23af0: str.w r0, [r2, #0x84] */
    *(AliasWord *)(r2 + (0x88)) = r0; /* 0x23af4: str.w r0, [r2, #0x88] */
    *(AliasWord *)(r1 + (0x138)) = r0; /* 0x23af8: str.w r0, [r1, #0x138] */
    *(AliasWord *)(r1 + (0x13c)) = r0; /* 0x23afc: str.w r0, [r1, #0x13c] */
    *(AliasWord *)(r1 + (0x140)) = r0; /* 0x23b00: str.w r0, [r1, #0x140] */
    *(AliasWord *)(r1 + (0x144)) = r0; /* 0x23b04: str.w r0, [r1, #0x144] */
    *(AliasWord *)(r1 + (0x148)) = r0; /* 0x23b08: str.w r0, [r1, #0x148] */
    *(AliasWord *)(r1 + (0x14c)) = r0; /* 0x23b0c: str.w r0, [r1, #0x14c] */
    *(AliasWord *)(r1 + (0x150)) = r0; /* 0x23b10: str.w r0, [r1, #0x150] */
    *(AliasWord *)(r1 + (0x154)) = r0; /* 0x23b14: str.w r0, [r1, #0x154] */
    *(AliasWord *)(r1 + (0x158)) = r0; /* 0x23b18: str.w r0, [r1, #0x158] */
    *(AliasWord *)(r1 + (0x15c)) = r0; /* 0x23b1c: str.w r0, [r1, #0x15c] */
    *(AliasWord *)(r1 + (0x160)) = r0; /* 0x23b20: str.w r0, [r1, #0x160] */
    *(AliasWord *)(r1 + (0x164)) = r0; /* 0x23b24: str.w r0, [r1, #0x164] */
    *(AliasWord *)(r2 + (0x8c)) = r0; /* 0x23b28: str.w r0, [r2, #0x8c] */
    *(AliasWord *)(r2 + (0x90)) = r0; /* 0x23b2c: str.w r0, [r2, #0x90] */
    *(AliasWord *)(r2 + (0x94)) = r0; /* 0x23b30: str.w r0, [r2, #0x94] */
    *(AliasWord *)(r2 + (0x98)) = r0; /* 0x23b34: str.w r0, [r2, #0x98] */
    *(AliasWord *)(r2 + (0x9c)) = r0; /* 0x23b38: str.w r0, [r2, #0x9c] */
    *(AliasWord *)(r2 + (0xa0)) = r0; /* 0x23b3c: str.w r0, [r2, #0xa0] */
    *(AliasWord *)(r2 + (0xa4)) = r0; /* 0x23b40: str.w r0, [r2, #0xa4] */
    *(AliasWord *)(r2 + (0xa8)) = r0; /* 0x23b44: str.w r0, [r2, #0xa8] */
    *(AliasWord *)(r1 + (0x168)) = r0; /* 0x23b48: str.w r0, [r1, #0x168] */
    *(AliasWord *)(r1 + (0x16c)) = r0; /* 0x23b4c: str.w r0, [r1, #0x16c] */
    *(AliasWord *)(r1 + (0x170)) = r0; /* 0x23b50: str.w r0, [r1, #0x170] */
    *(AliasWord *)(r1 + (0x174)) = r0; /* 0x23b54: str.w r0, [r1, #0x174] */
    *(AliasWord *)(r1 + (0x178)) = r0; /* 0x23b58: str.w r0, [r1, #0x178] */
    *(AliasWord *)(r1 + (0x17c)) = r0; /* 0x23b5c: str.w r0, [r1, #0x17c] */
    *(AliasWord *)(r1 + (0x180)) = r0; /* 0x23b60: str.w r0, [r1, #0x180] */
    *(AliasWord *)(r1 + (0x184)) = r0; /* 0x23b64: str.w r0, [r1, #0x184] */
    *(AliasWord *)(r1 + (0x188)) = r0; /* 0x23b68: str.w r0, [r1, #0x188] */
    *(AliasWord *)(r1 + (0x18c)) = r0; /* 0x23b6c: str.w r0, [r1, #0x18c] */
    *(AliasWord *)(r1 + (0x190)) = r0; /* 0x23b70: str.w r0, [r1, #0x190] */
    *(AliasWord *)(r1 + (0x194)) = r0; /* 0x23b74: str.w r0, [r1, #0x194] */
    *(AliasWord *)(r1 + (0x198)) = r0; /* 0x23b78: str.w r0, [r1, #0x198] */
    *(AliasWord *)(r1 + (0x19c)) = r0; /* 0x23b7c: str.w r0, [r1, #0x19c] */
    *(AliasWord *)(r1 + (0x1a0)) = r0; /* 0x23b80: str.w r0, [r1, #0x1a0] */
    *(AliasWord *)(r1 + (0x1a4)) = r0; /* 0x23b84: str.w r0, [r1, #0x1a4] */
    *(AliasWord *)(r1 + (0x1a8)) = r0; /* 0x23b88: str.w r0, [r1, #0x1a8] */
    *(AliasWord *)(r1 + (0x1ac)) = r0; /* 0x23b8c: str.w r0, [r1, #0x1ac] */
    *(float *)(r2 + (36)) = s0; /* 0x23b90: vstr s0, [r2, #36] */
    *(float *)(r2 + (40)) = s0; /* 0x23b94: vstr s0, [r2, #40] */
    return; /* 0x23b98: bx lr */
}

static void process(float *data, uint16_t count, volatile uint16_t *knob,
                    uint8_t *bypass, uint8_t *on, uint16_t *tap, uint16_t *extra)
{
    (void)bypass;
    (void)tap;
    (void)extra;
    uintptr_t lr = 0, r0 = 0, r1 = 0, r10 = 0, r11 = 0, r12 = 0, r2 = 0, r3 = 0, r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, sp = 0;
    float s0 = 0, s1 = 0, s10 = 0, s11 = 0, s12 = 0, s13 = 0, s14 = 0, s15 = 0, s16 = 0, s17 = 0, s18 = 0, s19 = 0, s2 = 0, s20 = 0, s21 = 0, s22 = 0, s23 = 0, s24 = 0, s25 = 0, s26 = 0, s27 = 0, s28 = 0, s29 = 0, s3 = 0, s30 = 0, s31 = 0, s4 = 0, s5 = 0, s6 = 0, s7 = 0, s8 = 0, s9 = 0;
    int c = 0, fc = 0, fn = 0, fv = 0, fz = 0, n = 0, v = 0, z = 0;
    float scratch[1];
    sp = (uintptr_t)scratch;
    r0 = (uintptr_t)data;
    r1 = count;
    r2 = (uintptr_t)knob;
    ; /* 0x23bac: push.w {r4, r5, r6, r7, r8, r9, r10, r11, lr} */
    r12 = (uintptr_t)((uint8_t *)state + 0); /* 0x23bb0: ldr.w r12, [pc, #0x404] */
    flags_sub(r1, 0x0, &n, &z, &c, &v); /* 0x23bb4: cmp r1, #0x0 */
    ; /* 0x23bb6: vpush {d8, d9, d10, d11, d12, d13, d14, d15} */
    r3 = *(uint16_t *)(r2 + (0)); /* 0x23bbc: ldrh r3, [r2] */
    r6 = (uintptr_t)on;
    r4 = (uintptr_t)((const uint8_t *)knob_curve + 2048); /* 0x23bc0: ldr r4, [pc, #0x3f8] */
    r5 = (uintptr_t)((const uint8_t *)knob_curve + 1024); /* 0x23bc2: ldr r5, [pc, #0x3fc] */
    r4 = r4 + (((uint32_t)r3 << 2)); /* 0x23bc4: add.w r4, r4, r3, lsl #2 */
    r3 = 0x0; /* 0x23bc8: mov.w r3, #0x0 */
    s4 = *(float *)(r4 + (0)); /* 0x23bcc: vldr s4, [r4] */
    *(float *)(r12 + (4)) = s4; /* 0x23bd0: vstr s4, [r12, #4] */
    r4 = *(uint16_t *)(r2 + (0x2)); /* 0x23bd4: ldrh r4, [r2, #0x2] */
    r4 = r5 + (((uint32_t)r4 << 2)); /* 0x23bd6: add.w r4, r5, r4, lsl #2 */
    r5 = r5 - (0x400); /* 0x23bda: sub.w r5, r5, #0x400 */
    s5 = *(float *)(r4 + (0)); /* 0x23bde: vldr s5, [r4] */
    *(float *)(r12 + (12)) = s5; /* 0x23be2: vstr s5, [r12, #12] */
    r4 = *(uint16_t *)(r2 + (0x4)); /* 0x23be6: ldrh r4, [r2, #0x4] */
    r4 = r5 + (((uint32_t)r4 << 2)); /* 0x23be8: add.w r4, r5, r4, lsl #2 */
    s0 = *(float *)(r4 + (0)); /* 0x23bec: vldr s0, [r4] */
    *(float *)(r12 + (20)) = s0; /* 0x23bf0: vstr s0, [r12, #20] */
    ; /* 0x23bf4: ittt le */
    ; /* 0x23bf8: vpople {d8, d9, d10, d11, d12, d13, d14, d15} */
    if (z || n != v) { return; } /* 0x23bfc: pople.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
    *(float *)(sp + (0)) = s0; /* 0x23c00: vstr s0, [sp] */
    r12 = (uintptr_t)((uint8_t *)state + 0); /* 0x23c04: ldr.w r12, [pc, #0x3b0] */
    r8 = (uintptr_t)((uint8_t *)state + 172); /* 0x23c08: ldr.w r8, [pc, #0x3b8] */
    s1 = *(float *)(r12 + (16)); /* 0x23c0c: vldr s1, [r12, #16] */
    r4 = *(uint8_t *)(r12 + (0)); /* 0x23c10: ldrb.w r4, [r12] */
    s0 = *(float *)(r12 + (32)); /* 0x23c14: vldr s0, [r12, #32] */
    s8 = *(float *)(r12 + (36)); /* 0x23c18: vldr s8, [r12, #36] */
    s7 = *(float *)(r12 + (40)); /* 0x23c1c: vldr s7, [r12, #40] */
    s6 = *(float *)(r12 + (28)); /* 0x23c20: vldr s6, [r12, #28] */
    s3 = *(float *)(r12 + (8)); /* 0x23c24: vldr s3, [r12, #8] */
    s9 = *(float *)(r12 + (24)); /* 0x23c28: vldr s9, [r12, #24] */
L23c2c: r12 = *(uint8_t *)(r6 + (0)); /* 0x23c2c: ldrb.w r12, [r6] */
    flags_sub(r12, 0x0, &n, &z, &c, &v); /* 0x23c30: cmp.w r12, #0x0 */
    if (z) { goto L24756; } /* 0x23c34: beq.w 0x24756 */
    fn = (s3 < s4); fz = (s3 == s4); fv = (s3 != s3 || s4 != s4); fc = !fn; /* 0x23c38: vcmp.f32 s3, s4 */
    r5 = r0 + (((uint32_t)r3 << 2)); /* 0x23c3c: add.w r5, r0, r3, lsl #2 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c40: vmrs APSR_nzcv, fpscr */
    s2 = *(float *)(r5 + (0)); /* 0x23c44: vldr s2, [r5] */
    if (z) { goto L23c76; } /* 0x23c48: beq 0x23c76 */
    fn = (s4 < s3); fz = (s4 == s3); fv = (s4 != s4 || s3 != s3); fc = !fn; /* 0x23c4a: vcmpe.f32 s4, s3 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c4e: vmrs APSR_nzcv, fpscr */
    s9 = 0x1.0624de0000000p-11f; /* 0x23c52: vldr s9, [pc, #884] */
    if (z || n != v) { goto L23c68; } /* 0x23c56: ble 0x23c68 */
    s3 = (s3 + s9); /* 0x23c58: vadd.f32 s3, s3, s9 */
    fn = (s3 < s4); fz = (s3 == s4); fv = (s3 != s3 || s4 != s4); fc = !fn; /* 0x23c5c: vcmpe.f32 s3, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c60: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23c7a; } /* 0x23c64: ble 0x23c7a */
    goto L23c76; /* 0x23c66: b 0x23c76 */
L23c68: s3 = (s3 - s9); /* 0x23c68: vsub.f32 s3, s3, s9 */
    fn = (s3 < s4); fz = (s3 == s4); fv = (s3 != s3 || s4 != s4); fc = !fn; /* 0x23c6c: vcmpe.f32 s3, s4 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c70: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23c7a; } /* 0x23c74: bhs 0x23c7a */
L23c76: s3 = s4; /* 0x23c76: vmov.f32 s3, s4 */
L23c7a: fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x23c7a: vcmp.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c7e: vmrs APSR_nzcv, fpscr */
    if (z) { goto L23cb0; } /* 0x23c82: beq 0x23cb0 */
    fn = (s5 < s1); fz = (s5 == s1); fv = (s5 != s5 || s1 != s1); fc = !fn; /* 0x23c84: vcmpe.f32 s5, s1 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c88: vmrs APSR_nzcv, fpscr */
    s9 = 0x1.0624de0000000p-11f; /* 0x23c8c: vldr s9, [pc, #824] */
    if (z || n != v) { goto L23ca2; } /* 0x23c90: ble 0x23ca2 */
    s1 = (s1 + s9); /* 0x23c92: vadd.f32 s1, s1, s9 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x23c96: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23c9a: vmrs APSR_nzcv, fpscr */
    if (z || n != v) { goto L23cb4; } /* 0x23c9e: ble 0x23cb4 */
    goto L23cb0; /* 0x23ca0: b 0x23cb0 */
L23ca2: s1 = (s1 - s9); /* 0x23ca2: vsub.f32 s1, s1, s9 */
    fn = (s1 < s5); fz = (s1 == s5); fv = (s1 != s1 || s5 != s5); fc = !fn; /* 0x23ca6: vcmpe.f32 s1, s5 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23caa: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23cb4; } /* 0x23cae: bhs 0x23cb4 */
L23cb0: s1 = s5; /* 0x23cb0: vmov.f32 s1, s5 */
L23cb4: r12 = *(uint16_t *)(r2 + (0x6)); /* 0x23cb4: ldrh.w r12, [r2, #0x6] */
    s9 = *(float *)(sp + (0)); /* 0x23cb8: vldr s9, [sp] */
    flags_sub(r12, 0x0, &n, &z, &c, &v); /* 0x23cbc: cmp.w r12, #0x0 */
    ; /* 0x23cc0: it eq */
    if (z) { s6 = 0x0.0p+0f; } /* 0x23cc2: vldreq s6, [pc, #776] */
    if (z) { goto L23cea; } /* 0x23cc6: beq 0x23cea */
    flags_sub(r12, 0x1, &n, &z, &c, &v); /* 0x23cc8: cmp.w r12, #0x1 */
    ; /* 0x23ccc: it eq */
    if (z) { s6 = 1.000000e+00f; } /* 0x23cce: vmoveq.f32 s6, #1.000000e+00 */
    if (z) { goto L23cea; } /* 0x23cd2: beq 0x23cea */
    flags_sub(r12, 0x2, &n, &z, &c, &v); /* 0x23cd4: cmp.w r12, #0x2 */
    ; /* 0x23cd8: it eq */
    if (z) { s6 = 2.000000e+00f; } /* 0x23cda: vmoveq.f32 s6, #2.000000e+00 */
    if (z) { goto L23cea; } /* 0x23cde: beq 0x23cea */
    flags_sub(r12, 0x3, &n, &z, &c, &v); /* 0x23ce0: cmp.w r12, #0x3 */
    ; /* 0x23ce4: it eq */
    if (z) { s6 = 3.000000e+00f; } /* 0x23ce6: vmoveq.f32 s6, #3.000000e+00 */
L23cea: fn = (s0 < s6); fz = (s0 == s6); fv = (s0 != s0 || s6 != s6); fc = !fn; /* 0x23cea: vcmp.f32 s0, s6 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23cee: vmrs APSR_nzcv, fpscr */
    s10 = 0x1.0624de0000000p-11f; /* 0x23cf2: vldr s10, [pc, #724] */
    if (z) { goto L23df2; } /* 0x23cf6: beq 0x23df2 */
    s11 = (s2 * s8); /* 0x23cf8: vmul.f32 s11, s2, s8 */
    s8 = (s8 - s10); /* 0x23cfc: vsub.f32 s8, s8, s10 */
    r4 = 0x1; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23d00: movs r4, #0x1 */
    fn = (s8 < 0.0f); fz = (s8 == 0.0f); fv = (s8 != s8 || 0.0f != 0.0f); fc = !fn; /* 0x23d02: vcmpe.f32 s8, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x23d06: vmrs APSR_nzcv, fpscr */
    if (c) { goto L23d1a; } /* 0x23d0a: bhs 0x23d1a */
    s7 = 0x0.0p+0f; /* 0x23d0c: vldr s7, [pc, #700] */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23d10: movs r4, #0x0 */
    s8 = 1.000000e+00f; /* 0x23d12: vmov.f32 s8, #1.000000e+00 */
    s0 = s6; /* 0x23d16: vmov.f32 s0, s6 */
L23d1a: s12 = -0x1.5722560000000p+2f; /* 0x23d1a: vldr s12, [pc, #692] */
    s13 = 0x1.5722560000000p+3f; /* 0x23d1e: vldr s13, [pc, #692] */
    r12 = (uintptr_t)((uint8_t *)state + 184); /* 0x23d22: ldr.w r12, [pc, #0x2b4] */
    s15 = -0x1.9465240000000p-1f; /* 0x23d26: vldr s15, [pc, #692] */
    s17 = 0x1.6b44a60000000p-2f; /* 0x23d2a: vldr s17, [pc, #692] */
    *(float *)(r8 + (0)) = s11; /* 0x23d2e: vstr s11, [r8] */
    s2 = (s11 * s12); /* 0x23d32: vmul.f32 s2, s11, s12 */
    s10 = *(float *)(r8 + (4)); /* 0x23d36: vldr s10, [r8, #4] */
    s18 = *(float *)(r8 + (8)); /* 0x23d3a: vldr s18, [r8, #8] */
    s14 = *(float *)(r12 + (4)); /* 0x23d3e: vldr s14, [r12, #4] */
    s2 = s2 + (s10 * s13); /* 0x23d42: vmla.f32 s2, s10, s13 */
    s16 = *(float *)(r12 + (8)); /* 0x23d46: vldr s16, [r12, #8] */
    r7 = to_bits(s0); /* 0x23d4a: vmov r7, s0 */
    flags_sub(r7, 0x40000000, &n, &z, &c, &v); /* 0x23d4e: cmp.w r7, #0x40000000 */
    s2 = s2 + (s18 * s12); /* 0x23d52: vmla.f32 s2, s18, s12 */
    s2 = s2 - (s14 * s15); /* 0x23d56: vmls.f32 s2, s14, s15 */
    s2 = s2 - (s16 * s17); /* 0x23d5a: vmls.f32 s2, s16, s17 */
    *(float *)(r12 + (0)) = s2; /* 0x23d5e: vstr s2, [r12] */
    *(float *)(r8 + (8)) = s10; /* 0x23d62: vstr s10, [r8, #8] */
    *(float *)(r8 + (4)) = s11; /* 0x23d66: vstr s11, [r8, #4] */
    *(float *)(r12 + (8)) = s14; /* 0x23d6a: vstr s14, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x23d6e: vstr s2, [r12, #4] */
    if (z) { goto L23e66; } /* 0x23d72: beq 0x23e66 */
    r12 = r12 + (0x2c); /* 0x23d74: add.w r12, r12, #0x2c */
    s10 = 0x1.90de6c0000000p-2f; /* 0x23d78: vldr s10, [pc, #616] */
    s23 = -0x1.2ca6d00000000p+0f; /* 0x23d7c: vldr s23, [pc, #616] */
    s22 = 0x1.2ca6d00000000p+0f; /* 0x23d80: vldr s22, [pc, #616] */
    s20 = -0x1.90de6c0000000p-2f; /* 0x23d84: vldr s20, [pc, #616] */
    r7 = r12 + (0x10); /* 0x23d88: add.w r7, r12, #0x10 */
    s19 = -0x1.3773680000000p+0f; /* 0x23d8c: vldr s19, [pc, #612] */
    s18 = 0x1.6196fc0000000p-1f; /* 0x23d90: vldr s18, [pc, #612] */
    s17 = -0x1.cbef8a0000000p-3f; /* 0x23d94: vldr s17, [pc, #612] */
    *(float *)(r12 + (0)) = s2; /* 0x23d98: vstr s2, [r12] */
    s12 = (s2 * s10); /* 0x23d9c: vmul.f32 s12, s2, s10 */
    s10 = *(float *)(r12 + (4)); /* 0x23da0: vldr s10, [r12, #4] */
    s14 = *(float *)(r12 + (8)); /* 0x23da4: vldr s14, [r12, #8] */
    s13 = *(float *)(r12 + (12)); /* 0x23da8: vldr s13, [r12, #12] */
    s12 = s12 + (s10 * s23); /* 0x23dac: vmla.f32 s12, s10, s23 */
    s15 = *(float *)(r7 + (4)); /* 0x23db0: vldr s15, [r7, #4] */
    s16 = *(float *)(r7 + (8)); /* 0x23db4: vldr s16, [r7, #8] */
    s21 = *(float *)(r7 + (12)); /* 0x23db8: vldr s21, [r7, #12] */
    s12 = s12 + (s14 * s22); /* 0x23dbc: vmla.f32 s12, s14, s22 */
    s12 = s12 + (s13 * s20); /* 0x23dc0: vmla.f32 s12, s13, s20 */
    s12 = s12 - (s15 * s19); /* 0x23dc4: vmls.f32 s12, s15, s19 */
    s12 = s12 - (s16 * s18); /* 0x23dc8: vmls.f32 s12, s16, s18 */
    s12 = s12 - (s21 * s17); /* 0x23dcc: vmls.f32 s12, s21, s17 */
    *(float *)(r7 + (0)) = s12; /* 0x23dd0: vstr s12, [r7] */
    *(float *)(r12 + (12)) = s14; /* 0x23dd4: vstr s14, [r12, #12] */
    *(float *)(r12 + (8)) = s10; /* 0x23dd8: vstr s10, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x23ddc: vstr s2, [r12, #4] */
    *(float *)(r7 + (12)) = s16; /* 0x23de0: vstr s16, [r7, #12] */
    *(float *)(r7 + (8)) = s15; /* 0x23de4: vstr s15, [r7, #8] */
    *(float *)(r7 + (4)) = s12; /* 0x23de8: vstr s12, [r7, #4] */
L23dec: fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x23dec: vcmpe.f32 s0, #0 */
    goto L23df4; /* 0x23df0: b 0x23df4 */
L23df2: goto L23e4a; /* 0x23df2: b 0x23e4a */
L23df4: n = fn; z = fz; c = fc; v = fv; /* 0x23df4: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L23ee0; } /* 0x23df8: bne 0x23ee0 */
    r7 = (uintptr_t)((uint8_t *)state + 260); /* 0x23dfa: ldr r7, [pc, #0x204] */
    s2 = -0x1.88686c0000000p-5f; /* 0x23dfc: vldr s2, [pc, #516] */
    s14 = 0x1.88686c0000000p-5f; /* 0x23e00: vldr s14, [pc, #516] */
    r12 = r7 + (0xc); /* 0x23e04: add.w r12, r7, #0xc */
    s13 = -0x1.da1f840000000p+0f; /* 0x23e08: vldr s13, [pc, #512] */
    s17 = 0x1.c7cb400000000p-1f; /* 0x23e0c: vldr s17, [pc, #512] */
    *(float *)(r7 + (0)) = s11; /* 0x23e10: vstr s11, [r7] */
    s2 = (s11 * s2); /* 0x23e14: vmul.f32 s2, s11, s2 */
    s16 = *(float *)(r7 + (8)); /* 0x23e18: vldr s16, [r7, #8] */
    s10 = *(float *)(r12 + (4)); /* 0x23e1c: vldr s10, [r12, #4] */
    s15 = *(float *)(r12 + (8)); /* 0x23e20: vldr s15, [r12, #8] */
    s2 = s2 + (s16 * s14); /* 0x23e24: vmla.f32 s2, s16, s14 */
    s2 = s2 - (s10 * s13); /* 0x23e28: vmls.f32 s2, s10, s13 */
    s2 = s2 - (s15 * s17); /* 0x23e2c: vmls.f32 s2, s15, s17 */
    *(float *)(r12 + (0)) = s2; /* 0x23e30: vstr s2, [r12] */
    s13 = *(float *)(r7 + (4)); /* 0x23e34: vldr s13, [r7, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x23e38: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x23e3c: vstr s11, [r7, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x23e40: vstr s10, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x23e44: vstr s2, [r12, #4] */
    goto L23f42; /* 0x23e48: b 0x23f42 */
L23e4a: s11 = (s2 * s7); /* 0x23e4a: vmul.f32 s11, s2, s7 */
    s7 = (s7 + s10); /* 0x23e4e: vadd.f32 s7, s7, s10 */
    r4 = 0x0; z = (r4 == 0); n = ((int32_t)r4 < 0); /* 0x23e52: movs r4, #0x0 */
    r12 = to_bits(s7); /* 0x23e54: vmov r12, s7 */
    flags_sub(r12, 0x3f800000, &n, &z, &c, &v); /* 0x23e58: cmp.w r12, #0x3f800000 */
    if (z || n != v) { goto L23d1a; } /* 0x23e5c: ble.w 0x23d1a */
    goto L247a4; /* 0x23e60: b.w 0x247a4 */
L23e66: r7 = (uintptr_t)((uint8_t *)state + 196); /* 0x23e66: ldr r7, [pc, #0x1ac] */
    s10 = 0x1.fd10460000000p-2f; /* 0x23e68: vldr s10, [pc, #428] */
    s16 = -0x1.7dcc340000000p+0f; /* 0x23e6c: vldr s16, [pc, #428] */
    s23 = 0x1.7dcc340000000p+0f; /* 0x23e70: vldr s23, [pc, #428] */
    s22 = -0x1.fd10460000000p-2f; /* 0x23e74: vldr s22, [pc, #428] */
    r12 = r7 + (0x10); /* 0x23e78: add.w r12, r7, #0x10 */
    s21 = -0x1.90c8580000000p+0f; /* 0x23e7c: vldr s21, [pc, #424] */
    s20 = 0x1.153b1a0000000p+0f; /* 0x23e80: vldr s20, [pc, #424] */
    s14 = -0x1.50746e0000000p-2f; /* 0x23e84: vldr s14, [pc, #424] */
    *(float *)(r7 + (0)) = s2; /* 0x23e88: vstr s2, [r7] */
    s12 = (s2 * s10); /* 0x23e8c: vmul.f32 s12, s2, s10 */
    s10 = *(float *)(r7 + (4)); /* 0x23e90: vldr s10, [r7, #4] */
    s15 = *(float *)(r7 + (8)); /* 0x23e94: vldr s15, [r7, #8] */
    s13 = *(float *)(r7 + (12)); /* 0x23e98: vldr s13, [r7, #12] */
    s12 = s12 + (s10 * s16); /* 0x23e9c: vmla.f32 s12, s10, s16 */
    s17 = *(float *)(r12 + (4)); /* 0x23ea0: vldr s17, [r12, #4] */
    s19 = *(float *)(r12 + (8)); /* 0x23ea4: vldr s19, [r12, #8] */
    s18 = *(float *)(r12 + (12)); /* 0x23ea8: vldr s18, [r12, #12] */
    s12 = s12 + (s15 * s23); /* 0x23eac: vmla.f32 s12, s15, s23 */
    s12 = s12 + (s13 * s22); /* 0x23eb0: vmla.f32 s12, s13, s22 */
    s12 = s12 - (s17 * s21); /* 0x23eb4: vmls.f32 s12, s17, s21 */
    s12 = s12 - (s19 * s20); /* 0x23eb8: vmls.f32 s12, s19, s20 */
    s12 = s12 - (s18 * s14); /* 0x23ebc: vmls.f32 s12, s18, s14 */
    *(float *)(r12 + (0)) = s12; /* 0x23ec0: vstr s12, [r12] */
    *(float *)(r7 + (12)) = s15; /* 0x23ec4: vstr s15, [r7, #12] */
    *(float *)(r7 + (8)) = s10; /* 0x23ec8: vstr s10, [r7, #8] */
    *(float *)(r7 + (4)) = s2; /* 0x23ecc: vstr s2, [r7, #4] */
    *(float *)(r12 + (12)) = s19; /* 0x23ed0: vstr s19, [r12, #12] */
    *(float *)(r12 + (8)) = s17; /* 0x23ed4: vstr s17, [r12, #8] */
    *(float *)(r12 + (4)) = s12; /* 0x23ed8: vstr s12, [r12, #4] */
    goto L23dec; /* 0x23edc: b 0x23dec */
L23ee0: r12 = to_bits(s0); /* 0x23ee0: vmov r12, s0 */
    flags_sub(r12, 0x3f800000, &n, &z, &c, &v); /* 0x23ee4: cmp.w r12, #0x3f800000 */
    if (z) { goto L23fb2; } /* 0x23ee8: beq 0x23fb2 */
    r12 = to_bits(s0); /* 0x23eea: vmov r12, s0 */
    flags_sub(r12, 0x40000000, &n, &z, &c, &v); /* 0x23eee: cmp.w r12, #0x40000000 */
    if (z) { goto L23fb4; } /* 0x23ef2: beq 0x23fb4 */
    r7 = (uintptr_t)((uint8_t *)state + 332); /* 0x23ef4: ldr r7, [pc, #0x13c] */
    s2 = -0x1.0b3eac0000000p-5f; /* 0x23ef6: vldr s2, [pc, #320] */
    s13 = 0x1.0b3eac0000000p-5f; /* 0x23efa: vldr s13, [pc, #320] */
    r12 = r7 + (0xc); /* 0x23efe: add.w r12, r7, #0xc */
    s15 = -0x1.c5172e0000000p+0f; /* 0x23f02: vldr s15, [pc, #316] */
    s14 = 0x1.c8c8bc0000000p-1f; /* 0x23f06: vldr s14, [pc, #316] */
    *(float *)(r7 + (0)) = s11; /* 0x23f0a: vstr s11, [r7] */
    s2 = (s11 * s2); /* 0x23f0e: vmul.f32 s2, s11, s2 */
    s17 = *(float *)(r7 + (8)); /* 0x23f12: vldr s17, [r7, #8] */
    s10 = *(float *)(r12 + (4)); /* 0x23f16: vldr s10, [r12, #4] */
    s16 = *(float *)(r12 + (8)); /* 0x23f1a: vldr s16, [r12, #8] */
    s2 = s2 + (s17 * s13); /* 0x23f1e: vmla.f32 s2, s17, s13 */
    s2 = s2 - (s10 * s15); /* 0x23f22: vmls.f32 s2, s10, s15 */
    s2 = s2 - (s16 * s14); /* 0x23f26: vmls.f32 s2, s16, s14 */
    *(float *)(r12 + (0)) = s2; /* 0x23f2a: vstr s2, [r12] */
    s13 = *(float *)(r7 + (4)); /* 0x23f2e: vldr s13, [r7, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x23f32: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x23f36: vstr s11, [r7, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x23f3a: vstr s10, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x23f3e: vstr s2, [r12, #4] */
L23f42: s16 = 0x1.8960880000000p-14f; /* 0x23f42: vldr s16, [pc, #260] */
    r7 = (uintptr_t)((uint8_t *)state + 356); /* 0x23f46: ldr r7, [pc, #0x104] */
    s18 = 0x1.2708660000000p-12f; /* 0x23f48: vldr s18, [pc, #260] */
    r12 = r7 + (0x10); /* 0x23f4c: add.w r12, r7, #0x10 */
    s20 = -0x1.5ba7c20000000p+1f; /* 0x23f50: vldr s20, [pc, #256] */
    s21 = 0x1.398c020000000p+1f; /* 0x23f54: vldr s21, [pc, #256] */
    s23 = -0x1.772eac0000000p-1f; /* 0x23f58: vldr s23, [pc, #256] */
    r10 = r7 + (0x20); /* 0x23f5c: add.w r10, r7, #0x20 */
    s24 = -0x1.792c7a0000000p-6f; /* 0x23f60: vldr s24, [pc, #252] */
    s25 = 0x1.792c7a0000000p-6f; /* 0x23f64: vldr s25, [pc, #252] */
    s26 = -0x1.f952020000000p+0f; /* 0x23f68: vldr s26, [pc, #252] */
    s27 = 0x1.f55e300000000p-1f; /* 0x23f6c: vldr s27, [pc, #252] */
    fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x23f70: vcmpe.f32 s0, #0 */
    *(float *)(r7 + (0)) = s11; /* 0x23f74: vstr s11, [r7] */
    n = fn; z = fz; c = fc; v = fv; /* 0x23f78: vmrs APSR_nzcv, fpscr */
    s10 = (s11 * s16); /* 0x23f7c: vmul.f32 s10, s11, s16 */
    s13 = *(float *)(r7 + (4)); /* 0x23f80: vldr s13, [r7, #4] */
    s14 = *(float *)(r7 + (8)); /* 0x23f84: vldr s14, [r7, #8] */
    s19 = *(float *)(r7 + (12)); /* 0x23f88: vldr s19, [r7, #12] */
    s10 = s10 + (s13 * s18); /* 0x23f8c: vmla.f32 s10, s13, s18 */
    s15 = *(float *)(r12 + (4)); /* 0x23f90: vldr s15, [r12, #4] */
    s17 = *(float *)(r12 + (8)); /* 0x23f94: vldr s17, [r12, #8] */
    s22 = *(float *)(r12 + (12)); /* 0x23f98: vldr s22, [r12, #12] */
    r9 = r7 + (0x2c); /* 0x23f9c: add.w r9, r7, #0x2c */
    s10 = s10 + (s14 * s18); /* 0x23fa0: vmla.f32 s10, s14, s18 */
    s10 = s10 + (s19 * s16); /* 0x23fa4: vmla.f32 s10, s19, s16 */
    s10 = s10 - (s15 * s20); /* 0x23fa8: vmls.f32 s10, s15, s20 */
    s10 = s10 - (s17 * s21); /* 0x23fac: vmls.f32 s10, s17, s21 */
    goto L24070; /* 0x23fb0: b 0x24070 */
L23fb2: goto L2416c; /* 0x23fb2: b 0x2416c */
L23fb4: goto L241c2; /* 0x23fb4: b 0x241c2 */
L24070: s10 = s10 - (s22 * s23); /* 0x24070: vmls.f32 s10, s22, s23 */
    *(float *)(r12 + (0)) = s10; /* 0x24074: vstr s10, [r12] */
    *(float *)(r7 + (12)) = s14; /* 0x24078: vstr s14, [r7, #12] */
    *(float *)(r7 + (8)) = s13; /* 0x2407c: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x24080: vstr s11, [r7, #4] */
    *(float *)(r12 + (12)) = s17; /* 0x24084: vstr s17, [r12, #12] */
    *(float *)(r12 + (8)) = s15; /* 0x24088: vstr s15, [r12, #8] */
    *(float *)(r12 + (4)) = s10; /* 0x2408c: vstr s10, [r12, #4] */
    *(float *)(r10 + (0)) = s10; /* 0x24090: vstr s10, [r10] */
    s11 = (s10 * s24); /* 0x24094: vmul.f32 s11, s10, s24 */
    s15 = *(float *)(r10 + (8)); /* 0x24098: vldr s15, [r10, #8] */
    s13 = *(float *)(r9 + (4)); /* 0x2409c: vldr s13, [r9, #4] */
    s14 = *(float *)(r9 + (8)); /* 0x240a0: vldr s14, [r9, #8] */
    s11 = s11 + (s15 * s25); /* 0x240a4: vmla.f32 s11, s15, s25 */
    s11 = s11 - (s13 * s26); /* 0x240a8: vmls.f32 s11, s13, s26 */
    s11 = s11 - (s14 * s27); /* 0x240ac: vmls.f32 s11, s14, s27 */
    *(float *)(r9 + (0)) = s11; /* 0x240b0: vstr s11, [r9] */
    s14 = *(float *)(r10 + (4)); /* 0x240b4: vldr s14, [r10, #4] */
    *(float *)(r10 + (8)) = s14; /* 0x240b8: vstr s14, [r10, #8] */
    *(float *)(r10 + (4)) = s10; /* 0x240bc: vstr s10, [r10, #4] */
    *(float *)(r9 + (8)) = s13; /* 0x240c0: vstr s13, [r9, #8] */
    *(float *)(r9 + (4)) = s11; /* 0x240c4: vstr s11, [r9, #4] */
    ; /* 0x240c8: itt ne */
    if (!z) { r12 = to_bits(s0); } /* 0x240ca: vmovne r12, s0 */
    if (!z) { flags_sub(r12, 0x3f800000, &n, &z, &c, &v); } /* 0x240ce: cmpne.w r12, #0x3f800000 */
    if (z) { goto L241be; } /* 0x240d2: beq 0x241be */
    r12 = to_bits(s0); /* 0x240d4: vmov r12, s0 */
    flags_sub(r12, 0x40000000, &n, &z, &c, &v); /* 0x240d8: cmp.w r12, #0x40000000 */
    if (z) { goto L241c0; } /* 0x240dc: beq 0x241c0 */
    s13 = 0x1.61af7c0000000p-7f; /* 0x240de: vldr s13, [pc, #1012] */
    r12 = (uintptr_t)((uint8_t *)state + 76); /* 0x240e2: ldr.w r12, [pc, #0x3f4] */
    r7 = r12 + (0x8); /* 0x240e6: add.w r7, r12, #0x8 */
    s14 = -0x1.efc51a0000000p-1f; /* 0x240ea: vldr s14, [pc, #1008] */
    *(float *)(r12 + (0)) = s11; /* 0x240ee: vstr s11, [r12] */
    s15 = (s11 * s13); /* 0x240f2: vmul.f32 s15, s11, s13 */
    s17 = *(float *)(r12 + (4)); /* 0x240f6: vldr s17, [r12, #4] */
    s16 = *(float *)(r7 + (4)); /* 0x240fa: vldr s16, [r7, #4] */
    s15 = s15 + (s17 * s13); /* 0x240fe: vmla.f32 s15, s17, s13 */
    s15 = s15 - (s16 * s14); /* 0x24102: vmls.f32 s15, s16, s14 */
    *(float *)(r7 + (0)) = s15; /* 0x24106: vstr s15, [r7] */
    *(float *)(r12 + (4)) = s11; /* 0x2410a: vstr s11, [r12, #4] */
    *(float *)(r7 + (4)) = s15; /* 0x2410e: vstr s15, [r7, #4] */
    ; /* 0x24112: nop  */
L24114: fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x24114: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x24118: vmrs APSR_nzcv, fpscr */
    if (!z) { goto L24212; } /* 0x2411c: bne 0x24212 */
    r12 = (uintptr_t)((uint8_t *)state + 412); /* 0x2411e: ldr.w r12, [pc, #0x3c0] */
    s11 = -0x1.65426a0000000p-7f; /* 0x24122: vldr s11, [pc, #960] */
    s19 = 0x1.65426a0000000p-7f; /* 0x24126: vldr s19, [pc, #960] */
    r7 = r12 + (0xc); /* 0x2412a: add.w r7, r12, #0xc */
    s13 = -0x1.fcae660000000p+0f; /* 0x2412e: vldr s13, [pc, #956] */
    s14 = 0x1.fa03d60000000p-1f; /* 0x24132: vldr s14, [pc, #956] */
    *(float *)(r12 + (0)) = s10; /* 0x24136: vstr s10, [r12] */
    s11 = (s10 * s11); /* 0x2413a: vmul.f32 s11, s10, s11 */
    s17 = *(float *)(r12 + (8)); /* 0x2413e: vldr s17, [r12, #8] */
    s16 = *(float *)(r7 + (4)); /* 0x24142: vldr s16, [r7, #4] */
    s18 = *(float *)(r7 + (8)); /* 0x24146: vldr s18, [r7, #8] */
    s11 = s11 + (s17 * s19); /* 0x2414a: vmla.f32 s11, s17, s19 */
    s11 = s11 - (s16 * s13); /* 0x2414e: vmls.f32 s11, s16, s13 */
    s11 = s11 - (s18 * s14); /* 0x24152: vmls.f32 s11, s18, s14 */
    *(float *)(r7 + (0)) = s11; /* 0x24156: vstr s11, [r7] */
    s13 = *(float *)(r12 + (4)); /* 0x2415a: vldr s13, [r12, #4] */
    *(float *)(r12 + (8)) = s13; /* 0x2415e: vstr s13, [r12, #8] */
    *(float *)(r12 + (4)) = s10; /* 0x24162: vstr s10, [r12, #4] */
    *(float *)(r7 + (8)) = s16; /* 0x24166: vstr s16, [r7, #8] */
    goto L24394; /* 0x2416a: b 0x24394 */
L2416c: r12 = (uintptr_t)((uint8_t *)state + 284); /* 0x2416c: ldr.w r12, [pc, #0x384] */
    s2 = -0x1.dc87c00000000p-5f; /* 0x24170: vldr s2, [pc, #900] */
    s15 = 0x1.dc87c00000000p-5f; /* 0x24174: vldr s15, [pc, #900] */
    r7 = r12 + (0xc); /* 0x24178: add.w r7, r12, #0xc */
    s14 = -0x1.decf1c0000000p+0f; /* 0x2417c: vldr s14, [pc, #896] */
    s13 = 0x1.c77a2e0000000p-1f; /* 0x24180: vldr s13, [pc, #896] */
    *(float *)(r12 + (0)) = s11; /* 0x24184: vstr s11, [r12] */
    s2 = (s11 * s2); /* 0x24188: vmul.f32 s2, s11, s2 */
    s17 = *(float *)(r12 + (8)); /* 0x2418c: vldr s17, [r12, #8] */
    s10 = *(float *)(r7 + (4)); /* 0x24190: vldr s10, [r7, #4] */
    s16 = *(float *)(r7 + (8)); /* 0x24194: vldr s16, [r7, #8] */
    s2 = s2 + (s17 * s15); /* 0x24198: vmla.f32 s2, s17, s15 */
    s2 = s2 - (s10 * s14); /* 0x2419c: vmls.f32 s2, s10, s14 */
    s2 = s2 - (s16 * s13); /* 0x241a0: vmls.f32 s2, s16, s13 */
    *(float *)(r7 + (0)) = s2; /* 0x241a4: vstr s2, [r7] */
    s13 = *(float *)(r12 + (4)); /* 0x241a8: vldr s13, [r12, #4] */
    *(float *)(r12 + (8)) = s13; /* 0x241ac: vstr s13, [r12, #8] */
    *(float *)(r12 + (4)) = s11; /* 0x241b0: vstr s11, [r12, #4] */
    *(float *)(r7 + (8)) = s10; /* 0x241b4: vstr s10, [r7, #8] */
    *(float *)(r7 + (4)) = s2; /* 0x241b8: vstr s2, [r7, #4] */
    goto L23f42; /* 0x241bc: b 0x23f42 */
L241be: goto L24214; /* 0x241be: b 0x24214 */
L241c0: goto L2424a; /* 0x241c0: b 0x2424a */
L241c2: r7 = (uintptr_t)((uint8_t *)state + 308); /* 0x241c2: ldr r7, [pc, #0x344] */
    s2 = -0x1.d572180000000p-5f; /* 0x241c4: vldr s2, [pc, #836] */
    s13 = 0x1.d572180000000p-5f; /* 0x241c8: vldr s13, [pc, #836] */
    r12 = r7 + (0xc); /* 0x241cc: add.w r12, r7, #0xc */
    s15 = -0x1.d106800000000p+0f; /* 0x241d0: vldr s15, [pc, #832] */
    s14 = 0x1.c82d7c0000000p-1f; /* 0x241d4: vldr s14, [pc, #832] */
    *(float *)(r7 + (0)) = s11; /* 0x241d8: vstr s11, [r7] */
    s2 = (s11 * s2); /* 0x241dc: vmul.f32 s2, s11, s2 */
    s17 = *(float *)(r7 + (8)); /* 0x241e0: vldr s17, [r7, #8] */
    s10 = *(float *)(r12 + (4)); /* 0x241e4: vldr s10, [r12, #4] */
    s16 = *(float *)(r12 + (8)); /* 0x241e8: vldr s16, [r12, #8] */
    s2 = s2 + (s17 * s13); /* 0x241ec: vmla.f32 s2, s17, s13 */
    s2 = s2 - (s10 * s15); /* 0x241f0: vmls.f32 s2, s10, s15 */
    s2 = s2 - (s16 * s14); /* 0x241f4: vmls.f32 s2, s16, s14 */
    *(float *)(r12 + (0)) = s2; /* 0x241f8: vstr s2, [r12] */
    s13 = *(float *)(r7 + (4)); /* 0x241fc: vldr s13, [r7, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x24200: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x24204: vstr s11, [r7, #4] */
    *(float *)(r12 + (8)) = s10; /* 0x24208: vstr s10, [r12, #8] */
    *(float *)(r12 + (4)) = s2; /* 0x2420c: vstr s2, [r12, #4] */
    goto L23f42; /* 0x24210: b 0x23f42 */
L24212: goto L24280; /* 0x24212: b 0x24280 */
L24214: s13 = 0x1.1798460000000p-5f; /* 0x24214: vldr s13, [pc, #772] */
    r12 = (uintptr_t)((uint8_t *)state + 44); /* 0x24218: ldr.w r12, [pc, #0x304] */
    r7 = r12 + (0x8); /* 0x2421c: add.w r7, r12, #0x8 */
    s14 = -0x1.d8031e0000000p-1f; /* 0x24220: vldr s14, [pc, #768] */
    *(float *)(r12 + (0)) = s11; /* 0x24224: vstr s11, [r12] */
    s15 = (s11 * s13); /* 0x24228: vmul.f32 s15, s11, s13 */
    s17 = *(float *)(r12 + (4)); /* 0x2422c: vldr s17, [r12, #4] */
    s16 = *(float *)(r7 + (4)); /* 0x24230: vldr s16, [r7, #4] */
    s15 = s15 + (s17 * s13); /* 0x24234: vmla.f32 s15, s17, s13 */
    s15 = s15 - (s16 * s14); /* 0x24238: vmls.f32 s15, s16, s14 */
    *(float *)(r7 + (0)) = s15; /* 0x2423c: vstr s15, [r7] */
    *(float *)(r12 + (4)) = s11; /* 0x24240: vstr s11, [r12, #4] */
    *(float *)(r7 + (4)) = s15; /* 0x24244: vstr s15, [r7, #4] */
    goto L24114; /* 0x24248: b 0x24114 */
L2424a: s13 = 0x1.d1da480000000p-6f; /* 0x2424a: vldr s13, [pc, #732] */
    r12 = (uintptr_t)((uint8_t *)state + 60); /* 0x2424e: ldr.w r12, [pc, #0x2dc] */
    r7 = r12 + (0x8); /* 0x24252: add.w r7, r12, #0x8 */
    s14 = -0x1.ddc9500000000p-1f; /* 0x24256: vldr s14, [pc, #728] */
    *(float *)(r12 + (0)) = s11; /* 0x2425a: vstr s11, [r12] */
    s15 = (s11 * s13); /* 0x2425e: vmul.f32 s15, s11, s13 */
    s17 = *(float *)(r12 + (4)); /* 0x24262: vldr s17, [r12, #4] */
    s16 = *(float *)(r7 + (4)); /* 0x24266: vldr s16, [r7, #4] */
    s15 = s15 + (s17 * s13); /* 0x2426a: vmla.f32 s15, s17, s13 */
    s15 = s15 - (s16 * s14); /* 0x2426e: vmls.f32 s15, s16, s14 */
    *(float *)(r7 + (0)) = s15; /* 0x24272: vstr s15, [r7] */
    *(float *)(r12 + (4)) = s11; /* 0x24276: vstr s11, [r12, #4] */
    *(float *)(r7 + (4)) = s15; /* 0x2427a: vstr s15, [r7, #4] */
    goto L24114; /* 0x2427e: b 0x24114 */
L24280: r12 = to_bits(s0); /* 0x24280: vmov r12, s0 */
    flags_sub(r12, 0x3f800000, &n, &z, &c, &v); /* 0x24284: cmp.w r12, #0x3f800000 */
    ; /* 0x24288: ittt ne */
    if (!z) { r12 = to_bits(s0); } /* 0x2428a: vmovne r12, s0 */
    if (!z) { r7 = r12 - (0x40000000); } /* 0x2428e: subne.w r7, r12, #0x40000000 */
    if (!z) { flags_sub(r7, 0x400000, &n, &z, &c, &v); r7 = r7 - (0x400000); } /* 0x24292: subsne.w r7, r7, #0x400000 */
    if (z) { goto L24348; } /* 0x24296: beq 0x24348 */
    r12 = (uintptr_t)((uint8_t *)state + 460); /* 0x24298: ldr.w r12, [pc, #0x298] */
    s11 = -0x1.64d5d00000000p-7f; /* 0x2429c: vldr s11, [pc, #664] */
    s18 = 0x1.64d5d00000000p-7f; /* 0x242a0: vldr s18, [pc, #664] */
    r7 = r12 + (0xc); /* 0x242a4: add.w r7, r12, #0xc */
    s16 = -0x1.fcc9ba0000000p+0f; /* 0x242a8: vldr s16, [pc, #660] */
    s14 = 0x1.fa04380000000p-1f; /* 0x242ac: vldr s14, [pc, #660] */
    *(float *)(r12 + (0)) = s10; /* 0x242b0: vstr s10, [r12] */
    s11 = (s10 * s11); /* 0x242b4: vmul.f32 s11, s10, s11 */
    s19 = *(float *)(r12 + (8)); /* 0x242b8: vldr s19, [r12, #8] */
    s13 = *(float *)(r7 + (4)); /* 0x242bc: vldr s13, [r7, #4] */
    s17 = *(float *)(r7 + (8)); /* 0x242c0: vldr s17, [r7, #8] */
    s11 = s11 + (s19 * s18); /* 0x242c4: vmla.f32 s11, s19, s18 */
    s11 = s11 - (s13 * s16); /* 0x242c8: vmls.f32 s11, s13, s16 */
    s11 = s11 - (s17 * s14); /* 0x242cc: vmls.f32 s11, s17, s14 */
    *(float *)(r7 + (0)) = s11; /* 0x242d0: vstr s11, [r7] */
    s14 = *(float *)(r12 + (4)); /* 0x242d4: vldr s14, [r12, #4] */
    *(float *)(r12 + (8)) = s14; /* 0x242d8: vstr s14, [r12, #8] */
    *(float *)(r12 + (4)) = s10; /* 0x242dc: vstr s10, [r12, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x242e0: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x242e4: vstr s11, [r7, #4] */
L242e8: fn = (s0 < 0.0f); fz = (s0 == 0.0f); fv = (s0 != s0 || 0.0f != 0.0f); fc = !fn; /* 0x242e8: vcmpe.f32 s0, #0 */
    n = fn; z = fz; c = fc; v = fv; /* 0x242ec: vmrs APSR_nzcv, fpscr */
    ; /* 0x242f0: itt ne */
    if (!z) { r12 = to_bits(s0); } /* 0x242f2: vmovne r12, s0 */
    if (!z) { flags_sub(r12, 0x3f800000, &n, &z, &c, &v); } /* 0x242f6: cmpne.w r12, #0x3f800000 */
    if (z) { goto L2439a; } /* 0x242fa: beq 0x2439a */
    r12 = to_bits(s0); /* 0x242fc: vmov r12, s0 */
    flags_sub(r12, 0x40000000, &n, &z, &c, &v); /* 0x24300: cmp.w r12, #0x40000000 */
    if (z) { goto L243d0; } /* 0x24304: beq 0x243d0 */
    s13 = 0x1.0233000000000p-6f; /* 0x24306: vldr s13, [pc, #576] */
    r12 = (uintptr_t)((uint8_t *)state + 124); /* 0x2430a: ldr.w r12, [pc, #0x240] */
    r7 = r12 + (0x8); /* 0x2430e: add.w r7, r12, #0x8 */
    s14 = -0x1.eab5e20000000p-1f; /* 0x24312: vldr s14, [pc, #572] */
    *(float *)(r12 + (0)) = s11; /* 0x24316: vstr s11, [r12] */
    s25 = (s11 * s13); /* 0x2431a: vmul.f32 s25, s11, s13 */
    s17 = *(float *)(r12 + (4)); /* 0x2431e: vldr s17, [r12, #4] */
    s16 = *(float *)(r7 + (4)); /* 0x24322: vldr s16, [r7, #4] */
    s25 = s25 + (s17 * s13); /* 0x24326: vmla.f32 s25, s17, s13 */
    s25 = s25 - (s16 * s14); /* 0x2432a: vmls.f32 s25, s16, s14 */
    *(float *)(r7 + (0)) = s25; /* 0x2432e: vstr s25, [r7] */
    *(float *)(r12 + (4)) = s11; /* 0x24332: vstr s11, [r12, #4] */
    *(float *)(r7 + (4)) = s25; /* 0x24336: vstr s25, [r7, #4] */
    ; /* 0x2433a: nop  */
L2433c: r12 = to_bits(s0); /* 0x2433c: vmov r12, s0 */
    flags_sub(r12, 0x3f800000, &n, &z, &c, &v); /* 0x24340: cmp.w r12, #0x3f800000 */
    if (z) { goto L24444; } /* 0x24344: beq 0x24444 */
    goto L24402; /* 0x24346: b 0x24402 */
L24348: r12 = (uintptr_t)((uint8_t *)state + 436); /* 0x24348: ldr.w r12, [pc, #0x208] */
    s11 = -0x1.6554380000000p-7f; /* 0x2434c: vldr s11, [pc, #520] */
    s17 = 0x1.6554380000000p-7f; /* 0x24350: vldr s17, [pc, #520] */
    r7 = r12 + (0xc); /* 0x24354: add.w r7, r12, #0xc */
    s16 = -0x1.fcdc860000000p+0f; /* 0x24358: vldr s16, [pc, #516] */
    s14 = 0x1.fa01660000000p-1f; /* 0x2435c: vldr s14, [pc, #516] */
    *(float *)(r12 + (0)) = s10; /* 0x24360: vstr s10, [r12] */
    s11 = (s10 * s11); /* 0x24364: vmul.f32 s11, s10, s11 */
    s19 = *(float *)(r12 + (8)); /* 0x24368: vldr s19, [r12, #8] */
    s13 = *(float *)(r7 + (4)); /* 0x2436c: vldr s13, [r7, #4] */
    s18 = *(float *)(r7 + (8)); /* 0x24370: vldr s18, [r7, #8] */
    s11 = s11 + (s19 * s17); /* 0x24374: vmla.f32 s11, s19, s17 */
    s11 = s11 - (s13 * s16); /* 0x24378: vmls.f32 s11, s13, s16 */
    s11 = s11 - (s18 * s14); /* 0x2437c: vmls.f32 s11, s18, s14 */
    *(float *)(r7 + (0)) = s11; /* 0x24380: vstr s11, [r7] */
    s14 = *(float *)(r12 + (4)); /* 0x24384: vldr s14, [r12, #4] */
    *(float *)(r12 + (8)) = s14; /* 0x24388: vstr s14, [r12, #8] */
    *(float *)(r12 + (4)) = s10; /* 0x2438c: vstr s10, [r12, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x24390: vstr s13, [r7, #8] */
L24394: *(float *)(r7 + (4)) = s11; /* 0x24394: vstr s11, [r7, #4] */
    goto L242e8; /* 0x24398: b 0x242e8 */
L2439a: s13 = 0x1.1798460000000p-5f; /* 0x2439a: vldr s13, [pc, #384] */
    r12 = (uintptr_t)((uint8_t *)state + 92); /* 0x2439e: ldr.w r12, [pc, #0x1c8] */
    r7 = r12 + (0x8); /* 0x243a2: add.w r7, r12, #0x8 */
    s17 = -0x1.d8031e0000000p-1f; /* 0x243a6: vldr s17, [pc, #380] */
    *(float *)(r12 + (0)) = s11; /* 0x243aa: vstr s11, [r12] */
    s25 = (s11 * s13); /* 0x243ae: vmul.f32 s25, s11, s13 */
    s16 = *(float *)(r12 + (4)); /* 0x243b2: vldr s16, [r12, #4] */
    s14 = *(float *)(r7 + (4)); /* 0x243b6: vldr s14, [r7, #4] */
    s25 = s25 + (s16 * s13); /* 0x243ba: vmla.f32 s25, s16, s13 */
    s25 = s25 - (s14 * s17); /* 0x243be: vmls.f32 s25, s14, s17 */
    *(float *)(r7 + (0)) = s25; /* 0x243c2: vstr s25, [r7] */
    *(float *)(r12 + (4)) = s11; /* 0x243c6: vstr s11, [r12, #4] */
    *(float *)(r7 + (4)) = s25; /* 0x243ca: vstr s25, [r7, #4] */
    goto L2433c; /* 0x243ce: b 0x2433c */
L243d0: s13 = 0x1.51136e0000000p-5f; /* 0x243d0: vldr s13, [pc, #408] */
    r7 = (uintptr_t)((uint8_t *)state + 108); /* 0x243d4: ldr r7, [pc, #0x198] */
    r12 = r7 + (0x8); /* 0x243d6: add.w r12, r7, #0x8 */
    s14 = -0x1.d0dea40000000p-1f; /* 0x243da: vldr s14, [pc, #408] */
    *(float *)(r7 + (0)) = s11; /* 0x243de: vstr s11, [r7] */
    s25 = (s11 * s13); /* 0x243e2: vmul.f32 s25, s11, s13 */
    s17 = *(float *)(r7 + (4)); /* 0x243e6: vldr s17, [r7, #4] */
    s16 = *(float *)(r12 + (4)); /* 0x243ea: vldr s16, [r12, #4] */
    s25 = s25 + (s17 * s13); /* 0x243ee: vmla.f32 s25, s17, s13 */
    s25 = s25 - (s16 * s14); /* 0x243f2: vmls.f32 s25, s16, s14 */
    *(float *)(r12 + (0)) = s25; /* 0x243f6: vstr s25, [r12] */
    *(float *)(r7 + (4)) = s11; /* 0x243fa: vstr s11, [r7, #4] */
    *(float *)(r12 + (4)) = s25; /* 0x243fe: vstr s25, [r12, #4] */
L24402: r12 = (uintptr_t)((uint8_t *)state + 508); /* 0x24402: ldr.w r12, [pc, #0x174] */
    s11 = -0x1.5436c00000000p-8f; /* 0x24406: vldr s11, [pc, #372] */
    s17 = 0x1.5436c00000000p-8f; /* 0x2440a: vldr s17, [pc, #372] */
    r7 = r12 + (0xc); /* 0x2440e: add.w r7, r12, #0xc */
    s16 = -0x1.fe8e720000000p+0f; /* 0x24412: vldr s16, [pc, #368] */
    s14 = 0x1.fd3d360000000p-1f; /* 0x24416: vldr s14, [pc, #368] */
    *(float *)(r12 + (0)) = s10; /* 0x2441a: vstr s10, [r12] */
    s11 = (s10 * s11); /* 0x2441e: vmul.f32 s11, s10, s11 */
    s19 = *(float *)(r12 + (8)); /* 0x24422: vldr s19, [r12, #8] */
    s13 = *(float *)(r7 + (4)); /* 0x24426: vldr s13, [r7, #4] */
    r10 = to_bits(s0); /* 0x2442a: vmov r10, s0 */
    s11 = s11 + (s19 * s17); /* 0x2442e: vmla.f32 s11, s19, s17 */
    s18 = *(float *)(r7 + (8)); /* 0x24432: vldr s18, [r7, #8] */
    r9 = r10 - (0x40000000); /* 0x24436: sub.w r9, r10, #0x40000000 */
    flags_sub(r9, 0x400000, &n, &z, &c, &v); r9 = r9 - (0x400000); /* 0x2443a: subs.w r9, r9, #0x400000 */
    s11 = s11 - (s13 * s16); /* 0x2443e: vmls.f32 s11, s13, s16 */
    goto L24446; /* 0x24442: b 0x24446 */
L24444: goto L24498; /* 0x24444: b 0x24498 */
L24446: s11 = s11 - (s18 * s14); /* 0x24446: vmls.f32 s11, s18, s14 */
    *(float *)(r7 + (0)) = s11; /* 0x2444a: vstr s11, [r7] */
    s14 = *(float *)(r12 + (4)); /* 0x2444e: vldr s14, [r12, #4] */
    *(float *)(r12 + (8)) = s14; /* 0x24452: vstr s14, [r12, #8] */
    *(float *)(r12 + (4)) = s10; /* 0x24456: vstr s10, [r12, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x2445a: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x2445e: vstr s11, [r7, #4] */
    if (!z) { goto L244d2; } /* 0x24462: bne 0x244d2 */
    s10 = 0x1.4e4c940000000p-8f; /* 0x24464: vldr s10, [pc, #292] */
    r7 = (uintptr_t)((uint8_t *)state + 156); /* 0x24468: ldr r7, [pc, #0x124] */
    r12 = r7 + (0x8); /* 0x2446a: add.w r12, r7, #0x8 */
    s13 = -0x1.f58d9c0000000p-1f; /* 0x2446e: vldr s13, [pc, #292] */
    *(float *)(r7 + (0)) = s11; /* 0x24472: vstr s11, [r7] */
    s31 = (s11 * s10); /* 0x24476: vmul.f32 s31, s11, s10 */
    s16 = *(float *)(r7 + (4)); /* 0x2447a: vldr s16, [r7, #4] */
    s14 = *(float *)(r12 + (4)); /* 0x2447e: vldr s14, [r12, #4] */
    s31 = s31 + (s16 * s10); /* 0x24482: vmla.f32 s31, s16, s10 */
    s31 = s31 - (s14 * s13); /* 0x24486: vmls.f32 s31, s14, s13 */
    *(float *)(r12 + (0)) = s31; /* 0x2448a: vstr s31, [r12] */
    *(float *)(r7 + (4)) = s11; /* 0x2448e: vstr s11, [r7, #4] */
    *(float *)(r12 + (4)) = s31; /* 0x24492: vstr s31, [r12, #4] */
    goto L24788; /* 0x24496: b 0x24788 */
L24498: r12 = (uintptr_t)((uint8_t *)state + 484); /* 0x24498: ldr.w r12, [pc, #0xfc] */
    s11 = -0x1.52ce040000000p-8f; /* 0x2449c: vldr s11, [pc, #252] */
    s17 = 0x1.52ce040000000p-8f; /* 0x244a0: vldr s17, [pc, #252] */
    *(float *)(r12 + (0)) = s10; /* 0x244a4: vstr s10, [r12] */
    s11 = (s10 * s11); /* 0x244a8: vmul.f32 s11, s10, s11 */
    s19 = *(float *)(r12 + (8)); /* 0x244ac: vldr s19, [r12, #8] */
    r7 = r12 + (0xc); /* 0x244b0: add.w r7, r12, #0xc */
    s16 = -0x1.fe95f20000000p+0f; /* 0x244b4: vldr s16, [pc, #236] */
    s11 = s11 + (s19 * s17); /* 0x244b8: vmla.f32 s11, s19, s17 */
    s13 = *(float *)(r7 + (4)); /* 0x244bc: vldr s13, [r7, #4] */
    s14 = 0x1.fd3ddc0000000p-1f; /* 0x244c0: vldr s14, [pc, #228] */
    s18 = *(float *)(r7 + (8)); /* 0x244c4: vldr s18, [r7, #8] */
    s11 = s11 - (s13 * s16); /* 0x244c8: vmls.f32 s11, s13, s16 */
    s11 = s11 - (s18 * s14); /* 0x244cc: vmls.f32 s11, s18, s14 */
    goto L245ac; /* 0x244d0: b 0x245ac */
L244d2: goto L245c4; /* 0x244d2: b 0x245c4 */
L245ac: *(float *)(r7 + (0)) = s11; /* 0x245ac: vstr s11, [r7] */
    s14 = *(float *)(r12 + (4)); /* 0x245b0: vldr s14, [r12, #4] */
    *(float *)(r12 + (8)) = s14; /* 0x245b4: vstr s14, [r12, #8] */
    *(float *)(r12 + (4)) = s10; /* 0x245b8: vstr s10, [r12, #4] */
    *(float *)(r7 + (8)) = s13; /* 0x245bc: vstr s13, [r7, #8] */
    *(float *)(r7 + (4)) = s11; /* 0x245c0: vstr s11, [r7, #4] */
L245c4: s10 = 0x1.1571740000000p-4f; /* 0x245c4: vldr s10, [pc, #484] */
    r12 = (uintptr_t)((uint8_t *)state + 140); /* 0x245c8: ldr.w r12, [pc, #0x1e4] */
    r7 = r12 + (0x8); /* 0x245cc: add.w r7, r12, #0x8 */
    s13 = -0x1.b5bce80000000p-1f; /* 0x245d0: vldr s13, [pc, #480] */
    *(float *)(r12 + (0)) = s11; /* 0x245d4: vstr s11, [r12] */
    s31 = (s11 * s10); /* 0x245d8: vmul.f32 s31, s11, s10 */
    s16 = *(float *)(r12 + (4)); /* 0x245dc: vldr s16, [r12, #4] */
    s14 = *(float *)(r7 + (4)); /* 0x245e0: vldr s14, [r7, #4] */
    r9 = to_bits(s0); /* 0x245e4: vmov r9, s0 */
    s31 = s31 + (s16 * s10); /* 0x245e8: vmla.f32 s31, s16, s10 */
    r10 = r9 - (0x40000000); /* 0x245ec: sub.w r10, r9, #0x40000000 */
    flags_sub(r10, 0x400000, &n, &z, &c, &v); r10 = r10 - (0x400000); /* 0x245f0: subs.w r10, r10, #0x400000 */
    s31 = s31 - (s14 * s13); /* 0x245f4: vmls.f32 s31, s14, s13 */
    *(float *)(r7 + (0)) = s31; /* 0x245f8: vstr s31, [r7] */
    *(float *)(r12 + (4)) = s11; /* 0x245fc: vstr s11, [r12, #4] */
    *(float *)(r7 + (4)) = s31; /* 0x24600: vstr s31, [r7, #4] */
    if (z) { goto L24704; } /* 0x24604: beq 0x24704 */
    s11 = 0x1.c4ecea0000000p-1f; /* 0x24606: vldr s11, [pc, #432] */
    s10 = 0x1.2b51be0000000p-2f; /* 0x2460a: vldr s10, [pc, #432] */
    r12 = (uintptr_t)((uint8_t *)state + 532); /* 0x2460e: ldr.w r12, [pc, #0x1b0] */
    s10 = s10 + (s1 * s11); /* 0x24612: vmla.f32 s10, s1, s11 */
    s10 = (s10 * s12); /* 0x24616: vmul.f32 s10, s10, s12 */
    *(float *)(r12 + (0)) = s10; /* 0x2461a: vstr s10, [r12] */
L2461e: lr = (uintptr_t)((uint8_t *)state + 532); /* 0x2461e: ldr.w lr, [pc, #0x1a0] */
    s14 = -0x1.8b6c600000000p+1f; /* 0x24622: vldr s14, [pc, #416] */
    s16 = 0x1.8b6c600000000p+1f; /* 0x24626: vldr s16, [pc, #416] */
    r11 = lr + (0xc); /* 0x2462a: add.w r11, lr, #0xc */
    s17 = -0x1.57d1f60000000p-3f; /* 0x2462e: vldr s17, [pc, #412] */
    s19 = 0x1.99999a0000000p-1f; /* 0x24632: vldr s19, [pc, #412] */
    s12 = 1.000000e+00f; /* 0x24636: vmov.f32 s12, #1.000000e+00 */
    s18 = -0x1.b887d60000000p-5f; /* 0x2463a: vldr s18, [pc, #408] */
    s20 = 0x1.50b9540000000p+0f; /* 0x2463e: vldr s20, [pc, #408] */
    r7 = r11 + (0xc); /* 0x24642: add.w r7, r11, #0xc */
    s21 = -0x1.f3b4540000000p-1f; /* 0x24646: vldr s21, [pc, #404] */
    s22 = 0x1.f3b4540000000p-1f; /* 0x2464a: vldr s22, [pc, #404] */
    r9 = r7 + (0xc); /* 0x2464e: add.w r9, r7, #0xc */
    s23 = -0x1.7abc640000000p-1f; /* 0x24652: vldr s23, [pc, #400] */
    s24 = -0x1.3024dc0000000p-3f; /* 0x24656: vldr s24, [pc, #400] */
    s26 = 0x1.fff2e40000000p-1f; /* 0x2465a: vldr s26, [pc, #400] */
    s13 = 0x1.a363720000000p-14f; /* 0x2465e: vldr s13, [pc, #400] */
    s25 = (s15 + s25); /* 0x24662: vadd.f32 s25, s15, s25 */
    r12 = r7 + (0x18); /* 0x24666: add.w r12, r7, #0x18 */
    s27 = -0x1.be4acc0000000p+2f; /* 0x2466a: vldr s27, [pc, #392] */
    s28 = 0x1.be4acc0000000p+2f; /* 0x2466e: vldr s28, [pc, #392] */
    r10 = r7 + (0x24); /* 0x24672: add.w r10, r7, #0x24 */
    s29 = -0x1.ab982e0000000p-1f; /* 0x24676: vldr s29, [pc, #388] */
    s30 = -0x1.4c39940000000p-3f; /* 0x2467a: vldr s30, [pc, #388] */
    s10 = *(float *)(lr + (0)); /* 0x2467e: vldr s10, [lr] */
    s15 = *(float *)(lr + (8)); /* 0x24682: vldr s15, [lr, #8] */
    s11 = *(float *)(r11 + (4)); /* 0x24686: vldr s11, [r11, #4] */
    s14 = (s10 * s14); /* 0x2468a: vmul.f32 s14, s10, s14 */
    s12 = s12 - (s1 * s19); /* 0x2468e: vmls.f32 s12, s1, s19 */
    s19 = *(float *)(r11 + (8)); /* 0x24692: vldr s19, [r11, #8] */
    s13 = s13 + (s3 * s26); /* 0x24696: vmla.f32 s13, s3, s26 */
    s14 = s14 + (s15 * s16); /* 0x2469a: vmla.f32 s14, s15, s16 */
    s25 = (s25 + s31); /* 0x2469e: vadd.f32 s25, s25, s31 */
    s12 = (s12 * s20); /* 0x246a2: vmul.f32 s12, s12, s20 */
    s15 = (s25 * s13); /* 0x246a6: vmul.f32 s15, s25, s13 */
    s14 = s14 - (s11 * s17); /* 0x246aa: vmls.f32 s14, s11, s17 */
    s13 = (s12 * s2); /* 0x246ae: vmul.f32 s13, s12, s2 */
    s2 = (s15 * s27); /* 0x246b2: vmul.f32 s2, s15, s27 */
    s12 = (s13 * s21); /* 0x246b6: vmul.f32 s12, s13, s21 */
    s14 = s14 - (s19 * s18); /* 0x246ba: vmls.f32 s14, s19, s18 */
    *(float *)(r11 + (0)) = s14; /* 0x246be: vstr s14, [r11] */
    s16 = *(float *)(lr + (4)); /* 0x246c2: vldr s16, [lr, #4] */
    *(float *)(lr + (8)) = s16; /* 0x246c6: vstr s16, [lr, #8] */
    *(float *)(lr + (4)) = s10; /* 0x246ca: vstr s10, [lr, #4] */
    *(float *)(r11 + (8)) = s11; /* 0x246ce: vstr s11, [r11, #8] */
    *(float *)(r11 + (4)) = s14; /* 0x246d2: vstr s14, [r11, #4] */
    *(float *)(r7 + (0)) = s13; /* 0x246d6: vstr s13, [r7] */
    s16 = *(float *)(r7 + (8)); /* 0x246da: vldr s16, [r7, #8] */
    s10 = *(float *)(r9 + (4)); /* 0x246de: vldr s10, [r9, #4] */
    s11 = *(float *)(r9 + (8)); /* 0x246e2: vldr s11, [r9, #8] */
    s12 = s12 + (s16 * s22); /* 0x246e6: vmla.f32 s12, s16, s22 */
    s12 = s12 - (s10 * s23); /* 0x246ea: vmls.f32 s12, s10, s23 */
    s12 = s12 - (s11 * s24); /* 0x246ee: vmls.f32 s12, s11, s24 */
    *(float *)(r9 + (0)) = s12; /* 0x246f2: vstr s12, [r9] */
    s11 = *(float *)(r7 + (4)); /* 0x246f6: vldr s11, [r7, #4] */
    s14 = (s14 + s12); /* 0x246fa: vadd.f32 s14, s14, s12 */
    *(float *)(r7 + (8)) = s11; /* 0x246fe: vstr s11, [r7, #8] */
    goto L24706; /* 0x24702: b 0x24706 */
L24704: goto L24788; /* 0x24704: b 0x24788 */
L24706: *(float *)(r7 + (4)) = s13; /* 0x24706: vstr s13, [r7, #4] */
    *(float *)(r9 + (8)) = s10; /* 0x2470a: vstr s10, [r9, #8] */
    *(float *)(r9 + (4)) = s12; /* 0x2470e: vstr s12, [r9, #4] */
    *(float *)(r12 + (0)) = s15; /* 0x24712: vstr s15, [r12] */
    s10 = *(float *)(r12 + (8)); /* 0x24716: vldr s10, [r12, #8] */
    s11 = *(float *)(r10 + (4)); /* 0x2471a: vldr s11, [r10, #4] */
    s12 = *(float *)(r10 + (8)); /* 0x2471e: vldr s12, [r10, #8] */
    s2 = s2 + (s10 * s28); /* 0x24722: vmla.f32 s2, s10, s28 */
    s2 = s2 - (s11 * s29); /* 0x24726: vmls.f32 s2, s11, s29 */
    s2 = s2 - (s12 * s30); /* 0x2472a: vmls.f32 s2, s12, s30 */
    *(float *)(r10 + (0)) = s2; /* 0x2472e: vstr s2, [r10] */
    s10 = (s14 + s2); /* 0x24732: vadd.f32 s10, s14, s2 */
    s12 = *(float *)(r12 + (4)); /* 0x24736: vldr s12, [r12, #4] */
    *(float *)(r12 + (8)) = s12; /* 0x2473a: vstr s12, [r12, #8] */
    s10 = (s10 * s9); /* 0x2473e: vmul.f32 s10, s10, s9 */
    *(float *)(r12 + (4)) = s15; /* 0x24742: vstr s15, [r12, #4] */
    *(float *)(r10 + (8)) = s11; /* 0x24746: vstr s11, [r10, #8] */
    *(float *)(r10 + (4)) = s2; /* 0x2474a: vstr s2, [r10, #4] */
    *(float *)(r5 + (0)) = s10; /* 0x2474e: vstr s10, [r5] */
    *(float *)(r5 + (4)) = s10; /* 0x24752: vstr s10, [r5, #4] */
L24756: flags_add(r3, 0x2, &n, &z, &c, &v); r3 = r3 + (0x2); /* 0x24756: adds r3, r3, #0x2 */
    flags_sub(r3, r1, &n, &z, &c, &v); /* 0x24758: cmp r3, r1 */
    if (n != v) { goto L23c2c; } /* 0x2475a: blt.w 0x23c2c */
    r0 = (uintptr_t)((uint8_t *)state + 0); /* 0x2475e: ldr r0, [pc, #0xa4] */
    *(float *)(r0 + (36)) = s8; /* 0x24760: vstr s8, [r0, #36] */
    *(float *)(r0 + (40)) = s7; /* 0x24764: vstr s7, [r0, #40] */
    *(uint8_t *)(r0 + (0)) = r4; /* 0x24768: strb r4, [r0] */
    *(float *)(r0 + (32)) = s0; /* 0x2476a: vstr s0, [r0, #32] */
    *(float *)(r0 + (28)) = s6; /* 0x2476e: vstr s6, [r0, #28] */
    *(float *)(r0 + (8)) = s3; /* 0x24772: vstr s3, [r0, #8] */
    *(float *)(r0 + (16)) = s1; /* 0x24776: vstr s1, [r0, #16] */
    *(float *)(r0 + (24)) = s9; /* 0x2477a: vstr s9, [r0, #24] */
    ; /* 0x24780: vpop {d8, d9, d10, d11, d12, d13, d14, d15} */
    return; /* 0x24784: pop.w {r4, r5, r6, r7, r8, r9, r10, r11, pc} */
L24788: s11 = 0x1.13b14a0000000p+0f; /* 0x24788: vldr s11, [pc, #124] */
    s10 = 0x1.99999a0000000p-4f; /* 0x2478c: vldr s10, [pc, #124] */
    r12 = (uintptr_t)((uint8_t *)state + 532); /* 0x24790: ldr.w r12, [pc, #0x2c] */
    s10 = s10 + (s1 * s11); /* 0x24794: vmla.f32 s10, s1, s11 */
    s10 = (s10 * s12); /* 0x24798: vmul.f32 s10, s10, s12 */
    *(float *)(r12 + (0)) = s10; /* 0x2479c: vstr s10, [r12] */
    goto L2461e; /* 0x247a0: b 0x2461e */
L247a4: s7 = 1.000000e+00f; /* 0x247a4: vmov.f32 s7, #1.000000e+00 */
    goto L23d1a; /* 0x247a8: b.w 0x23d1a */
}

AMPERO_EFFECT(init, process);
