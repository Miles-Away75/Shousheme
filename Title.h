#include "src.h"



Sprite Title_Init() {
    //*ptr_start_button = 
    return Sprite(350, 200, 100, 50, "Images/Untitled.png");
}
std::string Title_Render(Sprite& sprite, std::string & state) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    sprite.Render();
    sprite.RenderText("Start!");
    EndDrawing();
    if (sprite.IsClicked()) {
        std::cout << "GAME";
        state = "Game";
        wait(0.5);
        
    }
    return state;
}