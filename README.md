# PixelSorting

This is a small projet where I use Raylib and C to shuffle the pixels of an image to then sort them back in place using differents sorting algorithms. In that way we can see the differents pattern created by the algorithms

# How to build

### Requirements

This program only work on linux for now

First install the required packages

##### For Debian/Ubuntu

```bash
sudo apt install build-essentials
```

Clone this repository

```bash
    git clone "https://github.com/EnolaK64/pixelSorting.git"
```

Then enter in the cloned repository

```bash
    cd pixelSorting
```

And finally use MakeFile to build

```bash
    make
```

The binary file will be at the directory root

# How to use

To add images you have to put them in a directory named assets located at the same level than your binary file

# TODO

- Make code portable

# License

This project is licensed under the MIT License, see [LICENSE](LICENSE).

It uses [raylib](https://github.com/raysan5/raylib) by Ramon Santamaria
(@raysan5), licensed under the zlib/libpng license.
See [THIRD-PARTY-LICENSES](THIRD-PARTY-LICENSES).
