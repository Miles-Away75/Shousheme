#include "Core/core.h"



int main(void)
{
    Init();
    
    

    Currencies currencies;

    Question_State question_state;

    Shop_State shop_state;
    
    Sprite start_button(350, 200, 100, 50, "Images/Untitled.png");
    
    
    

    buyable sword(my_sprite(75, 100, 200, 200, "Images/Untitled.png"), "sword", 40);
    buyable armour(my_sprite(300, 100, 200, 200, "Images/Untitled.png"), "armour", 60);
    buyable tomato(my_sprite(525, 100, 200, 200, "Images/Untitled.png"), "tomato", 20);

    std::vector<buyable> products;
    products.push_back(sword);
    products.push_back(armour);
    products.push_back(tomato);


    std::string state = "Main Menu";
    std::string current_question = "Start";
    std::unordered_map<std::string, Query> tree;

    tree["Start"] = Query({"Ponder your life choices", "Go to the Shousheme Resturaunt"}, {"Start", "What do you do here?"});
    tree["What do you do here?"] = Query({"insult the chef", "get a job", "Invesigate", "look at the shop"},  {"you did d", "you did e"});
    
    while (!WindowShouldClose()) 
    {
        
        //std::cout << state;
        if (state == "Main Menu") {
            state = Title_Render(start_button, state);

        }
        
        if (state == "Game") {
            Questions_Render(tree, current_question, state, question_state, currencies);
        }
        if (state == "Shop") {
            Shop_Render(products, state, currencies, shop_state);
        }

     
    }
    CloseWindow(); 
}