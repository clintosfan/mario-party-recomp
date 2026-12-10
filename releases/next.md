**Fixed:**

- **Memory Match's intro stalled as it began** ([#337](https://github.com/n64hub/mario-party-recomp/issues/337)): the intro draws its picture layers as about 300 strips a frame. The renderer, matching each strip with the frame before to draw smooth frames between the game's, compared every strip with every other one again for each pair, 35-60 ms a frame. The game stalled for 1-2 s as the intro began, and its first part was never shown. The matching now takes about 6 ms, and the intro plays from the start.
