# Whacky Manor

### "Group" members:
- Dean Sabbah 101199120

### Setup
- Import the project into whatever IDE you're using
    - Make sure to include the ofxGUI and ofxAssimpModelLoader addons.
- As long as you openFrameworks set up is fine, all you should need to do is build the program and run it. The easiest way to do that is to create a new project with the openFrameworks project generator and import the source code.

### Controls
Change the camera orientation with the mouse. w ,a ,s ,p to move around. E is the action button (you'll be promted when you're near a door). Esc to pause the game.

### Code Orginization
All cpp and header files are located in the src folder. They are subdivided based on general catigories.

All shader code is in data/shders. The shaders are sorted based on the class that uses them and are named after their function.

Textures and other assets are also located in the data folder, in their respective subdirectories.

### Discussion

#### Bugs:
- Can get stuck in doors. This can cause soft bricks if the door gets locked
- If the player presses a move key before the level has completly loaded, they can start moving before the game starts checking for collisions