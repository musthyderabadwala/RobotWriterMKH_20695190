#ifndef SHAPE_PARSER_H
#define SHAPE_PARSER_H

typedef struct {double x; double y; int pen;} StrokePoint;

typedef struct {char *name; int num_points; StrokePoint *points;} Shape;

typedef struct {int num_shapes; Shape *shapes;} ShapeLibrary;

int LoadShapeLibrary(const char *filename, ShapeLibrary *lib);
void FreeShapeLibrary(ShapeLibrary *lib);
// void PrintShapeLibrary(const ShapeLibrary *lib); //Debug helper fuction 
#endif