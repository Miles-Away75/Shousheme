#include "Title.h"
void FindFlags(std::string current) {
    size_t goldplus_i = current.find("<gold+");
    if (goldplus_i != std::string::npos) {
        std::string num_after = current.substr(goldplus_i+5, 3);
        
    }
    size_t goldminus_i = current.find("<gold-");
    if (goldminus_i != std::string::npos) {
        std::string num_after = current.substr(goldminus_i+5, 3);
        
    }
}

void Questions_Render(std::unordered_map<std::string, Query> & tree, 
                    std::string & current_question,
                     std::string & state, 
                    Question_State & question_state,
                    Currencies & currencies) {

    BeginDrawing();
    ClearBackground(RAYWHITE);
    question_state.coin_symbol.Render();
    question_state.skip_button.Render();
    question_state.skip_button.RenderText("Skip");
    if (question_state.skip_button.IsClicked() && currencies.employed) {
        wait(0.5);
        currencies.gold += 20;
    }
    DrawText(std::to_string(currencies.gold).c_str(),760, 5, 15, BLACK );
    question_state.question_box.Render();
    question_state.question_box.RenderText(current_question);
    question_state.shop_button.Render();
    question_state.shop_button.RenderText("Shop");
    if (question_state.shop_button.IsClicked()) {
        state = "Shop";
        wait(0.3);
    }
    for (long long unsigned int i = 0; i < tree[current_question].buttons.size(); i++) {
        tree[current_question].buttons[i].Render();
        tree[current_question].buttons[i].RenderText(tree[current_question].choices[i], 20);
        if (tree[current_question].buttons[i].IsClicked()) {
            if (tree[current_question].choices[i] == "Ponder your life choices") {
                currencies.health -= 20;
            }
            current_question = tree[current_question].lead_querys[i];
            wait(0.3);
            break;
        }
    }
    
    EndDrawing();
}