#pragma once
#include "Billboard2D.h"
#include "Base/camera.h"
class Menu {


private:
    vector <Billboard2D*> billboard2D;
    Camera* camDetails = NULL;
    Billboard2D* arrow;

    void initMenu() {

        glm::vec3 scale = glm::vec3(1100.0f, 700.0f, 0.0f);
        glm::vec3 scale_2 = glm::vec3(100.0f, 100.0f, 0.0f);

        billboard2D.emplace_back(
            //new Billboard2D((WCHAR*)L"textures/ARROW.png", 6, 6, 775, 470, 0, camDetails)); //LAPTOP
            new Billboard2D((WCHAR*)L"textures/ARROW.png", 6, 6, 775, 470, 0, camDetails));
        billboard2D.back()->setScale(&scale_2);

        arrow = billboard2D.back();

        billboard2D.emplace_back(
            //new Billboard2D((WCHAR*)L"textures/MENU.png", 6, 6, 775, 470, 0, camDetails)); //LAPTOP
            new Billboard2D((WCHAR*)L"textures/MENU.png", 6, 6, 950, 470, 0, camDetails));
        billboard2D.back()->setScale(&scale);


    }
public:
    Menu(Camera* cam) {
        camDetails = cam;
        initMenu();

    }
    void Update(int opc) {
        glm::vec3 trans;
        switch (opc) {
        case 1:
            //trans = glm::vec3(1170, 510, 0); //LAPTOP
            trans = glm::vec3(1365, 510, 0);

            break;

        case 2:
            //trans = glm::vec3(1170, 610, 0); //LAPTOP
            trans = glm::vec3(1365, 610, 0);

            break;
        case 3:
            //trans = glm::vec3(1170, 730, 0); //LAPTOP
            trans = glm::vec3(1365, 730, 0);

            break;
        }
    
        arrow->setTranslate(&trans);
    }
    void Draw() {
        for (auto b : billboard2D) {
            b->Draw();
        }
    }




};