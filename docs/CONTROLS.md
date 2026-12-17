# Controls

Part of [Deep Fear Recomp](../README.md).

The game is played with the Saturn's pad, or with the 3D Control Pad's stick (below). Every button
can be changed on the Controls page of the menu that Esc opens (Start and Back together on a
gamepad).

| Saturn pad | Keyboard | Gamepad | In the game |
| --- | --- | --- | --- |
| Up, Down | Arrow keys | D-pad | John walks forward or back; up and down in the menus |
| Left, Right | Arrow keys | D-pad | John turns |
| Start | Return | Start | The menu (items, weapons, the map); skips a scene or a movie |
| A | Z | West (X on an Xbox pad) | Choose; yes to the game's questions (taking what John has found) |
| B | X | South (A) | Back out of a menu |
| C | C | East (B) | Look at and use what is in front of John (the ERS sub, a terminal, a message); fire while aiming |
| X | A | Left shoulder | |
| Y | S | North (Y) | The floor map, on the map screen |
| Z | D | Right shoulder | |
| L | Q | Left trigger | |
| R | E | Right trigger | Held: John aims his weapon |

The last column is what the input recordings in `games/deepfear/movies/` do with each button and what
the game does then; X, Y (outside the map), Z, L and B held while walking have not been tried. The
game's own manual is the place for the rest.

## The 3D Control Pad's stick

The Saturn's 3D Control Pad had an analog stick, and *Deep Fear* knows it: with the pad switched to
its analog mode, John turns to where the stick points, as the camera sees the room, and walks there,
in place of turning with left and right and walking with up. The port gives the game that pad.

- **Controller** on the Controls page says which pad the game is given:
  - **Automatic**, the default: the 3D Control Pad while a gamepad's left stick is in use, and the
    Saturn's ordinary pad again once the d-pad or an arrow key is pressed, so either can be used at any
    moment. The stick let go for 0.6 s gives back the ordinary pad too.
  - **Saturn pad**: the game is given only the ordinary pad, as on a Saturn without the 3D Control
    Pad. The left stick is the d-pad, as it is in a game that knows nothing of the 3D Control Pad.
  - **3D Control Pad**: the game is given the 3D Control Pad always, with the keyboard alone too. With
    the stick at rest, the d-pad and the arrow keys push its stick all the way, so up walks John up the
    screen and left walks him to its left, as the camera sees the room, instead of turning him.
- How far the stick is pushed does not matter: the game walks at one speed. The game itself turns the
  stick's angle into John's facing, the camera's angle added.
- The triggers are the analog pad's too, and L and R as on the Saturn's pad.

`--features analog_pad=1` gives the Saturn pad for one run (`=2` the 3D Control Pad), and the launchers
take `--controller=automatic|saturn|3d` for one start (RecompLauncher has it as Controller in its settings).
Input recordings keep the stick: a line can end with the stick's position for each player (`x y r l` in
hex, or `-` for the digital pad), and `games/deepfear/movies/disc_change.txt` ends with a walk on the
stick.

It has been checked in runs with no window, played from recordings: the stick right and up walked
John to where it pointed in the room as the camera showed it, half way gave the same speed as all the
way, and a run recorded with the stick played back the same. Not yet tried with a real gamepad's stick.
The 3D Control Pad choice's keys and d-pad pushing the stick were checked by reading the code only: a
recording plays back what it holds, whatever the choice, so it cannot show them.

## The port's own keys

| Key | |
| --- | --- |
| Esc (Start and Back on a gamepad) | The menu: settings, controls, save states, Change disc |
| F5, F9 | Save the state, load it |
| F6, F7 | The state slot before, the next |
| F11, or Alt and Return | Full screen |
