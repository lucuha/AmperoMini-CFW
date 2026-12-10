/* Gain-dependent third-order section shared by the init and live callbacks. */
static inline void update_drive_filter(float gain)
{
    float *coefficient = state + 37;
    float drive = gain * from_bits(0x3f7ff972u);
    /* The stock filter squares the gain before applying the minimum. */
    const float square = drive * drive;
    if (drive < 0.01f)
        drive = 0.01f;

    const float high = drive * from_bits(0x420f37adu);
    const float low = drive * from_bits(0x41f0b34du);
    coefficient[0] = (float)(((double)high + 0.8924363) * drive);
    coefficient[1] = (from_bits(0x3f815105u) - low) * drive;
    coefficient[2] = (float)((-(double)high - 0.6567398) * drive);
    coefficient[3] = (float)(((double)low - 0.774588) * drive);

    const float first = drive * from_bits(0x3d477270u);
    const float second = drive * from_bits(0x3d375496u);
    coefficient[4] = (square + first) + from_bits(0x3a1399bcu);
    coefficient[5] = (-3.0f * square - second) + from_bits(0x3a27176du);
    coefficient[6] = (3.0f * square - first) - from_bits(0x39d93cb3u);
    coefficient[7] = (-square + second) - from_bits(0x3a001c0bu);
}
