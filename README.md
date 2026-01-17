# **Project Title:**

**Chrome Dino Game Clone using SDL2 (Object-Oriented Programming)**

# **1. Introduction**

The Chrome Dino game is a simple but engaging endless runner game where a dinosaur runs continuously and the player must avoid obstacles by jumping or ducking. This project aims to recreate this game using **C++** and the **SDL2** multimedia library, following Object-Oriented Programming (OOP) principles.

### **1.1 Objectives**

- Implement the core mechanics of the Chrome Dino game:
  - Running, jumping, ducking
  - Random obstacle generation
  - Collision detection
  - Scoring and high score tracking
  - Night mode transition
  - Sound effects and background music
- Use OOP to create modular and reusable game components.

# **2. Tools & Environment**

| Tool             | Version/Details                      |
| ---------------- | ------------------------------------ |
| **C++ Compiler** | g++ / MinGW                          |
| **SDL2**         | Graphics & input                     |
| **SDL_image**    | PNG image support                    |
| **SDL_ttf**      | Text rendering                       |
| **SDL_mixer**    | Sound and music support              |
| **IDE**          | Dev-C++ / CodeBlocks / Visual Studio |

# **3. System Design**

The game is divided into **four main modules**:

1. **Dino**
2. **Obstacle**
3. **Ground**
4. **Game Manager**

Each module is implemented as a class, encapsulating data and behavior.

# **4. Class Structure**

---

## **4.1 Dino Class**

### **4.1.1 Purpose**

The Dino class controls:

- Player animation
- Jumping and ducking mechanics
- Physics (gravity)

### **4.1.2 Data Members**

| Variable           | Type   | Purpose                        |
| ------------------ | ------ | ------------------------------ |
| `SDL_Rect rect`    | struct | Dino position & size           |
| `bool jumping`     | flag   | Jump state                     |
| `bool ducking`     | flag   | Duck state                     |
| `float velocityY`  | float  | Jump velocity                  |
| `int frame`        | int    | Animation frame index          |
| `int frameDelay`   | int    | Delay between animation frames |
| `int frameCounter` | int    | Counter for animation          |

### **4.1.3 Functions**

### **Jump**

```cpp
void jump() {
    if (!jumping && !ducking) {
        jumping = true;
        velocityY = -20;
    }
}

```

**Explanation:**

- Prevents jump while ducking or already jumping.
- `velocityY` negative value moves Dino upward.

### **Update**

```cpp
void update() {
    if (jumping) {
        rect.y += velocityY;
        velocityY += 1.0f;
        if (rect.y >= 200) {
            rect.y = 200;
            jumping = false;
        }
    }

    rect.h = ducking ? 25 : 40;

    frameCounter++;
    if (frameCounter >= frameDelay) {
        frame = (frame + 1) % 2;
        frameCounter = 0;
    }
}

```

**Explanation:**

- Applies gravity using `velocityY += 1.0`.
- Stops jump when Dino lands.
- Changes height when ducking.
- Animation frame switching.

## **4.2 Obstacle Class**

### **4.2.1 Purpose**

Controls obstacles:

- Cacti (ground obstacles)
- Birds (flying obstacles)

### **4.2.2 Data Members**

| Variable          | Type   | Purpose                   |
| ----------------- | ------ | ------------------------- |
| `SDL_Rect rect`   | struct | Obstacle position & size  |
| `bool flying`     | flag   | Determines bird or cactus |
| `int cactusType`  | int    | Cactus size type          |
| `int birdType`    | int    | Bird size type            |
| `float wingAngle` | float  | Wing flapping angle       |
| `float wingSpeed` | float  | Wing animation speed      |
| `int frame`       | int    | Bird animation frame      |
| `float birdAngle` | float  | Vertical movement angle   |

### **4.2.3 Functions**

### **setCactusSize**

Generates random cactus size:

```cpp
void setCactusSize() {
    cactusType = rand() % 3;
    if (cactusType == 0) { rect.w = 25; rect.h = 35; }
    else if (cactusType == 1) { rect.w = 30; rect.h = 45; }
    else { rect.w = 35; rect.h = 55; }
    rect.y = 210 - (rect.h - 40);
}

```

**Explanation:**

- Randomizes cactus size.
- Adjusts Y position so base is always on the ground.

### **setBirdSize**

```cpp
void setBirdSize() {
    birdType = rand() % 2;
    if (birdType == 0) { rect.w = 30; rect.h = 25; }
    else { rect.w = 45; rect.h = 35; }
}

```

### **setBirdHeight**

Randomizes bird flying height:

```cpp
void setBirdHeight() {
    int type = rand() % 3;
    if (type == 0) rect.y = 165;
    else if (type == 1) rect.y = 180;
    else rect.y = 150;
    baseY = rect.y;
}

```

### **update()**

```cpp
void update(int speed, int score) {
    float actualSpeed = flying ? speed + 2 : speed;
    rect.x -= actualSpeed;

    if (rect.x < -60) {
        // reset and choose next obstacle type
    }

    if (flying) {
        wingAngle += wingSpeed;
        float s = (sin(wingAngle) + 1.0f) / 2.0f;
        frame = (s > 0.5f) ? 1 : 0;

        birdAngle += 0.07f;
        rect.y = baseY + (sin(birdAngle) * 18);
    }
}

```

**Explanation:**

- Obstacle moves left with game speed.
- Birds have up/down movement using sine wave.
- Wing flapping animation uses `sin()`.

## **4.3 Ground Class**

### **Purpose**

Creates a moving ground effect using two rectangles.

### **Key Idea**

When one ground moves off-screen, it repositions to the right.

## **4.4 Game Class**

### **Purpose**

Central game controller handling:

- Initialization
- Input handling
- Updating all game objects
- Rendering
- Score & high score
- Night mode
- Collision detection

# **5. Algorithm Design**

---

## **5.1 Game Loop (Pseudo Code)**

```
while game is running:
    process input
    update game objects
    render graphics
    delay for frame rate

```

## **5.2 Collision Detection**

To avoid unfair collisions, the hitboxes are reduced:

```cpp
SDL_Rect shrinkRect(SDL_Rect r, int padX, int padY)

```

Then:

```
if (SDL_HasIntersection(dinoHit, obsHit))
    gameOver = true

```

# **6. Physics & Mathematics**

---

### **6.1 Jump Physics**

The Dino jump uses simple gravity:

```
velocityY += gravity
positionY += velocityY

```

This simulates natural acceleration downward.

### **6.2 Bird Movement**

Birds move vertically using sine wave:

```
y = baseY + sin(angle) * amplitude
angle += speed

```

This produces smooth up/down motion.

# **7. Features and Enhancements**

---

## **7.1 Night Mode**

Night mode toggles every 10 points:

```
if score % 10 == 0:
    nightMode = !nightMode

```

The transition is done using fade effect:

```
nightAlpha += 3 or -3

```

## **7.2 Score & High Score**

Score increments when obstacles pass:

```
if obstacle.x < -50:
    score++

```

High score is saved in a text file:

```
highscore.txt

```

## **2D Rendering (Raster Graphics)**

The game uses **SDL2 rendering** which is based on raster graphics.

### **Key Points:**

- All objects (Dino, obstacles, ground) are drawn using **textures** and **rectangles**.
- Each frame is rendered by clearing the screen and drawing objects again.

### **Code Example:**

```cpp
SDL_RenderClear(renderer);
SDL_RenderCopy(renderer, currentTex,NULL, &dino.rect);
SDL_RenderPresent(renderer);

```

---

## **Textures and Sprite Rendering**

Textures are loaded from PNG images and rendered on the screen.

### **Code Example:**

```cpp
runTex[0] =IMG_LoadTexture(renderer,"Run__000.png");
SDL_RenderCopy(renderer, runTex[dino.frame],NULL, &dino.rect);

```

### **Concept:**

- **Sprite** = 2D image used for character animation.
- **Texture** = GPU-friendly image format for rendering.

---

## **Animation (Frame-based)**

Dino and birds are animated using frame switching.

### **Animation Logic:**

- Each object has multiple frames.
- Frame changes after a delay.

### **Code Example:**

```cpp
frameCounter++;
if (frameCounter >= frameDelay) {
    frame = (frame +1) %2;
    frameCounter =0;
}

```

### **Concept:**

- Frame-based animation is a key technique in 2D graphics.
- It creates illusion of movement using sequential images.

---

## **Transformations (Translation & Scaling)**

### **Translation**

Movement of objects across the screen.

```cpp
rect.x -= speed;
rect.y += velocityY;

```

### **Scaling**

Dino ducking changes height (scaling in Y-axis):

```cpp
rect.h = ducking ?25 :40;

```

---

## **Camera and Viewport Concept**

The game uses a **static camera** where the player stays fixed and obstacles move.

### **Concept:**

- Instead of moving the camera, objects move relative to the player.
- This is a common optimization in 2D games.

---

## **Collision Detection (Bounding Boxes)**

Collision is detected using **axis-aligned bounding boxes (AABB)**.

### **Code Example:**

```cpp
SDL_Rect dinoHit =shrinkRect(dino.rect,6,6);
SDL_Rect obsHit  =shrinkRect(obstacles[i].rect,4,4);

if (SDL_HasIntersection(&dinoHit, &obsHit)) {
    gameOver =true;
}

```

### **Concept:**

- AABB collision is fast and suitable for 2D games.
- Hitbox shrinking improves accuracy.

---

## **Alpha Blending (Transparency & Fade Effect)**

Night mode uses **alpha blending** to create smooth transitions.

### **Code Example:**

```cpp
SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
SDL_SetRenderDrawColor(renderer,0,0,0, nightAlpha);
SDL_RenderFillRect(renderer, &fadeRect);

```

### **Concept:**

- Alpha blending controls transparency.
- Used for fade-in/fade-out effects.

---

## **Trigonometric Movement (Sine Wave Motion)**

Bird flying uses sine wave for smooth up and down motion.

### **Code Example:**

```cpp
birdAngle +=0.07f;
rect.y = baseY + (sin(birdAngle) *18);

```

### **Concept:**

- Sine wave produces smooth periodic motion.
- Used in graphics for natural movement.

---

## **Frame Rate Control**

The game uses `SDL_Delay(16)` to limit FPS.

### **Code Example:**

```cpp
SDL_Delay(16);

```

### **Concept:**

- 16 ms delay ≈ 60 FPS.
- Frame rate control prevents CPU overload and ensures smooth gameplay.

🗂️ Database: Computer Graphics Concepts (Game Code)

| Concept             | Code Reference                         | Explanation                          | Graphics Topic        |
| ------------------- | -------------------------------------- | ------------------------------------ | --------------------- |
| 2D Rendering        | `SDL_RenderClear`, `SDL_RenderPresent` | Clears screen and displays frame     | Raster Rendering      |
| Texture Loading     | `IMG_LoadTexture`                      | Loads PNG image as texture           | Texture Mapping       |
| Sprite Animation    | `frameCounter`, `frameDelay`           | Switches frames to animate Dino      | Frame-based Animation |
| Translation         | `rect.x -= speed`                      | Moves obstacles left                 | Translation           |
| Scaling             | `rect.h = ducking ? 25 : 40`           | Dino height changes when ducking     | Scaling               |
| Camera Concept      | Static player + moving obstacles       | Player remains fixed, obstacles move | Camera/View           |
| Collision Detection | `SDL_HasIntersection`                  | Checks overlap between rectangles    | AABB Collision        |
| Hitbox Shrinking    | `shrinkRect()`                         | Reduces hitbox for fairness          | Collision Accuracy    |
| Alpha Blending      | `SDL_SetRenderDrawBlendMode`           | Enables transparency                 | Blending              |
| Fade Effect         | `SDL_RenderFillRect` with alpha        | Smooth night transition              | Transparency          |
| Sine Movement       | `sin(birdAngle)`                       | Bird moves up/down smoothly          | Trigonometric Motion  |
| Frame Rate          | `SDL_Delay(16)`                        | Keeps game at ~60 FPS                | Frame Rate Control    |
| Audio Playback      | `Mix_PlayChannel`, `Mix_PlayMusic`     | Plays sound & music                  | Sound Rendering       |
| Text Rendering      | `TTF_RenderText_Solid`                 | Creates text image                   | Text Rendering        |

🧩 Notion Database: SDL Function Explanations
| SDL Function | Used In Code | Explanation |
| --- | --- | --- |
| `SDL_Init()` | Game initialization | Initializes SDL subsystems |
| `SDL_CreateWindow()` | Window creation | Creates the game window |
| `SDL_CreateRenderer()` | Renderer creation | Creates rendering context |
| `SDL_RenderClear()` | Every frame | Clears the screen for new frame |
| `SDL_RenderCopy()` | Drawing objects | Draws textures to screen |
| `SDL_RenderPresent()` | Every frame | Displays the rendered frame |
| `SDL_PollEvent()` | Event loop | Checks for user input & window events |
| `SDL_Delay()` | Frame control | Delays loop for frame rate control |
| `SDL_SetRenderDrawColor()` | Background/ground | Sets draw color for rendering |
| `SDL_RenderFillRect()` | Ground & fade | Fills rectangle with color |
| `SDL_SetRenderDrawBlendMode()` | Night mode | Enables blending for transparency |
| `SDL_HasIntersection()` | Collision detection | Checks collision between rectangles |
| `SDL_DestroyTexture()` | Cleanup | Frees texture memory |
| `SDL_DestroyRenderer()` | Cleanup | Frees renderer |
| `SDL_DestroyWindow()` | Cleanup | Frees window memory |
| `SDL_Quit()` | Exit | Shuts down SDL subsystems |

## **7.3 Sound & Music**

Sound effects:

- Jump sound
- Crash sound
- Background music (looping)

# **8. Results**

The final game successfully replicates the Chrome Dino game with:

→ Smooth animations

→ Random obstacles

→ Bird flying animation

→ Night mode

→ Score & high score

→ Sound effects

→ Infinite ground scrolling

# **9. Conclusion**

This project demonstrates:

- Use of SDL2 for graphics and audio
- OOP design for game components
- Game physics and collision detection
- Dynamic difficulty (speed increase)
- File handling (high score)

The result is a complete, playable game that can be further improved with additional features.

# **10. Future Work**

Possible improvements:

1. **Add Menu & Pause Screen**
2. **Add Power-ups**
3. **Add more obstacle types**
4. **Add multiple backgrounds**
5. **Add different levels**
6. **Add mobile controls**
