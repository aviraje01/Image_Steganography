# Image Steganography in C

A command line program that embeds a text file in a 24-bit BMP image and extracts it again. It uses the least significant bit of each carrier byte and checks the image capacity before encoding.

## Build and run

Use GCC from the project folder. Run these commands in a working copy because encoding writes to `stego_img.bmp` by default.

```sh
gcc main.c encode.c decode.c -o steganography
./steganography -e beautiful.bmp secret.txt
./steganography -d stego_img.bmp recovered.txt
cmp secret.txt recovered.txt
```

If the final command prints nothing and exits successfully, the recovered text matches the original sample byte for byte.

## Project files

| File | Purpose |
| --- | --- |
| `main.c` | Selects encoding or decoding |
| `encode.c` and `encode.h` | Embed the input text in the BMP |
| `decode.c` and `decode.h` | Recover the embedded text |
| `beautiful.bmp` and `secret.txt` | Sample carrier image and sample input |
| `document.txt` | Project notes and data layout |

Author: Aviraje Bhosale
