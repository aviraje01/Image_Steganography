
# Image Steganography using LSB Technique in C

![Language](https://img.shields.io/badge/Language-C-blue)
![Compiler](https://img.shields.io/badge/Compiler-GCC-green)
![Technique](https://img.shields.io/badge/Technique-LSB-orange)
![Image Format](https://img.shields.io/badge/Image_Format-BMP-purple)
![Interface](https://img.shields.io/badge/Interface-CLI-red)

## 📌 Project Overview

Image Steganography is a C programming project that implements the Least Significant Bit (LSB) technique to conceal text information inside a 24-bit BMP image.

The application provides encoding and decoding operations. During encoding, secret information is embedded into the least significant bits of image data. During decoding, the hidden information is extracted and reconstructed into a text file.

The project demonstrates practical implementation of bitwise operations, binary file handling, structures, pointers, and low level data manipulation using C programming.

## 🎯 Objectives

- Understand the fundamentals of image steganography.
- Implement the Least Significant Bit technique.
- Embed and extract text information from BMP images.
- Understand binary file processing.
- Develop practical knowledge of bitwise operations.
- Implement modular programming using C.

## ✨ Key Features

- Supports 24-bit BMP images.
- Embeds secret text files into image data.
- Extracts hidden information from encoded images.
- Implements LSB based encoding and decoding.
- Validates available image capacity.
- Preserves the BMP header.
- Produces minimal visual changes to the carrier image.
- Supports command line based operations.
- Uses separate encoding and decoding modules.

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C Programming | Core implementation |
| GCC Compiler | Compilation |
| LSB Technique | Information hiding |
| BMP Image Format | Carrier image |
| Binary File Handling | Image processing |
| Bitwise Operators | Bit manipulation |
| Structures | Data organization |
| Pointers | Memory and data processing |
| Git and GitHub | Version control |

## 📂 Project Structure

```text
Image_Steganography/
│
├── main.c           # Main program and operation selection
├── encode.c         # Encoding implementation
├── encode.h         # Encoding declarations
├── decode.c         # Decoding implementation
├── decode.h         # Decoding declarations
├── common.h         # Common definitions
├── types.h          # User defined data types
├── beautiful.bmp    # Original carrier image
├── secret.txt       # Secret information
├── stego_img.bmp    # Encoded image
├── output.txt       # Extracted information
├── document.txt     # Project documentation
└── README.md        # Project overview
```

## 🔐 What is Steganography?

Steganography is a technique used to conceal information inside another file, such as an image, audio file, or video.

Unlike cryptography, which transforms the original information into an unreadable format, steganography attempts to conceal the existence of the information.

Steganography alone does not provide encryption.

## 💡 Least Significant Bit Technique

The LSB technique modifies the least significant bit of an image byte to store a single bit of secret information.

### Example

```text
Original Image Byte : 11010110
Secret Bit          :        1
Modified Image Byte : 11010111
```

Only the least significant bit is modified. This results in a very small change in the pixel color value.

Eight image data bytes are required to store one byte of secret information.

## ⚙️ Encoding Process

1. Accept encoding arguments from the command line.
2. Open the original BMP image and secret text file.
3. Calculate the available image capacity.
4. Validate whether the secret information can fit.
5. Copy the BMP header into the output image.
6. Embed identification information and file metadata.
7. Embed the secret file contents using the LSB technique.
8. Copy the remaining image data.
9. Generate the encoded BMP image.

## ⚙️ Decoding Process

1. Accept decoding arguments from the command line.
2. Open the encoded BMP image.
3. Locate the embedded information.
4. Validate the identification information.
5. Extract the embedded file metadata.
6. Recover the secret information from image data.
7. Write the extracted information into an output file.

## 🔄 Project Workflow

```mermaid
flowchart TD
    A([Start]) --> B[Read Command Line Arguments]
    B --> C{Select Operation}
    C -->|Encoding| D[Open BMP and Secret File]
    D --> E{Validate Image Capacity}
    E -->|Insufficient| F[Display Error]
    E -->|Sufficient| G[Copy BMP Header]
    G --> H[Embed Data using LSB]
    H --> I[Generate Encoded Image]
    C -->|Decoding| J[Open Encoded Image]
    J --> K[Validate Embedded Information]
    K --> L[Extract Hidden Data]
    L --> M[Generate Output Text File]
    I --> N([End])
    M --> N
    F --> N
```

## 🚀 Installation and Execution

### Prerequisites

- GCC Compiler
- Linux or Windows with WSL
- 24-bit BMP Image
- Secret Text File

### Step 1: Clone the Repository

```bash
git clone https://github.com/aviraje01/Image_Steganography.git
cd Image_Steganography
```

### Step 2: Compile the Program

```bash
gcc main.c encode.c decode.c -o steganography
```

### Step 3: Encoding

```bash
./steganography -e beautiful.bmp secret.txt
```

This generates the encoded image:

```text
stego_img.bmp
```

### Step 4: Decoding

```bash
./steganography -d stego_img.bmp recovered.txt
```

The extracted information is stored in:

```text
recovered.txt
```

### Step 5: Verify the Extracted Data

```bash
cmp secret.txt recovered.txt
```

If both files are identical, the command produces no output and returns a successful exit status.

## 🖼️ Image Comparison

| Original Image | Encoded Image |
|---|---|
| ![Original](beautiful.bmp) | ![Encoded](stego_img.bmp) |
| Before encoding | After encoding |

The LSB technique introduces minimal changes to the image data, making the embedded information difficult to notice through visual inspection alone.

## 📊 Input and Output Files

| File | Description |
|---|---|
| beautiful.bmp | Original carrier image |
| secret.txt | Information to be embedded |
| stego_img.bmp | Image containing hidden information |
| recovered.txt | Extracted secret information |

## 📈 Applications

- Digital watermarking
- Information hiding
- Multimedia data protection research
- Digital forensics
- Image processing
- Cybersecurity education
