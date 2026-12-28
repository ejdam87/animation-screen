from PIL import Image, ImageOps

im = Image.open("high_res_fire.jpg").convert("RGB")

# crop to a centred square, then average down to 16x16
small = ImageOps.fit(im, (16, 16), method=Image.Resampling.BOX)
small.save("fire_16x16.png")

small = small.point(lambda v: round(255 * (v / 255) ** 2.2))

with open("fire.h", "w") as f:
    f.write("#pragma once\n#include <stdint.h>\n\n")
    f.write("const uint32_t FIRE[16][16] = {\n")
    for y in range(16):
        row = ", ".join("0x%02X%02X%02X" % small.getpixel((x, y)) for x in range(16))
        f.write(f"  {{{row}}},\n")
    f.write("};\n")
