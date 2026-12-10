**Fixed:**

- **Diagonal ridges across the sea in Bombs Away and Shy Guy Says** ([#379](https://github.com/n64hub/mario-party-recomp/issues/379)): at a high resolution with Texture Filtering on Original, the water behind these two minigames showed rows of diagonal ridges, one per texel of its texture. That sea is now drawn smoothly, with true bilinear filtering. Everything else in them, the HUD included, looks as it did, and Texture Filtering on Nearest is unchanged.
