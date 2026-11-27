#include "gui.h"

Rectangle generate_rectangle(screen_size sc, float x_ratio, float y_ratio) {
    return (Rectangle){
        (float)sc.width / x_ratio,
        (float)sc.height / y_ratio,
        (float)sc.width / 2,
        (float)sc.height / 10
    };
}

void draw_button(gui_button btn) {
    DrawRectangleRec(btn.rectangle, btn.color);
    int font_size = 40;
    int text_width = MeasureText(btn.text, font_size);
    DrawText(btn.text,
         (int)btn.rectangle.x + ((int)btn.rectangle.width - text_width) / 2,
         (int)btn.rectangle.y + ((int)btn.rectangle.height - font_size) / 2,
         font_size,
         BLACK);
}

bool is_pointed_at(gui_button btn) {
    int mouse_x = GetMouseX();
    int mouse_y = GetMouseY();
    if (mouse_x > (int)btn.rectangle.x &&
        mouse_x < (int)btn.rectangle.x + (int)btn.rectangle.width &&
        mouse_y > (int)btn.rectangle.y &&
        mouse_y < (int)btn.rectangle.y + (int)btn.rectangle.height
        ) {
        return true;
    }
    return false;
}

void b1_job(game_state *gs, options *opt) {
    opt->time_per_move = 0.1f;
    gs->snake_timer.y = opt->time_per_move;
}

void b2_job(options *opt, screen_size *sc) {
    opt->grid_width++;
    opt->grid_height++;
    sc->width += opt->cell_size;
    sc->height += opt->cell_size;
    SetWindowSize(sc->width, sc->height);
}