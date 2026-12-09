**Fixed:**

- **Models missing parts after a screen freeze** ([#290](https://github.com/n64hub/mario-party-recomp/issues/290)): the game freezes the screen by copying it into memory it later gives to other models. The renderer kept that copy as a picture, so a model loaded there later (Boo's body on DK's Jungle Adventure, parts of Bowser, a minigame's preview) could draw the old, often black, picture instead of its own. The freeze now copies the screen to memory of its own.
