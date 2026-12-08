#include <stdio.h>
#include "drawing.h"


static int commands_sent = 0;
static int failures = 0;

int PrintBuffer(char *buffer)
{
    commands_sent++;
    printf("COMMAND %02d: %s", commands_sent, buffer);
    return 0;
}

int WaitForReply(void)
{
    return 0;
}

int main(void)
{
    StrokePoint test_points[] = {
        {0.0, 0.0, 0},
        {16.0, 0.0, 1},
        {16.0, 16.0, 1},
        {0.0, 16.0, 1},
        {0.0, 0.0, 0}
    };

    Shape test_shape = {
        "TEST_SQUARE",
        5,
        test_points
    };

    printf("Testing shape drawing in bottom-left cell...\n\n");

    DrawShapeAt(&test_shape, 3, 1, 36.5);

    printf("\nTotal commands sent: %d\n", commands_sent);

    if (commands_sent == 0)
        failures++;

    return failures == 0 ? 0 : 1;
}