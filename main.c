#include <stdio.h>
#include <math.h>
#include <SDL2/SDL.h>

#define RAYS_COUNT 1000
#define SCREEN_WIDTH 1200
#define SCREEN_HEIGHT 700
#define COLOR_WHITE 0xffffffff
#define COLOR_BLACK 0x00000000
#define COLOR_RAY 0xffd43b
#define RAY_THICKNESS 1

struct Circle {
    double x, y, radius;
};

struct Ray {
    double x_start, y_start, angle;
};

void fillCircle(SDL_Surface* surface, struct Circle circle, Uint32 color) {
    double radius_squared = pow(circle.radius, 2);
    for (double x = circle.x - circle.radius; x <= circle.x+circle.radius; x++){
        for (double y = circle.y - circle.radius; y <= circle.y+circle.radius; y++){
            double distance_squared = pow(x - circle.x, 2) + pow(y - circle.y, 2);
            if (distance_squared < radius_squared) {
                SDL_Rect pixel = (SDL_Rect){x, y, 1, 1};
                SDL_FillRect(surface, &pixel, color);
            }
        }
    }
}

void generate_rays(struct Circle circle, struct Ray rays[RAYS_COUNT]){
    for (int i = 0; i < RAYS_COUNT; i++){
        double angle = ((double) i / RAYS_COUNT) * 2 * M_PI; // Angle in radians
        struct Ray ray = {circle.x, circle.y, angle};
        rays[i] = ray;
        // printf("Ray %d: Start(%f, %f), Angle: %f radians\n", i, ray.x_start, ray.y_start, ray.angle);
    }
}

void fillRays(SDL_Surface* surface, struct Ray rays[RAYS_COUNT], Uint32 color, struct Circle object) {
    double radius_squared = pow(object.radius, 2);
    for (int i = 0; i < RAYS_COUNT; i++){
        struct Ray ray = rays[i];
        int object_hit = 0;
        int end_of_screen = 0;

        double step = 1;
        double x_draw = ray.x_start;
        double y_draw = ray.y_start;
        while (!end_of_screen && !object_hit){
            x_draw += step*cos(ray.angle);
            y_draw += step*sin(ray.angle);
            
            SDL_Rect ray_point = (SDL_Rect){x_draw, y_draw, RAY_THICKNESS, RAY_THICKNESS};
            SDL_FillRect(surface, &ray_point, color);

            if (x_draw < 0 || x_draw > SCREEN_WIDTH)
                end_of_screen = 1;
            if (y_draw < 0 || y_draw >= SCREEN_HEIGHT)
                end_of_screen = 1;

            // Check if the ray hits the object
            double distance_squared = pow(x_draw - object.x, 2) + pow(y_draw - object.y, 2);
            if (distance_squared < radius_squared) {
                break;
            }
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow("Ray Tracing in C", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Surface* surface = SDL_GetWindowSurface(window);

    // SDL_Rect rect = (SDL_Rect){200,200,200,200};
    // SDL_FillRect(surface, &rect, COLOR_WHITE);

    SDL_Rect clear_screen = (SDL_Rect){0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    struct Circle circle = {200, 200, 40};
    struct Circle circle2 = {600, 300, 150};

    struct Ray rays[RAYS_COUNT];
    generate_rays(circle, rays);

    // Main loop
    int speed_y = 1;
    int running = 1;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            // quit event
            if (event.type == SDL_QUIT) {
                running = 0;
            }
            
            //move circle event
            if (event.type == SDL_MOUSEMOTION && event.motion.state != 0){
                circle.x = event.motion.x;
                circle.y = event.motion.y;
                generate_rays(circle, rays);
            }
        }
        SDL_FillRect(surface, &clear_screen, COLOR_BLACK); // Clear the surface
        
        fillRays(surface, rays, COLOR_RAY, circle2);
        
        fillCircle(surface, circle, COLOR_WHITE);
        fillCircle(surface, circle2, COLOR_WHITE);

        circle2.y += speed_y;
        if (circle2.y + circle2.radius >= SCREEN_HEIGHT || circle2.y - circle2.radius <= 0) {
            speed_y = -speed_y; // Reverse direction on collision with top or bottom
        }
        SDL_UpdateWindowSurface(window);
    }
    
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}