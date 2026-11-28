#ifndef GUI_H
#define GUI_H

#include <raylib.h>
#include "game_state.h"

typedef struct {
    Rectangle rectangle;
    Color color;
    char *text;
    void (*do_job)(game_state*);
} gui_button;

Rectangle generate_rectangle(screen_size sc, float x_ratio, float y_ratio);
void draw_button(gui_button btn);
bool is_pointed_at(gui_button btn);

void grid_outline_render(game_state *gs, RenderTexture2D *grid_outline);

void b0_job(game_state *gs);
void b1_job(game_state *gs);
void b2_job(game_state *gs);

#endif
