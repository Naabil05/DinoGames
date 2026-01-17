#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <bits/stdc++.h>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <cmath>

using namespace std;

const int WIDTH = 800;
const int HEIGHT = 300;

/* =================== DINO =================== */
class Dino {
public:
    SDL_Rect rect;
    bool jumping;
    bool ducking;
    float velocityY;

    int frame;
    int frameDelay;
    int frameCounter;

    Dino() {
        rect.x = 80;
        rect.y = 200;
        rect.w = 40;
        rect.h = 40;
        jumping = false;
        ducking = false;
        velocityY = 0;

        frame = 0;
        frameDelay = 8;
        frameCounter = 0;
    }

    void jump() {
        if (!jumping && !ducking) {
            jumping = true;
            velocityY = -20;   // ? higher jump
        }
    }

    void update() {
        if (jumping) {
            rect.y += velocityY;
            velocityY += 1.0f;   // ? slower gravity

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

    void duck(bool state) {
        ducking = state;
    }
};

/* =================== OBSTACLE =================== */
class Obstacle {
public:
    SDL_Rect rect;
    bool flying;

    int cactusType;
    int birdType;
    int baseY;
    float birdAngle;

    float wingAngle;
    float wingSpeed;
    int frame;

    Obstacle(int x, bool fly) {
        flying = fly;
        rect.x = x;
        cactusType = 0;
        birdType = 0;

        if (fly) {
            setBirdSize();
            rect.y = 170;
            baseY = rect.y;
        } else {
            setCactusSize();
        }

        wingAngle = 0;
        wingSpeed = 0.25f;  // faster wing flapping
        frame = 0;
        birdAngle = 0;
    }

    void setCactusSize() {
        cactusType = rand() % 3;

        if (cactusType == 0) {
            rect.w = 25;
            rect.h = 35;
        }
        else if (cactusType == 1) {
            rect.w = 30;
            rect.h = 45;
        }
        else {
            rect.w = 35;
            rect.h = 55;
        }

        rect.y = 210 - (rect.h - 40);
    }

    void setBirdSize() {
        birdType = rand() % 2; // 0 or 1

        if (birdType == 0) {
            rect.w = 30;
            rect.h = 25;
        } else {
            rect.w = 45;
            rect.h = 35;
        }
    }

    void setBirdHeight() {
        int type = rand() % 3;
        if (type == 0) rect.y = 165;
        else if (type == 1) rect.y = 180;
        else rect.y = 150;

        baseY = rect.y;
    }

    void update(int speed, int score) {
        float actualSpeed = flying ? speed + 2 : speed;
        rect.x -= actualSpeed;

        if (rect.x < -60) {
            int pattern = rand() % 3;

            if (pattern == 0) rect.x = WIDTH + 120 + rand() % 80;
            else if (pattern == 1) rect.x = WIDTH + 250 + rand() % 140;
            else rect.x = WIDTH + 180 + rand() % 100;

            if (score > 100)
                flying = rand() % 2;
            else
                flying = false;

            if (flying) {
                setBirdSize();
                setBirdHeight();
            } else {
                setCactusSize();
            }
        }

        if (flying) {
            wingAngle += wingSpeed;
            if (wingAngle > 2 * M_PI)
                wingAngle -= 2 * M_PI;

            float s = (sin(wingAngle) + 1.0f) / 2.0f;
            frame = (s > 0.5f) ? 1 : 0;

            birdAngle += 0.07f; // faster up/down movement
            if (birdAngle > 2 * M_PI)
                birdAngle -= 2 * M_PI;

            rect.y = baseY + (sin(birdAngle) * 18);
        }
    }

    void reset() {
        rect.x = WIDTH + 200 + rand() % 300;
        if (!flying) setCactusSize();
    }
};

/* =================== GROUND =================== */
class Ground {
public:
    SDL_Rect g1, g2;

    Ground() {
        g1.x = 0; g1.y = 240; g1.w = WIDTH; g1.h = 10;
        g2.x = WIDTH; g2.y = 240; g2.w = WIDTH; g2.h = 10;
    }

    void update(int speed) {
        g1.x -= speed;
        g2.x -= speed;

        if (g1.x + WIDTH <= 0) g1.x = g2.x + WIDTH;
        if (g2.x + WIDTH <= 0) g2.x = g1.x + WIDTH;
    }

    void render(SDL_Renderer* r) {
        SDL_SetRenderDrawColor(r, 100, 100, 100, 255);
        SDL_RenderFillRect(r, &g1);
        SDL_RenderFillRect(r, &g2);
    }
};

/* =================== GAME =================== */
class Game {
public:
    SDL_Window* window;
    SDL_Renderer* renderer;

    SDL_Texture* runTex[2];
    SDL_Texture* duckTex[2];
    SDL_Texture* jumpTex;
    SDL_Texture* cactusTex;
    SDL_Texture* birdTex[2];

    TTF_Font* font;

    Mix_Chunk* jumpSound;
    Mix_Chunk* crashSound;
    Mix_Music* bgMusic;

    Dino dino;
    Ground ground;
    vector<Obstacle> obstacles;

    bool gameOver;
    bool nightMode;
    int score;
    int speed;
    int lastNightScore;

    int nightAlpha;
    bool fading;

    int highScore;

    Game() {
        gameOver = false;
        nightMode = false;
        score = 0;
        speed = 6;
        lastNightScore = 0;

        nightAlpha = 0;
        fading = false;

        highScore = 0;
    }

    void reset() {
        dino = Dino();
        obstacles.clear();

        obstacles.push_back(Obstacle(WIDTH + 150, false));
        obstacles.push_back(Obstacle(WIDTH + 350, true));
        obstacles.push_back(Obstacle(WIDTH + 600, false));

        gameOver = false;
        nightMode = false;
        score = 0;
        speed = 6;
        lastNightScore = 0;

        Mix_PlayMusic(bgMusic, -1);
    }

    void loadHighScore() {
        highScore = 0;
        FILE* f = fopen("highscore.txt", "r");
        if (f) {
            fscanf(f, "%d", &highScore);
            fclose(f);
        }
    }

    void saveHighScore() {
        if (score > highScore) {
            FILE* f = fopen("highscore.txt", "w");
            if (f) {
                fprintf(f, "%d", score);
                fclose(f);
            }
        }
    }

    SDL_Rect shrinkRect(SDL_Rect r, int padX, int padY) {
        SDL_Rect s;
        s.x = r.x + padX;
        s.y = r.y + padY;
        s.w = r.w - padX * 2;
        s.h = r.h - padY * 2;
        return s;
    }

    void init() {
        SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
        IMG_Init(IMG_INIT_PNG);
        TTF_Init();
        Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);

        window = SDL_CreateWindow(
            "Chrome Dino OOP (Dev-C++ Fixed)",
            SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
            WIDTH, HEIGHT, SDL_WINDOW_SHOWN
        );

        renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

        runTex[0] = IMG_LoadTexture(renderer, "Run__000.png");
        runTex[1] = IMG_LoadTexture(renderer, "Run__004.png");
        duckTex[0] = IMG_LoadTexture(renderer, "Slide__002.png");
        duckTex[1] = IMG_LoadTexture(renderer, "Slide__003.png");
        jumpTex = IMG_LoadTexture(renderer, "Jump__006.png");

        cactusTex = IMG_LoadTexture(renderer, "cactus.png");

        birdTex[0] = IMG_LoadTexture(renderer, "Bird_Capa-1.png");
        birdTex[1] = IMG_LoadTexture(renderer, "Bird_Capa-3.png");

        font = TTF_OpenFont("arialbd.ttf", 20);

        jumpSound = Mix_LoadWAV("jump.wav");
        crashSound = Mix_LoadWAV("crash.wav");
        bgMusic = Mix_LoadMUS("Background_Music.ogg");

        obstacles.push_back(Obstacle(WIDTH + 150, false));
        obstacles.push_back(Obstacle(WIDTH + 350, true));
        obstacles.push_back(Obstacle(WIDTH + 600, false));

        loadHighScore();
        Mix_PlayMusic(bgMusic, -1);
    }

    void input(SDL_Event &e) {
        if (e.type == SDL_KEYDOWN) {
            if (e.key.keysym.sym == SDLK_SPACE && !gameOver) {
                dino.jump();
                Mix_PlayChannel(-1, jumpSound, 0);
            }

            if (e.key.keysym.sym == SDLK_DOWN)
                dino.duck(true);

            if (e.key.keysym.sym == SDLK_r && gameOver)
                reset();
        }

        if (e.type == SDL_KEYUP) {
            if (e.key.keysym.sym == SDLK_DOWN)
                dino.duck(false);
        }
    }

    void update() {
        if (gameOver) return;

        dino.update();
        ground.update(speed);

        for (int i = 0; i < obstacles.size(); i++) {
            obstacles[i].update(speed, score);

            if (obstacles[i].rect.x < -50) {
                obstacles[i].reset();
                score++;
            }

            SDL_Rect dinoHit = shrinkRect(dino.rect, 6, 6);
            SDL_Rect obsHit  = shrinkRect(obstacles[i].rect, 4, 4);

            if (SDL_HasIntersection(&dinoHit, &obsHit)) {
                Mix_PlayChannel(-1, crashSound, 0);
                Mix_HaltMusic();
                saveHighScore();
                gameOver = true;
            }
        }

        speed = 6 + (score / 80);
        if (speed > 14) speed = 14;

        if (score % 10 == 0 && score != 0 && score != lastNightScore) {
            fading = true;
            nightMode = !nightMode;
            lastNightScore = score;
        }
    }

    void render() {
        if (nightMode)
            SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        else
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

        SDL_RenderClear(renderer);

        if (fading) {
            if (nightMode && nightAlpha < 150)
                nightAlpha += 3;
            else if (!nightMode && nightAlpha > 0)
                nightAlpha -= 3;
            else
                fading = false;
        }

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, nightAlpha);
        SDL_Rect fadeRect = {0, 0, WIDTH, HEIGHT};
        SDL_RenderFillRect(renderer, &fadeRect);

        ground.render(renderer);

        SDL_Texture* currentTex;

        if (dino.jumping)
            currentTex = jumpTex;
        else if (dino.ducking)
            currentTex = duckTex[dino.frame];
        else
            currentTex = runTex[dino.frame];

        SDL_RenderCopy(renderer, currentTex, NULL, &dino.rect);

        for (int i = 0; i < obstacles.size(); i++) {
            if (obstacles[i].flying)
                SDL_RenderCopy(renderer, birdTex[obstacles[i].frame], NULL, &obstacles[i].rect);
            else
                SDL_RenderCopy(renderer, cactusTex, NULL, &obstacles[i].rect);
        }

        stringstream ss;
        ss << "Score: " << score;

        SDL_Color color;
        if (nightMode) { color.r = 255; color.g = 255; color.b = 255; }
        else { color.r = 0; color.g = 0; color.b = 0; }

        SDL_Surface* s = TTF_RenderText_Solid(font, ss.str().c_str(), color);
        SDL_Texture* t = SDL_CreateTextureFromSurface(renderer, s);
        SDL_Rect r = {10, 10, s->w, s->h};
        SDL_RenderCopy(renderer, t, NULL, &r);
        SDL_FreeSurface(s);
        SDL_DestroyTexture(t);

        stringstream hs;
        hs << "Highest: " << highScore;

        SDL_Surface* hsSurf = TTF_RenderText_Solid(font, hs.str().c_str(), color);
        SDL_Texture* hsTex = SDL_CreateTextureFromSurface(renderer, hsSurf);
        SDL_Rect hsRect = {650, 10, hsSurf->w, hsSurf->h};
        SDL_RenderCopy(renderer, hsTex, NULL, &hsRect);
        SDL_FreeSurface(hsSurf);
        SDL_DestroyTexture(hsTex);

        if (gameOver) {
            SDL_Color red = {200, 0, 0};
            SDL_Surface* os =
                TTF_RenderText_Solid(font, "GAME OVER - Press R", red);
            SDL_Texture* ot =
                SDL_CreateTextureFromSurface(renderer, os);
            SDL_Rect orc = {220, 120, os->w, os->h};
            SDL_RenderCopy(renderer, ot, NULL, &orc);
            SDL_FreeSurface(os);
            SDL_DestroyTexture(ot);
        }

        SDL_RenderPresent(renderer);
    }
};

/* =================== MAIN =================== */
int main(int argc, char* argv[]) {
    Game game;
    game.init();

    SDL_Event e;
    bool quit = false;

    while (!quit) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT)
                quit = true;
            game.input(e);
        }

        game.update();
        game.render();
        SDL_Delay(16);
    }

    return 0;
}

