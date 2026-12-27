#include <ftxui/component/component_options.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/node.hpp>
#include <vector>
#include <string>
#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

using std::string, std::to_string, std::vector;

using namespace ftxui;

int main(){
    auto app = ScreenInteractive::Fullscreen();

    vector<string> states = {
        "Home", 
        "Settings",
        "About"
    };

    auto header = text("Some app") | center | bold | flex;
    
    int selected = 0;

    int ctn = 0;

    auto menu = Menu(&states, &selected);

    vector<Component> buttons = {
        Button(states[0], [&] {selected = 0;}),
        Button(states[1], [&] {selected = 1;}),
        Button(states[2], [&] {selected = 2;}),
    };

    auto quit = Button("Quit", app.ExitLoopClosure());

    vector<Component> counter_buttons = {
        Button("Increase", [&] {ctn++;}) | bold | center | flex,
        Button("Decrease", [&] {ctn--;}) | bold | center | flex
    };

    string name;
    auto input = Input(&name, "Enter: ");
    auto action = Container::Vertical({
        counter_buttons[0],
        counter_buttons[1],
        quit
    });

    auto home = Container::Vertical({
        action,
        input
    });

    auto root = Container::Horizontal({
        menu,
        home
    });

    auto ui = Renderer(root , [&]{
        return vbox({
            header,
            separator(),

            hbox({
                    
                    vbox({
                        menu->Render()
                    }) | flex,

                    vbox({
                        home->Render()
                    }) | flex,

                }) | flex | bold | border

        }) | bold | flex;

    }) | bold | flex  | border;


    app.Loop(ui);
}