#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <time.h>

#define WIDTH 400
#define HEIGHT 400
#define TITLE "Balls and their admirers"
#define BALL_COUNT 100
#define FPS 60
#define VEL_MAX 5
#define RADIUS_MAX 20
#define RADIUS_MIN 5

Color COLORS[] = {
    LIGHTGRAY, GRAY,   DARKGRAY, YELLOW,     GOLD,      ORANGE,  PINK,
    RED,       MAROON, GREEN,    LIME,       DARKGREEN, SKYBLUE, BLUE,
    DARKBLUE,  PURPLE, VIOLET,   DARKPURPLE, BEIGE,     BROWN,   DARKBROWN,
};

int count_colors = sizeof(COLORS) / sizeof(COLORS[0]);

// Definition of Ball
// Ball stores state and other properties
// my code
// Defindere typen *Ball* som en struct med givende værdier
typedef struct Ball {
  // alle int værdierned - koordinatorene *posx* *posy*,
  // hastigheden *velx* *vely* og størelsen *radius*
  int posx, posy, velx, vely, radius;
  Color color;          // farven af kuglen
  struct Ball *follows; // Andgiver den kugle som kuglen skal følge
} Ball;
// my code end

Ball balls[BALL_COUNT];

// Initializes a ball with random values
Ball *init_ball_random(Ball *p) {
  // Randomly initialize state and properties

  // my code

  // generare en tilfældig satrt postion op til (*WIDTH*;*HEIGHT*) ved hjælp
  // *rand()*
  p->posx = rand() % WIDTH;  // generare x koordinat
  p->posy = rand() % HEIGHT; // generare y koordinat

  // generare en tilfældig start hastighed mellem 0 og *VEL_MAX*
  p->velx = rand() % VEL_MAX + 1; // hastigheden i x retningen
  p->vely = rand() % VEL_MAX + 1; // hastigheden i y retningen

  // generere en tilfældig radius mellem RADIUS_MIN og RADIUS_MAX
  p->radius = (rand() % (RADIUS_MAX - RADIUS_MIN)) + RADIUS_MIN;

  // generare en tilfældig farve fra *COLORS*
  p->color = COLORS[rand() % count_colors];

  // my code end

  // Find a leading ball other than the initialized ball itself.
  // Ball *leader; // Represents the leading ball that this ball will follow
  // // YOUR CODE HERE
  // // definder en leder kugle ud fra *balls* araryet
  // *leader = balls[rand() % BALL_COUNT];

  // for bolden til at følge efter ingen ting
  // vi sætter den til at følge efter en anden bold senere
  p->follows = nullptr;

  return p;
}

// Initialize all `balls`
void init_balls_random() {
  // my code

  // seeder rand()
  srand(time(NULL));

  // for looppet skaber balls optil *BALL_COUNT*
  for (size_t i = 0; i < BALL_COUNT; i++) {
    // sætter en pointer til *balls[i]* så vi læt kan arbejde med bolden
    Ball *ball_ptr = &balls[i];

    // genere en bold og sætter den på *balls[i]*s blads
    *ball_ptr = *init_ball_random(ball_ptr);

    // her finder vi en bold der ikke er den bold vi arbejder med
    while (ball_ptr == &balls[i]) {
      ball_ptr = &balls[rand() % BALL_COUNT];
    }

    // vi sætter *Ball[i]* til at følge den ball vi fandt på linje 91
    balls[i].follows = ball_ptr;
  }
  // my code end
}

Ball *draw_ball(Ball *p) {
  DrawCircle(p->posx, p->posy, p->radius, p->color);
  return p;
}

// Updates the positions of balls according to their velocities
Ball *update_pos(Ball *p) {
  p->posx = (WIDTH + p->posx + p->velx) %
            WIDTH; // `WIDTH +` because C uses truncated division
  p->posy = (HEIGHT + p->posy + p->vely) % HEIGHT;
  return p;
}

// Updates the velocity of a ball so that it follows the leading ball
Ball *update_vel_for_following(Ball *p) {
  int errx = p->follows->posx - p->posx;
  int erry = p->follows->posy - p->posy;
  p->velx = errx > 0 ? 1 : -1;
  p->vely = erry > 0 ? 1 : -1;
  return p;
}

// Update all elements
void update_elements() {
  for (size_t i = 0; i < _Countof balls; ++i) {
    draw_ball(update_pos(update_vel_for_following(&balls[i])));
  }
}

int main() {
  InitWindow(WIDTH, HEIGHT, TITLE);
  SetTargetFPS(FPS);

  init_balls_random();

  while (!WindowShouldClose()) // Detect window close button or ESC key
  {
    BeginDrawing();
    update_elements();
    ClearBackground(RAYWHITE);
    EndDrawing();
  }
}