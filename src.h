#include "raylib.h"
#include <string>
#include <unordered_map>
#include <iostream>
#include <vector>
#include <numeric>
#include <chrono> // For std::chrono::seconds
#include <thread>
const int screenWidth = 800;
const int screenHeight = 450;


void wait(double seconds) {
    int n_seconds = seconds * 1000;
    std::this_thread::sleep_for(std::chrono::milliseconds(n_seconds));
}


class Sprite {
    public:
        bool clicked_last_frame;
        int x; int y;
        int width; int height;
        Texture texture;
        std::string file_name;
        Sprite () : x(0), y(0), width(1), height(1) {} 
        Sprite(int _x, int _y, int w, int h, std::string f) {
            x = _x;
            y = _y;
            width = w;
            height = h;
            file_name = f;
            LoadTextures();
        }

        void LoadTextures() {
            Image image = LoadImage(file_name.c_str());
            ImageResize(&image, width, height);
            texture = LoadTextureFromImage(image);
            UnloadImage(image);
        }
        void Render() {
            DrawTexture(texture, x, y, WHITE);
        }
        void RenderText(std::string text, int font = 25) {
            int text_width = MeasureText(text.c_str(), font);
            int x_spacing = (width-text_width) / 2;

            int text_height = font;
            int y_spacing = (height-text_height) / 2;

            DrawText(text.c_str(), x+x_spacing, y+y_spacing, font, BLACK);
        }
        bool IsClicked() {
            int mx = GetMouseX();
            int my = GetMouseY();
            return IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && mx > x && mx < x+width && my > y && my < y+height;
        }
        
};
Sprite my_sprite(int x, int y, int width, int height, std::string f) {
    Sprite s(x, y, width, height, f);
    return s;
}
struct Query {
    std::vector<std::string> choices;
    std::vector<std::string> lead_querys;
    std::vector<Sprite> buttons;
    Query () {}
    Query(std::vector<std::string> c, std::vector<std::string> l) {
        choices = c;
        lead_querys = l;
        int width = (600-(choices.size()-1)*25)/choices.size();
        int height = 150;
        for (long long unsigned int i = 0; i < choices.size(); i++) {
            buttons.push_back(Sprite(100 + (i * (width + 25)), 225, width, height, "Images/Untitled.png"));
        }
    }
};
struct buyable {
    Sprite button;
    std::string name;
    int price;
    bool bought;
    buyable(Sprite _button, std::string _name, int _price) {
        price = _price;
        button = _button;
        name = _name;
        bought = false;
    }
};
struct Currencies {

    int gold = 100;
    bool employed = false;
    int health = 100;
    int lives = 1;
    int hunger;
    int thirst;
    int damage = 0;
    
};
struct Question_State {
    Sprite question_box = Sprite(100, 25, 600, 150, "Images/Untitled.png");
    Sprite coin_symbol = Sprite(725, 5, 25, 25, "Images/Coin.png");
    Sprite shop_button = Sprite(710, 80, 100, 50, "Images/Untitled.png");
    Sprite skip_button = Sprite(725, 150, 50, 50, "Images/Untitled.png");
};
struct Shop_State {
    Sprite home_button = Sprite(350, 360, 100, 50, "Images/Untitled.png");
    Sprite coin_symbol = Sprite(725, 5, 25, 25, "Images/Coin.png");
};
