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
#include <stdbool.h>

#include "raylib.h"
#include "raymath.h"

// dimensions of the window
#define WIDTH 1280
#define HEIGHT 720

// amount of boids
#define BOIDS_AMOUNT 100

// how far a singular boid can 'see'
#define RADIUS 200

// arbitrary boid size and speed
#define BOID_SIZE 10.0f
#define MAX_SPEED 4.0f

// imagined boundary margin around the window, which the boids steer away from
#define BOUNDARY_MARGIN 100.0f
#define BOUNDARY_FORCE 0.4f

typedef struct {
	Vector2 pos;
	Vector2 vel;
	bool isPredator;
} Boid;

typedef struct {
	Vector2 pos;
	float radius;
} Obstacle;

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

	// apply random initial positions and velocities to boids
	for (int i = 0; i < BOIDS_AMOUNT; i++) {
		boids[i].pos = randomPos();
		boids[i].vel = randomVel(-MAX_SPEED, MAX_SPEED);
		boids[i].isPredator = (i < 3);
	}

	Obstacle obstacles[10];
	int obstacleCount = 3;
	obstacles[0] = (Obstacle){{400, 300}, 20};
	obstacles[1] = (Obstacle){{800, 200}, 25};
	obstacles[2] = (Obstacle){{600, 500}, 15};

	SetTargetFPS(60);

	while(!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(DARKGRAY);

		DrawRectangleLines(BOUNDARY_MARGIN / 2, BOUNDARY_MARGIN / 2, WIDTH - BOUNDARY_MARGIN, HEIGHT - BOUNDARY_MARGIN, GRAY);
		
		for (int i = 0; i < BOIDS_AMOUNT; i++) {
			// define a boid
			float angle = atan2f(boids[i].vel.y, boids[i].vel.x);
			float size = BOID_SIZE;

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

			Vector2 separation = {0, 0};
			Vector2 alignment = {0, 0};
			Vector2 cohesion = {0, 0};
			int neighborCount = 0;

			// if there are other boids in the detection radius of a boid, apply boid rules
			for (int j = 0; j < BOIDS_AMOUNT; j++) {
				if (i != j) {
					if (boids[j].isPredator && Vector2Distance(boids[i].pos, boids[j].pos) < RADIUS) {
						Vector2 fleeForce = Vector2Subtract(boids[i].pos, boids[j].pos);
						fleeForce = Vector2Scale(Vector2Normalize(fleeForce), 0.25f);
						boids[i].vel = Vector2Add(boids[i].vel, fleeForce);

					} else if (!boids[j].isPredator) {
						// distance between boid and its neighbor(s) in its radius
						float distance = Vector2Distance(boids[i].pos, boids[j].pos);

						if (Vector2Distance(boids[i].pos, boids[j].pos) < RADIUS) {
							neighborCount++;

							Vector2 diff = Vector2Subtract(boids[i].pos, boids[j].pos);
							diff = Vector2Normalize(diff);
							diff = Vector2Scale(diff, 1.0f / distance);

							// define separation, alignment and cohesion
							separation = Vector2Add(separation, diff);
							alignment = Vector2Add(alignment, boids[j].vel);
							cohesion = Vector2Add(cohesion, boids[j].pos);
						}
					}
				}
			}

			// obstacle avoidance
			for (int k = 0; k < obstacleCount; k++) {
			    float dist = Vector2Distance(boids[i].pos, obstacles[k].pos);

			    // lighter avoidance when farther away
			    if (dist < obstacles[k].radius + 200) {
			    	Vector2 avoidForce = Vector2Subtract(boids[i].pos, obstacles[k].pos);

			        if (Vector2Length(avoidForce) > 0) {
			            avoidForce = Vector2Scale(Vector2Normalize(avoidForce), 0.05f);
			            boids[i].vel = Vector2Add(boids[i].vel, avoidForce);
			        }
			    }

			    // stronger avoidance up close
			   	if (dist < obstacles[k].radius + 100) {
			        Vector2 avoidForce = Vector2Subtract(boids[i].pos, obstacles[k].pos);

			        if (Vector2Length(avoidForce) > 0) {
			            avoidForce = Vector2Scale(Vector2Normalize(avoidForce), 0.30f);
			            boids[i].vel = Vector2Add(boids[i].vel, avoidForce);
			        }
			    }
			}

			if (neighborCount > 0) {
				// apply separation
				separation = Vector2Scale(separation, 0.15f);
				boids[i].vel = Vector2Add(boids[i].vel, separation);

				// apply alignment
				alignment = Vector2Scale(alignment, 1.0f / neighborCount);
				alignment = Vector2Scale(Vector2Normalize(alignment), 0.05f);
				boids[i].vel = Vector2Add(boids[i].vel, alignment);

				// apply cohesion
				cohesion = Vector2Scale(cohesion, 1.0f / neighborCount);
				cohesion = Vector2Subtract(cohesion, boids[i].pos);
				cohesion = Vector2Scale(Vector2Normalize(cohesion), 0.02f);
				boids[i].vel = Vector2Add(boids[i].vel, cohesion);
			}

			// limit speed of boids
			float speed = Vector2Length(boids[i].vel);
			if (speed > MAX_SPEED) {
				boids[i].vel = Vector2Scale(Vector2Normalize(boids[i].vel), MAX_SPEED);
			}

			Color boidColor = boids[i].isPredator ? RED : BLUE;
			DrawTriangle(ttip, tright, tleft, boidColor);

			// add window bounds force
			Vector2 boundaryForce = {0, 0};

			if (boids[i].pos.x < BOUNDARY_MARGIN) {
				boundaryForce.x += BOUNDARY_FORCE;
			}
			if (boids[i].pos.x > WIDTH - BOUNDARY_MARGIN) {
				boundaryForce.x -= BOUNDARY_FORCE;
			}
			if (boids[i].pos.y < BOUNDARY_MARGIN) {
				boundaryForce.y += BOUNDARY_FORCE;
			}
			if (boids[i].pos.y > HEIGHT - BOUNDARY_MARGIN) {
				boundaryForce.y -= BOUNDARY_FORCE;
			}

			boids[i].vel = Vector2Add(boids[i].vel, boundaryForce);

			boids[i].pos.x += boids[i].vel.x;
			boids[i].pos.y += boids[i].vel.y;

			for (int k = 0; k < obstacleCount; k++) {
			    DrawCircle(obstacles[k].pos.x, obstacles[k].pos.y, obstacles[k].radius, RED);
			}
		}

		EndDrawing();
	}

	CloseWindow();

	return 0;
}