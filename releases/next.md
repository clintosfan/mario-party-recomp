**Fixed:**

- **Crash or black screen as a party ends** ([#290](https://github.com/n64hub/mario-party-recomp/issues/290)): after a long party the ending's cutscene asked for memory the game had not yet given back from the party, found none, and wrote to address 0: a crash on Linux, a screen that stayed black on Windows. That memory now comes from a reserve of its own, and the ending plays. A crash on Linux also prints where it happened.
