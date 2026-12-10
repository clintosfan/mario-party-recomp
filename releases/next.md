**Fixed:**

- **Two vertical lines beside the Slot Machine's spotlight** ([#376](https://github.com/n64hub/mario-party-recomp/issues/376)): at some window sizes (3840x2160, 4096x2160, 2560x1440) the dimmed sides were drawn one game pixel too far left of the bright middle, so a column beside each edge of the spotlight was left undimmed (a bright line) and one was dimmed twice (a dark line). The sides now meet the spotlight exactly, at every size.
