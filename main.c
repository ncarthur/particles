// https://www.inf.usi.ch/carzaniga/edu/sysprog17s/exercises.html
#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <raymath.h>
#include <stdint.h>

#define TARGET_FPS 200

#define WIDTH  800
#define HEIGHT 600

#define DEFAULT_NUM_PARTICLES 3
#define PTCL_COLOR (Color){ 0, 255, 58, 255 }
#define DEFAULT_PTCL_RADIUS 5
#define DEFAULT_SHADING_FAC 0.2

typedef struct {
    Color   col;
    float   rad;
    Vector2 pos;
    Vector2 vel;
} Particle;

int main(int argc, char **argv)
{
    if (argc < 6) {
        fprintf(stdout, "Usage:   %s <num_particles> <force_x> <force_y> <shading_factor> <particle_radius>\n", argv[0]);
        fprintf(stdout, "Example: %s 3 0 20 0.1 5\n", argv[0]);
        return 1;
    }

    int   num_particles  = (int)strtol(argv[1], NULL, 10);
    float force_x        = strtof(argv[2], NULL);
    float force_y        = strtof(argv[3], NULL);
    float shading_factor = strtof(argv[4], NULL);
    int   particle_rad   = (int)strtol(argv[5], NULL, 10);

    num_particles  = num_particles < 0 ? DEFAULT_NUM_PARTICLES : num_particles;
    particle_rad   = particle_rad < 0 ? DEFAULT_PTCL_RADIUS : particle_rad;
    shading_factor = shading_factor < 0.0 ? DEFAULT_SHADING_FAC : shading_factor;

    SetTargetFPS(TARGET_FPS);

    InitWindow(WIDTH, HEIGHT, "particles");

    float delta = GetFrameTime();

    Particle ps[num_particles];
    for (int i = 0; i < num_particles; ++i) {
        Particle *p = &ps[i];
        p->col = PTCL_COLOR;
        p->rad = particle_rad;
        p->pos = (Vector2) {
            .x = GetRandomValue(0, WIDTH),
            .y = GetRandomValue(0, HEIGHT),
        };
        p->vel = (Vector2) {
            .x = GetRandomValue(-200, 200),
            .y = GetRandomValue(-200, 200),
        };
    }

    while(!WindowShouldClose()) {

        delta = GetFrameTime();

        for (int i = 0; i < num_particles; ++i) {
            Particle *p = &ps[i];

            p->pos.x = p->vel.x * delta + p->pos.x;
            p->pos.y = p->vel.y * delta + p->pos.y;

            if ((p->pos.x + p->rad) >= WIDTH) {
                p->pos.x = WIDTH - p->rad;
                p->vel.x = -p->vel.x;
            } else if ((p->pos.x - p->rad) <= 0) {
                p->pos.x = p->rad;
                p->vel.x = -p->vel.x;
            }

            if ((p->pos.y + p->rad) >= HEIGHT) {
                p->pos.y = HEIGHT - p->rad;
                p->vel.y = -p->vel.y;
            } else if((p->pos.y - p->rad) <= 0) {
                p->pos.y = p->rad;
                p->vel.y = -p->vel.y;
            }

            p->vel.x = force_x + p->vel.x;
            p->vel.y = force_y + p->vel.y;
        }

        //////////////////////////////////////////////////

        BeginDrawing();
            DrawRectangle(0, 0, WIDTH, HEIGHT, (Color){ 0, 0, 0, (uint8_t)(shading_factor*255) });
            for (int i = 0; i < num_particles; ++i) {
                Particle p = ps[i];
                DrawCircleV(p.pos, p.rad, p.col);
            }
        EndDrawing();

        //////////////////////////////////////////////////

        if (IsKeyPressed(KEY_S)) {
            TakeScreenshot("particles.png");
        }
    }

    CloseWindow();

    return 0;
}
