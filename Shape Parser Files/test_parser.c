
// Milestone 1 parser unit tests 
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "shape_parser.h"

static int tests_run = 0;
static int tests_passed = 0;

#define CHECK(cond, msg) do { \
    tests_run++; \
    if (cond) { tests_passed++; printf("  PASS: %s\n", msg); } \
    else { printf("  FAIL: %s\n", msg); } \
} while(0)

// Helper: writing a temporary test file
static int write_test_file(const char *path, const char *content) {
    FILE *f = fopen(path, "w");

    if (f == NULL) {
        return 0;
    }

    int written = fputs(content, f);
    int closed = fclose(f);

    return (written != EOF && closed == 0);
}

// TEST 1 - Normal: load the actual project shape library
static void test_actual_shape_library(void) {
    printf("\n[TEST 1] Normal load - actual Shapes_Stroke_Data.txt\n");

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("../Shapes Data/Shapes_Stroke_Data.txt", &lib);

    CHECK(result == 1, "Actual shape file loads successfully");

    if (result == 1) {

        int correct_count = (lib.num_shapes == 6);

        CHECK(correct_count, "All 6 shapes are loaded");

        if (correct_count) {

            const char *expected_names[] = {
                "SQUARE",
                "INVERTED_TRIANGLE",
                "STAR",
                "RIGHT_ANGLE_TRIANGLE",
                "CROSS",
                "CUSTOM_SHAPE"
            };

            const int expected_points[] = {4, 5, 11, 3, 14, 6};

            // Check every shape name and point count
            for (int i = 0; i < 6; i++) {

                CHECK(strcmp(lib.shapes[i].name, expected_names[i]) == 0,
                      "Shape name matches expected value");

                CHECK(lib.shapes[i].num_points == expected_points[i],
                      "Shape point count matches expected value");
            }

            // Check the custom diamond shape data
            const double expected_x[] = {8, 16, 8, 0, 8, 0};
            const double expected_y[] = {0, 8, 16, 8, 0, 0};
            const int expected_pen[] = {0, 1, 1, 1, 1, 0};

            for (int i = 0; i < 6; i++) {

                CHECK(lib.shapes[5].points[i].x == expected_x[i],
                      "Diamond X coordinate is correct");

                CHECK(lib.shapes[5].points[i].y == expected_y[i],
                      "Diamond Y coordinate is correct");

                CHECK(lib.shapes[5].points[i].pen == expected_pen[i],
                      "Diamond pen state is correct");
            }
        }

        // Display all shapes loaded from the actual file
        printf("\nLoaded shape data:\n");
        PrintShapeLibrary(&lib);

        FreeShapeLibrary(&lib);

        CHECK(lib.shapes == NULL, "Free sets shapes ptr to NULL");
        CHECK(lib.num_shapes == 0, "Free resets num_shapes to 0");
    }
    else {
        printf("  Shape contents could not be checked because loading failed.\n");
    }
}

// TEST 2 - Normal: valid multi-shape file
static void test_normal_load(void) {
    printf("\n[TEST 2] Normal load - valid multi-shape file\n");

    int written = write_test_file("_test_normal.txt",
        "NumShapes 2\n"
        "CROSS 5\n"
        "8 0 0\n16 8 1\n8 16 1\n0 8 1\n0 0 0\n"
        "CIRCLE 5\n"
        "0 8 0\n8 16 1\n16 8 1\n8 0 1\n0 0 0\n");

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_normal.txt", &lib);

    CHECK(result == 1, "Returns 1 on success");

    if (result == 1) {

        CHECK(lib.num_shapes == 2, "Loaded 2 shapes");

        if (lib.num_shapes == 2) {
            CHECK(strcmp(lib.shapes[0].name, "CROSS") == 0,
                  "Shape 0 name is CROSS");

            CHECK(lib.shapes[0].num_points == 5,
                  "CROSS has 5 points");

            CHECK(lib.shapes[1].points[0].x == 0,
                  "CIRCLE point[0].x == 0");

            CHECK(lib.shapes[0].points[1].pen == 1,
                  "CROSS point[1] pen down");
        }

        FreeShapeLibrary(&lib);

        CHECK(lib.shapes == NULL, "Free sets shapes ptr to NULL");
        CHECK(lib.num_shapes == 0, "Free resets num_shapes to 0");
    }

    remove("_test_normal.txt");
}

// TEST 3 - Boundary: 1 shape, 1 point
static void test_boundary_minimal(void) {
    printf("\n[TEST 3] Boundary - 1 shape, 1 stroke point\n");

    int written = write_test_file("_test_boundary.txt",
        "NumShapes 1\n"
        "DOT 1\n"
        "0 0 0\n");

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_boundary.txt", &lib);

    CHECK(result == 1, "Returns 1 for minimal valid file");

    if (result == 1) {

        CHECK(lib.num_shapes == 1, "1 shape loaded");

        if (lib.num_shapes == 1) {
            CHECK(lib.shapes[0].num_points == 1, "1 point loaded");
            CHECK(lib.shapes[0].points[0].x == 0.0, "Point x == 0");
        }

        FreeShapeLibrary(&lib);
    }

    remove("_test_boundary.txt");
}

// TEST 4 - Error: missing file
static void test_missing_file(void) {
    printf("\n[TEST 4] Error - missing file\n");

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_does_not_exist.txt", &lib);

    CHECK(result == 0, "Returns 0 for missing file");
    CHECK(lib.shapes == NULL, "shapes ptr is NULL after failure");
    CHECK(lib.num_shapes == 0, "Shape count is zero after failure");

    FreeShapeLibrary(&lib);
}

// TEST 5 - Error: malformed header
static void test_malformed_header(void) {
    printf("\n[TEST 5] Error - malformed header (bad keyword)\n");

    int written = write_test_file("_test_bad_header.txt",
        "WrongKeyword 2\n"
        "CROSS 5\n8 0 0\n16 8 1\n8 16 1\n0 8 1\n0 0 0\n");

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_bad_header.txt", &lib);

    CHECK(result == 0, "Returns 0 for bad header keyword");
    CHECK(lib.shapes == NULL, "Memory cleaned after failure");

    FreeShapeLibrary(&lib);
    remove("_test_bad_header.txt");
}

// TEST 6 - Error: truncated points
static void test_truncated_points(void) {
    printf("\n[TEST 6] Error - truncated point data\n");

    int written = write_test_file("_test_truncated.txt",
        "NumShapes 1\n"
        "CROSS 5\n"
        "8 0 0\n16 8 1\n");  /* only 2 of 5 points */

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_truncated.txt", &lib);

    CHECK(result == 0, "Returns 0 for truncated points");
    CHECK(lib.shapes == NULL, "Memory cleaned after failure");

    FreeShapeLibrary(&lib);
    remove("_test_truncated.txt");
}

// TEST 7 - Boundary: NULL inputs
static void test_null_inputs(void) {
    printf("\n[TEST 7] Boundary - NULL pointer inputs\n");

    ShapeLibrary lib = {0};

    CHECK(LoadShapeLibrary(NULL, &lib) == 0,
          "Returns 0 for NULL filename");

    CHECK(LoadShapeLibrary("any.txt", NULL) == 0,
          "Returns 0 for NULL lib ptr");

    FreeShapeLibrary(NULL); /* should not crash */

    CHECK(1, "FreeShapeLibrary(NULL) does not crash");
}

// TEST 8 - Invalid Pen Value
static void test_invalid_pen(void) {
    printf("\n[TEST 8] Error - invalid pen value\n");

    int written = write_test_file("_test_pen.txt",
        "NumShapes 1\n"
        "SHAPE 1\n"
        "8 8 2\n");

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_pen.txt", &lib);

    CHECK(result == 0, "Rejects invalid pen value");
    CHECK(lib.shapes == NULL, "Memory cleaned after failure");

    FreeShapeLibrary(&lib);
    remove("_test_pen.txt");
}

// TEST 9 - Invalid Coordinates
static void test_invalid_coordinates(void) {
    printf("\n[TEST 9] Error - invalid coordinates\n");

    int written = write_test_file("_test_coordinates.txt",
        "NumShapes 1\n"
        "SHAPE 1\n"
        "20 8 1\n");

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_coordinates.txt", &lib);

    CHECK(result == 0, "Rejects coordinates outside 0–16");
    CHECK(lib.shapes == NULL, "Memory cleaned after failure");

    FreeShapeLibrary(&lib);
    remove("_test_coordinates.txt");
}

// TEST 10 - Unexpected extra data
static void test_extra_data(void) {
    printf("\n[TEST 10] Error - unexpected extra data\n");

    int written = write_test_file("_test_extra.txt",
        "NumShapes 1\n"
        "SHAPE 1\n"
        "8 8 1\n"
        "EXTRA DATA\n");

    CHECK(written == 1, "Temporary test file created successfully");

    if (!written) {
        return;
    }

    ShapeLibrary lib = {0};
    int result = LoadShapeLibrary("_test_extra.txt", &lib);

    CHECK(result == 0, "Rejects unexpected extra data");
    CHECK(lib.shapes == NULL, "Memory cleaned after failure");

    FreeShapeLibrary(&lib);
    remove("_test_extra.txt");
}


int main(void) {
    printf("RobotWriter Parser Unit Tests: \n");

    test_actual_shape_library();
    test_normal_load();
    test_boundary_minimal();
    test_missing_file();
    test_malformed_header();
    test_truncated_points();
    test_null_inputs();
    test_invalid_pen();
    test_invalid_coordinates();
    test_extra_data();

    printf("\nRESULTS: %d / %d passed!\n",
           tests_passed, tests_run);

    return (tests_passed == tests_run) ? 0 : 1;
}
