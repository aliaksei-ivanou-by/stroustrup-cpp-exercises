#include "Simple_window.h"
#include "Graph.h"

int main(int argc, char** argv)
{
	using namespace Graph_lib;
	Point t1(100, 100);
	Simple_window win(t1, 600, 400, "Canvas");
	Graph_lib::Polygon poly;
	poly.add(Point(300, 200));
	poly.add(Point(350, 100));
	poly.add(Point(400, 200));
	poly.set_color(Color::red);
	win.attach(poly);
	if (argc == 2 && std::string(argv[1]) == "--smoke-test") {
        if (!win.shown()) return 1;
        Fl::add_timeout(0.1, [](void* window) {
            static_cast<Simple_window*>(window)->hide();
        }, &win);
        return Fl::run();
    }
    win.wait_for_button();
}