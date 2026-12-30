#include "Graph.h"
#include "Window.h"

#include <array>
#include <functional>
#include <string_view>

int main(int argc, char** argv)
{
    Graph_lib::Rectangle rect(Point(40, 40), 100, 120);
    Graph_lib::Circle circle(Point(230, 100), 60);
    rect.set_fill_color(Graph_lib::Color::blue);
    circle.set_fill_color(Graph_lib::Color::red);

    // Indexing a Shape* into a derived array would use the wrong element size.
    // Instead, keep a separate reference to each object and let FLTK draw it.
    const std::array<std::reference_wrapper<Graph_lib::Shape>, 2> shapes{rect, circle};
    Graph_lib::Window window(Point(100, 100), 330, 200, "Shape references");
    for (Graph_lib::Shape& shape : shapes) window.attach(shape);

    if (argc == 2 && std::string_view(argv[1]) == "--smoke-test") {
        if (!window.shown()) return 1;
        Fl::add_timeout(0.1, [](void* data) {
            static_cast<Graph_lib::Window*>(data)->hide();
        }, &window);
    }
    return Fl::run();
}
