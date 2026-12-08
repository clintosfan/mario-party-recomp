**Fixed:**

- **A board's 2D picture at 4:3** (the opening "This is the First Map" and the other board pictures) was drawn a hair narrow, leaving a black line one pixel wide down its right edge beside the bar. It now reaches the bar.
- **The opening's green-screen intro above 30 fps** (Toad and the star before the first board) stood still every other frame, the scrolling green backdrop held between the game's frames. It now scrolls smoothly at any frame rate.
- **A crash partway through a party on a board** (Peach's Birthday Cake, Mario's Rainbow Castle: an access violation, the board's "B Map / R Overview" on screen). Evening out the seams between a model's textures could write a few colours past the end of a palette, over the game's record of the memory after it, and some turns later the game crashed freeing that memory. Those colours now stay inside the palette's memory.
