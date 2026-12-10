# Whacky Mannor

### "Group" members:
- Dean Sabbah 101199120

### Setup
- Import the project into whatever IDE you're using
    - Make sure to include the ofxGUI and ofxAssimpModelLoader addons.
- You may need to manually move/copy the data folder into the bin folder
- As long as you openFrameworks set up is fine, all you should need to do is build the program and run it. (`make Release && make RunRelease`)

### Controls
Change the camera orientation with the mouse. w ,a ,s ,p to move around. E is the action button (you'll be promted when you're near a door). Esc to pause the game.

### Code Orginization
All cpp and header files are located in the src folder. They are subdivided based on general catigories.

All shader code is in data/shders. The shaders are sorted based on the class that uses them and are named after their function.

Textures and other assets are also located in the data folder, in their respective subdirectories.

### Discussion

#### Bugs:
- Can get stuck in doors. This can cause soft bricks if the door gets locked

#### Incomplete Implementations:
- I intend to complete 2 more rooms
- 1 SSE to complete
- I'll probably tune a lot of the effects that currently exist for final release
- Hopefully, if I have time, more scenery

#### Other:
I started this project really late, and on my own. I know that that's my own fault but it will limit what I am able to do. Currently, the asthetics look like they might have come from a ps2 game (if I'm being generous) but I don't know if I'll have time to add much polish. Tbf, considering that I'm doing this on my own and how long (short) ago I started, I'm pretty happy with my current progress.