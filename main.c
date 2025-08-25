/*
A simple program to simulate Boids. With Boids, we're simulating entities that you could
think of as birds, for example. Boids is an example of emergent behavior, and 
the emergent behavior in this case arises from three main rules: 
1. Separation: steer to avoid crowding local flockmates
2. Alignment: steer towards the average heading of local flockmates
3. Cohesion: steer to move towards the average position (center of mass) of 
local flockmates

https://en.wikipedia.org/wiki/Boids
*/

#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "raylib.h"
#include "raymath.h"

#define WIDTH 1280
#define HEIGHT 720
#define BOIDS_AMOUNT 50
#define RADIUS 60

typedef struct {
	Vector2 pos;
	Vector2 vel;
} Boid;

Vector2 randomPos() {
	Vector2 randomVector;
	randomVector.x = WIDTH * ((float)rand() / RAND_MAX);
	randomVector.y = HEIGHT * ((float)rand() / RAND_MAX);

	return randomVector;
}

Vector2 randomVel(double min, double max) {
	Vector2 randomVector;
	randomVector.x = min + (max - min) * ((float)rand() / RAND_MAX);
	randomVector.y = min + (max - min) * ((float)rand() / RAND_MAX);

	return randomVector;
}

int main() {
	srand(time(NULL));

	InitWindow(WIDTH, HEIGHT, "Boids Simulation");

	Boid boids[BOIDS_AMOUNT];

	for (int i = 0; i < BOIDS_AMOUNT; i++) {
		boids[i].pos = randomPos();
		boids[i].vel = randomVel(-5.0, 5.0);
	}

	SetTargetFPS(60);

	while(!WindowShouldClose()) {

		BeginDrawing();
		ClearBackground(DARKGRAY);
		
		for (int i = 0; i < BOIDS_AMOUNT; i++) {
			float angle = atan2f(boids[i].vel.y, boids[i].vel.x);
			float size = 9.0f;

			Vector2 ttip = {
				boids[i].pos.x + cosf(angle) * size,
				boids[i].pos.y + sinf(angle) * size
			};
			Vector2 tleft =  {
				boids[i].pos.x + cosf(angle + 2.1f) * size * 0.5f,
				boids[i].pos.y + sinf(angle + 2.1f) * size * 0.5f
			};
			Vector2 tright =  {
				boids[i].pos.x + cosf(angle - 2.1f) * size * 0.5f,
				boids[i].pos.y + sinf(angle - 2.1f) * size * 0.5f
			};

			/*
			pitää löytää tapa kattoa, onko boidin säteen sisällä muita boideja. 
			*/

			for (int j = 0; j < BOIDS_AMOUNT; j++) {
				if (i != j) {
					if (Vector2Distance(boids[i].pos, boids[j].pos) < RADIUS) {
						DrawCircle(boids[i].pos.x, boids[i].pos.y, RADIUS, GRAY);
					}
				}
			}

			DrawTriangle(ttip, tright, tleft, BLUE);

			DrawCircleLines(boids[i].pos.x, boids[i].pos.y, RADIUS, RED);

			boids[i].pos.x += boids[i].vel.x;
			boids[i].pos.y += boids[i].vel.y;

			// crude window bounds check
			if (boids[i].pos.x > WIDTH) {boids[i].pos.x = 0;}
			if (boids[i].pos.x < 0) {boids[i].pos.x = WIDTH;}
			if (boids[i].pos.y > HEIGHT) {boids[i].pos.y = 0;}
			if (boids[i].pos.y < 0) {boids[i].pos.y = HEIGHT;}
		}

		EndDrawing();
	}


	CloseWindow();

	return 0;
}