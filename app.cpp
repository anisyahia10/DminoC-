#include <gtkmm-3.0/gtkmm.h>
#include "MainWindow.hpp"
#include "my_data.hpp"


int main(int argc, char** argv) {
    Gtk::Main app(argc, argv);
    MyData my;
    MainWindow main_window(my);
    app.run(main_window.m_window);
}
