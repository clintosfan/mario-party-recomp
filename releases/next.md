**Fixed:**

- In Coin Block Blitz, a ? block falling into the back half of the field is drawn whole all the way down. From high up it passed nearer the camera than the camera's near plane, so it was drawn sliced along a slant, its inside showing, until it fell past it ([#313](https://github.com/n64hub/mario-party-recomp/issues/313)).

- In Face Lift with Aspect Ratio Expand, the Bowser faces of players 2, 3 and 4 sit in the middle of their quarters, over their names, as player 1's does. Before, player 3's was drawn left of centre and players 2 and 4's right of it. Contributed by clintosfan ([#330](https://github.com/n64hub/mario-party-recomp/issues/330)).
