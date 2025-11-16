#include "Questions.h"

void Shop_Render(std::vector<buyable> & products,
                std::string & state,
                Currencies currencies,
                Shop_State shop_state
                ) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    shop_state.coin_symbol.Render();
    DrawText(std::to_string(currencies.gold).c_str(),760, 5, 15, BLACK );
    shop_state.home_button.Render();
    shop_state.home_button.RenderText("Home");
    if (shop_state.home_button.IsClicked()) {
        wait(0.5);
        state = "Game";
    }
    for (buyable product : products) {
        product.button.Render();
        product.button.RenderText(product.name);
        if (product.button.IsClicked() && currencies.gold >= product.price) {
            product.bought = true;
            currencies.gold -= product.price;
        }
    }

    EndDrawing();
}