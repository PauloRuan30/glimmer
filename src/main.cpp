#include "app/Application.hpp"

int main() {
    Glimmer::App::Application app(1280, 720, "Glimmer GPU Core - Advanced Molecular Docking Suite");
    app.Run();
    return 0;
}