#include "red_detector.h"
#include "config.h"

void decodeRGB565(uint8_t hi, uint8_t lo, uint8_t &r, uint8_t &g, uint8_t &b) {
    // OV2640 outputs RGB565 in big-endian byte order:
    //   hi = RRRRRGGG, lo = GGGBBBBB
    uint16_t px = ((uint16_t)hi << 8) | lo;

    uint8_t r5 = (px >> 11) & 0x1F;
    uint8_t g6 = (px >> 5)  & 0x3F;
    uint8_t b5 =  px        & 0x1F;

    // Expand 5/6/5-bit channels cleanly across full 0..255 range.
    r = (r5 << 3) | (r5 >> 2);
    g = (g6 << 2) | (g6 >> 4);
    b = (b5 << 3) | (b5 >> 2);
}

bool isRedPixel(uint8_t r, uint8_t g, uint8_t b) {
    if (r < RED_MIN_R) {
        return false;
    }
    if ((int)r - (int)g < RED_MIN_DIFF_G) {
        return false;
    }
    if ((int)r - (int)b < RED_MIN_DIFF_B) {
        return false;
    }
    uint8_t maxGB = (g > b) ? g : b;
    if ((uint32_t)r * 100U < (uint32_t)maxGB * (uint32_t)RED_RATIO_PCT) {
        return false;
    }
    return true;
}

RedTarget detectRedTarget(const camera_fb_t *fb) {
    RedTarget result = { false, 0, 0, 0, 0, 0, 0, 0 };

    if (fb == nullptr || fb->buf == nullptr) {
        return result;
    }

    const int w = (int)fb->width;
    const int h = (int)fb->height;
    const size_t expectedBytes = (size_t)w * (size_t)h * 2U;
    if (w <= 0 || h <= 0 || fb->len < expectedBytes) {
        return result;
    }

    const int midX = w / 2;
    const int midY = h / 2;

    uint32_t sumX = 0;
    uint32_t sumY = 0;
    int area = 0;

    const uint8_t *buf = fb->buf;

    for (int y = 0; y < h; y++) {
        bool prevRed = false;
        const size_t rowOffset = (size_t)y * (size_t)w * 2U;

        for (int x = 0; x < w; x++) {
            const size_t idx = rowOffset + (size_t)x * 2U;
            uint8_t r, g, b;
            decodeRGB565(buf[idx], buf[idx + 1], r, g, b);

            if (x == midX && y == midY) {
                result.centerR = r;
                result.centerG = g;
                result.centerB = b;
            }

            const bool rawRed = isRedPixel(r, g, b);
            const bool counted = USE_NEIGHBOR_FILTER ? (rawRed && prevRed) : rawRed;
            prevRed = rawRed;

            if (counted) {
                sumX += (uint32_t)x;
                sumY += (uint32_t)y;
                area++;
            }
        }
    }

    result.area = area;

    if (area >= MIN_RED_AREA) {
        result.found = true;
        result.cx    = (int)(sumX / (uint32_t)area);
        result.cy    = (int)(sumY / (uint32_t)area);

        // Sign convention: negative = LEFT of center, positive = RIGHT of center.
        int err = ((result.cx - midX) * 100) / midX;
        if (err < -100) err = -100;
        if (err >  100) err =  100;
        result.errX = err;
    }

    return result;
}
