#include <linux/joystick.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

#define GAMEPAD_X 0
#define GAMEPAD_A 1
#define GAMEPAD_B 2
#define GAMEPAD_Y 3
#define GAMEPAD_L 4
#define GAMEPAD_R 5
#define GAMEPAD_UP 6
#define GAMEPAD_LEFT 7
#define GAMEPAD_DOWN 8
#define GAMEPAD_RIGHT 9

int main() {
    int fd = open("/dev/input/js0", O_RDONLY);
    if (fd < 0) {
        perror("Opening fd");
        return 1;
    }
    struct js_event e;

    while (read(fd, &e, sizeof(e)) > 0) {
        if (e.type == 1 && e.value) {
            if (e.number == GAMEPAD_X) {
                printf("X");
            }
            else if (e.number == GAMEPAD_Y) {
                printf("Y");
            }
            else if (e.number == GAMEPAD_A) {
                printf("A");
            }
            else if (e.number == GAMEPAD_B) {
                printf("B");
            }
            else if (e.number == GAMEPAD_L) {
                printf("L");
            }
            else if (e.number == GAMEPAD_R) {
                printf("R");
            }
        }
        if (e.type == 2) {
            if (e.number == 0 && e.value > 0) {
                printf(">");
            }
            else if (e.number == 0 && e.value < 0) {
                printf("<");
            }
            else if (e.number == 1 && e.value < 0) {
                printf("^");
            }
            else if (e.number == 1 && e.value > 0) {
                printf("v");
            }
        }
        fflush(stdout);
    }
    return 0;
}
