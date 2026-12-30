#include <string.h>
#include <stdio.h>
#include <stdlib.h>

struct Shape;
typedef void (*func)(struct Shape*);

struct Functions
{
	func draw;
};

struct Shape
{
	int x;
	int y;
	struct Functions* functions;
};

struct Circle
{
	struct Shape shape;
	int radius;
};

struct Rectangle
{
	struct Shape shape;
	int width;
	int height;
};

void draw(struct Shape* shape)
{
	shape->functions->draw(shape);
}

void draw_shape(struct Shape* shape)
{
	printf("Shape :: Draw\nx = %d, y = %d\n", 
		shape->x, shape->y);
}

void draw_circle(struct Shape* shape)
{
	struct Circle* circle = (struct Circle*)shape;
	printf("Circle :: Draw\nx = %d, y = %d, radius = %d\n",
		circle->shape.x, circle->shape.y, circle->radius);
}

void draw_rectangle(struct Shape* shape)
{
	struct Rectangle* rectangle = (struct Rectangle*)shape;
	printf("Rectangle :: Draw\nx = %d, y = %d, width = %d, height = %d\n", 
		rectangle->shape.x, rectangle->shape.y, rectangle->width, rectangle->height);
}

int main(void)
{
    struct Functions base = { draw_shape };
    struct Functions circles = { draw_circle };
    struct Functions rectangles = { draw_rectangle };
    struct Shape shape = { 1, 4, &base };
    struct Circle circle = { { 1, 2, &circles }, 3 };
    struct Rectangle rectangle = { { 1, 10, &rectangles }, 5, 10 };
    draw(&shape);
    draw(&circle.shape);
    draw(&rectangle.shape);
}
