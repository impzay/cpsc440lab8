#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

const int SCREEN_W = 900;
const int SCREEN_H = 800;
const int FPS = 60;
const int SPEED = 5;
const float PI = 3.14159f;
const float ANGLE_STEP = 0.1f;

const float ANGLE_RIGHT = 0.0f;
const float ANGLE_DOWN = PI / 2.0f;
const float ANGLE_LEFT = PI;
const float ANGLE_UP = -PI / 2.0f;

float dirAngle(int dir) {
    if (dir == 1) return ANGLE_UP;
    if (dir == 2) return ANGLE_DOWN;
    if (dir == 3) return ANGLE_LEFT;
    return ANGLE_RIGHT; // dir == 4
}

int main() {
    al_init();
    al_init_image_addon();
    al_init_font_addon();
    al_init_ttf_addon();
    al_init_primitives_addon();
    al_install_keyboard();
    al_install_mouse();

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / FPS);
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    ALLEGRO_DISPLAY* disp = al_create_display(SCREEN_W, SCREEN_H);

    ALLEGRO_BITMAP* fish = al_load_bitmap("fish2.png");
    ALLEGRO_BITMAP* background = al_load_bitmap("background.png");
    if (!fish || !background) {
        return -1;
    }

    int bw = al_get_bitmap_width(fish);
    int bh = al_get_bitmap_height(fish);

    al_register_event_source(queue, al_get_display_event_source(disp));
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_mouse_event_source());

    bool running = true;
    bool redraw = false;
    bool isMoving = true;
    bool isTurning = false;

    int fishdir = 4;  // 1=up, 2=down, 3=left, 4=right
    int pendingDir = 4;
    int fishX = SCREEN_W / 2;
    int fishY = SCREEN_H / 2;

    float angle = ANGLE_RIGHT;
    float turnStartAngle = 0.0f;
    float turnProgress = 0.0f;

    al_start_timer(timer);

    while (running) {
        ALLEGRO_EVENT ev;
        al_wait_for_event(queue, &ev);

        if (ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        }

        if (ev.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (ev.keyboard.keycode == ALLEGRO_KEY_SPACE) {
                isMoving = !isMoving;
            }
            else if (!isTurning) {
                if (ev.keyboard.keycode == ALLEGRO_KEY_UP) {
                    fishdir = 1;
                }
                else if (ev.keyboard.keycode == ALLEGRO_KEY_DOWN) {
                    fishdir = 2;
                }
                else if (ev.keyboard.keycode == ALLEGRO_KEY_LEFT) {
                    fishdir = 3;
                }
                else if (ev.keyboard.keycode == ALLEGRO_KEY_RIGHT) {
                    fishdir = 4;
                }
                angle = dirAngle(fishdir);
            }
        }

        if (ev.type == ALLEGRO_EVENT_TIMER) {
            if (isTurning) {
                turnProgress += ANGLE_STEP;
                angle = turnStartAngle + turnProgress;

                if (turnProgress >= PI) {
                    fishdir = pendingDir;
                    angle = dirAngle(fishdir);
                    isTurning = false;
                    turnProgress = 0.0f;
                }
            }
            else if (isMoving) {
                if (fishdir == 1) {
                    fishY -= SPEED;
                }
                else if (fishdir == 2) {
                    fishY += SPEED;
                }
                else if (fishdir == 3) {
                    fishX -= SPEED;
                }
                else if (fishdir == 4) {
                    fishX += SPEED;
                }

                if (fishY <= 0) {
                    isTurning = true;
                    pendingDir = 2;
                    turnStartAngle = angle;
                    turnProgress = 0.0f;
                }
                else if (fishY + bh >= SCREEN_H) {
                    isTurning = true;
                    pendingDir = 1;
                    turnStartAngle = angle;
                    turnProgress = 0.0f;
                }
                else if (fishX <= 0) {
                    isTurning = true;
                    pendingDir = 4;
                    turnStartAngle = angle;
                    turnProgress = 0.0f;
                }
                else if (fishX + bw >= SCREEN_W) {
                    isTurning = true;
                    pendingDir = 3;
                    turnStartAngle = angle;
                    turnProgress = 0.0f;
                }
            }
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            redraw = false;
            al_draw_bitmap(background, 0, 0, 0);
            al_draw_rotated_bitmap(fish, bw / 2, bh / 2, fishX + bw / 2, fishY + bh / 2, angle, 0);
            al_flip_display();
        }
    }

    al_destroy_bitmap(fish);
    al_destroy_bitmap(background);
    al_destroy_display(disp);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);

    return 0;
}