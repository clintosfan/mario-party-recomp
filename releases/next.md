**Fixed:**

- **Lakitu's banner on the minigame roulette jittered** ([#345](https://github.com/n64hub/mario-party-recomp/issues/345)): the game bobs Lakitu and the "4 PLAYER GAME" sign up and down 5 pixels, but placed them at whole pixels, so at a large window they moved in steps of several pixels, held still for up to a quarter of a second at a time. They now move a quarter pixel at a time, smoothly, and look the same as before.
