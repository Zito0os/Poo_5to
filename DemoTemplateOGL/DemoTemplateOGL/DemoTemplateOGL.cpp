// DemoTemplateOGL.cpp : Defines the entry point for the application.
//
#include "WinAPIHeaders/framework.h"
#include "WinAPIHeaders/DemoTemplateOGL.h"
#include "Base/Utilities.h"
#include "InputDevices/KeyboardInput.h"
#include <glad/glad.h>
#include <shellapi.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Base/glext.h"
#include "Base/wglext.h"
#include "Base/model.h"
#include "Base/Scene.h"
#include "Player.h"

#include "Scenario.h"
#include "Menu.h"
#include "Lluvia.h"
#include "Billboard2D.h"


#define MAX_LOADSTRING 100
#ifdef _WIN32 
#include "InputDevices/GamePadRR.h"
HINSTANCE hInst;                                // current instance
HWND hWnd;
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name
HDC dc;
HGLRC rc;
GamePadRR* gamPad;                  // Manejador de gamepad
// Funciones para activar OpenGL version > 2.0
int prepareRenderWindow(HINSTANCE hInstance, int nCmdShow);
bool SetUpPixelFormat(HDC hDC, PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB, PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB);
// Callback principal de la ventana en WINAPI
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
#else
#include <GLFW/glfw3.h>
#include "Player.h"
#define ZeroMemory(x,y) memset(x,0,y)
#define wcscpy_s(x,y,z) wcscpy(x,z)
#define wcscat_s(x,y,z) wcscat(x,z)
GLFWwindow* window;
void window_size_callback(GLFWwindow* window, int width, int height);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
#endif

#define Timer1 100
bool renderiza;                     // Variable para controlar el render
bool checkInput(GameActions* actions, Scene* scene);
void mouseActions();
int isProgramRunning(void *ptr);
void swapGLBuffers();
int finishProgram(void *ptr);
int gamePadEvents(GameActions *actions);
void updatePosCords(Texto* coordenadas);
void updateFPS(Texto *fps, int totFrames);
void updateTimer(Texto *timerTexto, Scenario* scenario);
void updateVida(Texto* vidaTexto);
int startGameEngine(void* ptrMsg);
void lockCursor(bool mouse);//ZITOS

// Propiedades de la ventana
//unsigned int SCR_WIDTH = 1920;
//unsigned int SCR_HEIGHT = 1200;
//unsigned int SCR_WIDTH = 800;
//unsigned int SCR_HEIGHT = 600;
unsigned int SCR_WIDTH = GetSystemMetrics(SM_CXSCREEN);
unsigned int SCR_HEIGHT = GetSystemMetrics(SM_CYSCREEN);
bool lockMouse = true;
glm::vec2 windowSize;
bool showHitbox = true;
bool showStats = true;
bool newContext = false; // Bandera para identificar si OpenGL 2.0 > esta activa
struct GameTime gameTime;
int menuOpcion = 1;
bool menuActivo = true;  // Menú activo al iniciar
bool Gameover = false;
bool RestartGame = false;
Camera* Camera::cameraInstance = NULL;


//ZITOS
bool mouseEnabled = true;
bool freeMouseCamera = false;
// Variables para controlar el mouse
double lastX_cam = 0.0;
double lastY_cam = 0.0;
bool firstMouse_cam = true;

extern bool mouseLocked; // desde KeyboardInput.cpp
extern bool mouseEnabled;
extern MouseInput cDelta;
bool ignoreNextDelta = false;


//glm::vec2 g_windowCenter(0.0f, 0.0f); // Centro de la ventana
//bool ignoreNextDelta = true; // <-- ignorar el primer delta después de resize
glm::vec2 g_windowCenter(0.0f, 0.0f);
glm::vec2 g_lastMousePos(0.0f, 0.0f);

bool firstMouse = true; // ignorar primer delta

//ZITOS

// Objecto de escena y render
Scene *OGLobj;

// Aviso temporal al activar arma (5s, una vez) — estado global
Billboard2D* avisoWeapon = nullptr;
double avisoExpireMs = 0.0;
bool pistolBannerShown = false;
bool escopetaBannerShown = false;
bool akBannerShown = false;

// Sistema de llave — estado global
bool llave = false;
bool llaveBannerShown = false;

// Sistema de fin de juego — estado global
Billboard2D* avisoFinal = nullptr;
double avisoFinalExpireMs = 0.0;
bool juegoTerminado = false;
EstadoFinal estadoFinal = EstadoFinal::NINGUNO;

#ifdef _WIN32 
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_DEMOTEMPLATEOGL, szWindowClass, MAX_LOADSTRING);
    // Si no logra activar OpenGL 2 o superior termina el programa
    if (prepareRenderWindow(hInstance, nCmdShow))
        return 1;
    LOGGER::LOGS::getLOGGER().setWindow(&hWnd);
    // game loop
    gamPad = new GamePadRR(1); // Obtenemos el primer gamepad conectado
    MSG msg = { 0 };
    void *ptrMsg = (void*)&msg;
    ShowCursor(FALSE);//ZITOS
#else
int main(int argc, char** argv){
    if (!glfwInit()){
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    window = glfwCreateWindow(SCR_WIDTH,SCR_HEIGHT, "DemoTemplateOGL", NULL, NULL);
    windowSize = glm::vec2(SCR_WIDTH, SCR_HEIGHT);
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        ERRORL("No opengl load", "OPENGL");
        glfwTerminate();
        return -1;
    }
    void *ptrMsg = NULL;
#endif
    return startGameEngine(ptrMsg);
}

int startGameEngine(void *ptrMsg){
    // Main character with it's camera
    glm::vec3 translate, scale, v(0, 0, -1);
    translate = glm::vec3(180.0f, 10.0f, 75.0f);

    //5, ye - 1,-5
    //MainModel *model = new MainModel(hWnd, "models/Cube.obj", translate);
    Camera* camera = Camera::getInstance();
    Model* model = new Model("models/Gonzalo/Idle.fbx", translate, camera);
    Player& player = Player::getInstance();


    model->setTranslate(&translate);
    camera->setFront(v);
    camera->setCharacterHeight(4.0);

    scale = glm::vec3(.00020f, .00020f, .00020f);	// it's a bit too big for our scene, so scale it down
    model->setScale(&scale);
    model->setTranslate(&translate);



    float width = model->AABBsize.m_halfWidth;
    float Height = model->AABBsize.m_halfHeight;
    float Depth = model->AABBsize.m_halfDepth;

    
    Texto *fps = NULL;
    Texto *coordenadas = NULL;
    Texto *timer = NULL;
    Texto *vida = NULL;
    try{
        OGLobj = new Scenario(model); // Creamos nuestra escena con esa posicion de inicio
        translate = glm::vec3(180.0f, OGLobj->getTerreno()->Superficie(5.0, -5.0), 75.0f);
        model->setTranslate(&translate);
        model->setNextTranslate(&translate);
        renderiza = false;


        delete model->getModelAttributes()->at(0).hitbox;
        Node n = model->AABBsize;

        n.m_center.y = 9000;
        n.m_halfWidth = width * 60;
        n.m_halfHeight = Height * 100;
        n.m_halfDepth = Depth * 100;

        model->getModelAttributes()->at(0).hitbox = CollitionBox::GenerateAABB(translate, n, camera);

        model->setScale(&scale);




        try{
            std::vector<Animation> animations = Animation::loadAllAnimations("models/Gonzalo/Idle.fbx", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
            std::vector<Animation> animation_caminar = Animation::loadAllAnimations("models/Gonzalo/Caminar_normal.fbx", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
            std::vector<Animation> animation_caminar_atras = Animation::loadAllAnimations("models/Gonzalo/Caminar_atras.fbx", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
            std::vector<Animation> animation_caminar_derecha = Animation::loadAllAnimations("models/Gonzalo/Caminar_derecha.fbx", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
            std::vector<Animation> animation_caminar_Izquierda = Animation::loadAllAnimations("models/Gonzalo/Caminar_izquierda.fbx", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
            std::vector<Animation> animation_saltar = Animation::loadAllAnimations("models/Gonzalo/Jump.fbx", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
            
            // Mover las animaciones de "animation" al final de "animations"
            std::move(animation_caminar.begin(), animation_caminar.end(), std::back_inserter(animations));

            // Mover las animaciones de "animation_1" al final de "animations"
            std::move(animation_caminar_atras.begin(), animation_caminar_atras.end(), std::back_inserter(animations));

            std::move(animation_caminar_derecha.begin(), animation_caminar_derecha.end(), std::back_inserter(animations));
            
            std::move(animation_caminar_Izquierda.begin(), animation_caminar_Izquierda.end(), std::back_inserter(animations));

            std::move(animation_saltar.begin(), animation_saltar.end(), std::back_inserter(animations));

            for (Animation& animation : animations) 
            {
                Animator animator(animation);
                model->setAnimator(animator);
            }
                
            model->setAnimation(0);
        }catch(...){
            ERRORL("Could not load animation!", "ANIMACION");
        }







        int running = 1;

        //ZITOS
        vida = new Texto((WCHAR*)L"Vida: 100", 50, 0, 0, 60, 0, model);
        vida->name = "Vida";
        OGLobj->getLoadedText()->emplace_back(vida);
        //ZITOS

        //  Contador de tiempo
        timer = new Texto((WCHAR*)L"10:00", 40, 0, 850, 80, 0, model);
        timer->name = "Timer";
        OGLobj->getLoadedText()->emplace_back(timer);

        Texto *fps = new Texto((WCHAR*)L"0 fps", 20, 0, 0, 22, 0, model);
        fps->name = "FPSCounter";
        OGLobj->getLoadedText()->emplace_back(fps);
        Texto *coordenadas = new Texto((WCHAR*)L"0", 20, 0, 0, 0, 0, model);;
        coordenadas->name = "Coordenadas";
        OGLobj->getLoadedText()->emplace_back(coordenadas);
        updatePosCords(coordenadas);
        
        
        // configure global opengl state
        // -----------------------------
        glEnable(GL_DEPTH_TEST);
        glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
        gameTime.lastTick = get_nanos() / 1000000.0; // ms
        int totFrames = 0;
        double deltasCount = 0;
        double jump = 0;
    //    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);





        /////////////////////////EVENTO DE LUNA ROJA//////////////////////
        Menu menu(camera);
        Lluvia lluvia(50,50,50,camera);
        bool lluviaActiva = false; // Lluvia oculta al inicio
        bool skyRojoActivo = false; // Bandera para evitar reemplazo múltiple del SkyDome
        double lastRainDamageTime = 0.0; // Último momento de daño por lluvia
        const double RAIN_DAMAGE_INTERVAL = 3000.0; // 5 segundos en milisegundos
        bool enemiesBuffed = false; // Bandera para aplicar buff a enemigos solo una vez

        // Aviso temporal al activar arma (5s, una vez) — variables globales (definidas arriba)



        //CUANDO ESTA CORRIENDO EL PROGRAMA
        while (isProgramRunning(ptrMsg) && !Gameover && !RestartGame) {
            deltasCount += gameTime.deltaTime;
            totFrames++;
            if (deltasCount >= 1000.0f){
                updateFPS(fps, totFrames);
                deltasCount -= 1000.0f;
                totFrames = 1;
            }
            updatePosCords(coordenadas);
            
            updateTimer(timer, dynamic_cast<Scenario*>(OGLobj));

            //ZITOS
            updateVida(vida);
            //ZITOS



            GameActions actions;
            actions.jump = &jump;
            // render
            // ------
            // Siempre procesar input (incluye manejo de menú)
            bool checkCollition = checkInput(&actions, OGLobj);
            int cambio = OGLobj->update();


            //  Controlar visibilidad del HUD según estado del menú
            dynamic_cast<Scenario*>(OGLobj)->setShowHUD(!menuActivo);
            
            Scene *escena = OGLobj->Render();




            //ACTIVACION DE LA LLUVIA
            // 
            // 
            // Activar lluvia cuando quede <= 60 segundos
            Scenario* scenTimer = dynamic_cast<Scenario*>(OGLobj);
            if (scenTimer) {
                // Establecer referencia al escenario para efectos visuales en Enemy
                static bool enemyScenarioSet = false;
                if (!enemyScenarioSet) {
                    Enemy::setGameScenario(scenTimer);
                    enemyScenarioSet = true;
                }
                
                double tRemain = scenTimer->getTimeRemaining();
                if (!lluviaActiva && tRemain <= 60.0) {
                    lluviaActiva = true;
                    lastRainDamageTime = get_nanos() / 1000000.0; // Inicializar temporizador de daño
                }
                // Reemplazar SkyDome cuando quede <= 60 segundos (una sola vez)
                if (!skyRojoActivo && tRemain <= 60.0) {
                    // Crear nuevo SkyDome rojo y reemplazar el existente
                    SkyDome* nuevoSky = new SkyDome(32, 32, 20, (WCHAR*)L"skydome/rojo.jpg", scenTimer->getMainModel()->cameraDetails);
                    scenTimer->replaceSky(nuevoSky);
                    skyRojoActivo = true;
                }
                
                //  CONDICIONES DE GAME OVER
                // 1. Se acabó el tiempo
                if (tRemain <= 0.0 && !juegoTerminado && estadoFinal == EstadoFinal::NINGUNO) {
                    juegoTerminado = true;
                    estadoFinal = EstadoFinal::PERDISTE;
                }
                
                // 2. Vida del jugador llega a 0
                Player& player = Player::getInstance();
                if (player.getHealth() <= 0.0f && !juegoTerminado && estadoFinal == EstadoFinal::NINGUNO) {
                    juegoTerminado = true;
                    estadoFinal = EstadoFinal::PERDISTE;
                }
                
                // MOSTRAR AVISO FINAL (ganaste.png o perdiste.png)
                if (juegoTerminado && avisoFinal == nullptr) {
                    Model* playerModel = OGLobj->getMainModel();
                    
                    if (estadoFinal == EstadoFinal::GANASTE) {
                        avisoFinal = new Billboard2D((WCHAR*)L"Textures/ganaste.png", 6, 6, 950, 470, 0, playerModel->cameraDetails);
                    } else if (estadoFinal == EstadoFinal::PERDISTE) {
                        avisoFinal = new Billboard2D((WCHAR*)L"Textures/perdiste.png", 6, 6, 950, 470, 0, playerModel->cameraDetails);
                    }
                    
                    if (avisoFinal != nullptr) {
                        glm::vec3 scale = glm::vec3(1100.0f, 700.0f, 0.0f);
                        avisoFinal->setScale(&scale);
                        auto bills2D = OGLobj->getLoadedBillboards2D();
                        if (bills2D) bills2D->emplace_back(avisoFinal);
                        avisoFinalExpireMs = get_nanos() / 1000000.0 + 5000.0; // 5 segundos
                        
                        // Ocultar elementos del HUD (contador, instrucciones, arma, timer, vida)
                        Scenario* scen = dynamic_cast<Scenario*>(OGLobj);
                        if (scen) {
                            scen->hideGameHUD();
                        }
                    }
                }
            }


            

            // Si está activa, seguir al jugador y actualizar/dibujar
            if (lluviaActiva) {
                Model* jugador = OGLobj->getMainModel();
                if (jugador) {
                    const glm::vec3& ppos = *jugador->getNextTranslate();
                    lluvia.FollowPlayer(ppos); // Ajusta volumen
                    lluvia.Update(ppos);       // Reposiciona gotas al caer
                    lluvia.Draw();
                }
                
                // Daño por lluvia cada 5 segundos
                double currentTime = get_nanos() / 1000000.0;
                if (currentTime - lastRainDamageTime >= RAIN_DAMAGE_INTERVAL) {
                    Player& player = Player::getInstance();
                    player.takeDamage(3.0f);
                    // Activar efecto visual de daño
                    if (scenTimer) {
                        scenTimer->triggerDamageEffect();
                    }
                    lastRainDamageTime = currentTime;
                }
                
                // Buffear enemigos una sola vez cuando se activa la lluvia
                if (!enemiesBuffed && scenTimer) {
                    EnemyManager* enemyMgr = scenTimer->getEnemyManager();
                    if (enemyMgr) {
                        // Aumentar velocidad y daño de todos los enemigos
                        auto& enemies = enemyMgr->getActiveEnemies();
                        for (Enemy* enemy : enemies) {
                            if (enemy && enemy->isAlive(0)) {
                                // Aumentar velocidad DE LOS ENEMIGOS
                                enemy->setSpeedMultiplier(enemy->getSpeedMultiplier() * 2.5f);
                            }
                        }
                        enemiesBuffed = true;
                    }
                }
            }
            if (menuActivo) {
                menu.Update(menuOpcion);
                menu.Draw();
            }

            // Ocultar y limpiar aviso si expiró
            if (avisoWeapon != nullptr) {
                double nowMs = get_nanos() / 1000000.0;
                if (nowMs >= avisoExpireMs) {
                    auto bills2D = OGLobj->getLoadedBillboards2D();
                    if (bills2D) {
                        for (auto it = bills2D->begin(); it != bills2D->end(); ++it) {
                            if (*it == avisoWeapon) {
                                bills2D->erase(it);
                                break;
                            }
                        }
                    }
                    delete avisoWeapon;
                    avisoWeapon = nullptr;
                }
            }
            
            //  CERRAR PROGRAMA después de 5 segundos del aviso final
            if (avisoFinal != nullptr && juegoTerminado) {
                double nowMs = get_nanos() / 1000000.0;
                if (nowMs >= avisoFinalExpireMs) {
                    // Tiempo cumplido - cerrar el juego
                    Gameover = true;
                }
            }

            if (escena != OGLobj) {
                delete OGLobj;
                OGLobj = escena;
                OGLobj->getLoadedText()->emplace_back(fps);
                OGLobj->getLoadedText()->emplace_back(coordenadas);
                OGLobj->getLoadedText()->emplace_back(timer);
                OGLobj->getLoadedText()->emplace_back(vida);
            }
            swapGLBuffers();
        }
    }catch(...){
    }
    model = OGLobj != NULL ? OGLobj->getMainModel() : model;
    if (OGLobj != NULL) delete OGLobj;
    if (camera != NULL) delete camera;
    if (model != NULL) delete model;
    if (fps != NULL) delete fps;
    if (coordenadas != NULL) delete coordenadas;
    if (timer != NULL) delete timer;
    if (vida != NULL) delete vida;
    font_atlas::clearInstance();
    
    // Si se solicitó reinicio, cerrar y relanzar el programa completamente
    if (RestartGame) {
        #ifdef _WIN32
        // Obtener la ruta del ejecutable actual
        WCHAR exePath[MAX_PATH];
        GetModuleFileName(NULL, exePath, MAX_PATH);
        
        // Liberar recursos de OpenGL y Windows
        if (dc != NULL && rc != NULL) {
            wglMakeCurrent(NULL, NULL);
            wglDeleteContext(rc);
            ReleaseDC(hWnd, dc);
        }
        
        ClipCursor(NULL);
        ShowCursor(TRUE);
        
        // Relanzar el programa
        ShellExecute(NULL, L"open", exePath, NULL, NULL, SW_SHOWNORMAL);
        
        // Terminar este proceso completamente
        PostQuitMessage(0);
        #endif
        
        RestartGame = false;
        return 0;
    }
    
    return finishProgram(ptrMsg);
}

bool checkInput(GameActions* actions, Scene* scene) {
    bool changeAnimation = false;
    if (gamePadEvents(actions)) {
    }
    else {
        mouseActions();
        KeysEvents(actions);
    }
    //Model* OGLobj = scene->getMainModel();
    Model* playerModel = scene->getMainModel();  // ← CAMBIADO

    //ZITOS
    //  Sistema de disparo - Solo permitir si tiene arma activa
    Scenario* scenario = dynamic_cast<Scenario*>(scene);
    if (actions->fired && lockMouse && scenario) {
        // Verificar si tiene arma equipada (currentWeapon > 0)
        if (scenario->getCurrentWeaponDamage() > 0.0f) {
            auto models = scene->getLoadedModels();
            for (Model* m : *models) {
                if (m->name.compare("bullet_9_mm") != 0)
                    continue;
                auto& attr = *m->getModelAttributes();
                ModelAttributes mattr = attr.at(0);


                mattr.forward = -playerModel->cameraDetails->getFront();


                float angle = glm::radians(-90.0f);
                glm::mat4 rotMat = glm::rotate(glm::mat4(1.0f), angle, glm::vec3(0, 1, 0));
                glm::vec4 rotated = rotMat * glm::vec4(mattr.forward, 0.0f);
                mattr.forward = glm::vec3(rotated);


                //mattr.hitbox = CollitionBox::GenerateAABB(*playerModel->getNextTranslate(), m->AABBsize, m->cameraDetails);


                //mattr.hitbox = NULL;
                //CollitionBox::GenerateAABB(*playerModel->getNextTranslate(), m->AABBsize, m->cameraDetails);
                

                attr.push_back(mattr);
                int idx = attr.size() - 1;


                glm::vec3 trans = *playerModel->getNextTranslate();
                trans.y += playerModel->cameraDetails->getCharacterHeight() / 2;

                // Spawnear la bala más adelante para que sea visible y no colisione inmediatamente
                trans = trans + mattr.forward * 5.0f;
                attr.back().origin = trans;
                attr.back().owner = playerModel;
                attr.back().life = 30.0f;
                //  Asignar daño del arma actual (se usará en checkBulletCollision)
                attr.back().damage = scenario->getCurrentWeaponDamage();


                m->setTranslate(&trans, idx);
                m->setNextTranslate(&trans, idx);
                m->setNextRotX(mattr.nextRotX, idx);
                m->setNextRotY(playerModel->getNextRotY() + mattr.nextRotY, idx);
                m->setNextRotZ(mattr.nextRotZ, idx);
                m->setRotX(mattr.rotX, idx);
                m->setRotY(playerModel->getNextRotY() + mattr.rotY, idx);
                m->setRotZ(mattr.rotZ, idx);
                m->setScale(&mattr.scale, idx);
                break;
            }
        }
    }
    //ZITOS
    
    //  Sistema de recolección de armas con tecla E y victoria
    if (actions->collectWeapon && scenario) {
        // 🏆 Primero verificar si está en el objeto final con la llave
        auto models = scene->getLoadedModels();
        for (Model* m : *models) {
            if (m->name.compare("final") == 0) {
                // Verificar colisión por distancia con el objeto final
                glm::vec3 playerPos = *playerModel->getNextTranslate();
                glm::vec3 finalPos = *m->getNextTranslate();
                float dist = glm::distance(playerPos, finalPos);
                
                if (dist < 8.0f) {
                    // Está cerca del objeto final
                    if (llave && !juegoTerminado) {
                        // ¡Victoria! Tiene la llave y presionó E
                        juegoTerminado = true;
                        estadoFinal = EstadoFinal::GANASTE;
                        actions->collectWeapon = false;
                        return true;
                    } else if (!llave) {
                        // No tiene la llave, mostrar mensaje o no hacer nada
                        actions->collectWeapon = false;
                        return true;
                    }
                }
            }
        }
        
        // Buscar colisión con spawns de armas
        for (Model* m : *models) {
            if (m->name.compare("Pistola_spawn") == 0) {
                // Verificar colisión simple por distancia
                glm::vec3 playerPos = *playerModel->getNextTranslate();
                glm::vec3 spawnPos = *m->getNextTranslate();
                float dist = glm::distance(playerPos, spawnPos);
                if (dist < 8.0f && !scenario->pistolUnlocked) {
                    scenario->pistolUnlocked = true;
                    scenario->switchWeapon(1);  // Activar pistola
                    // Mostrar aviso 2D por 5s, solo una vez
                    if (!pistolBannerShown) {
                        pistolBannerShown = true;
                        // Limpiar banner activo previo si existe
                        if (avisoWeapon != nullptr) {
                            auto bills2D = scene->getLoadedBillboards2D();
                            if (bills2D) {
                                for (auto it = bills2D->begin(); it != bills2D->end(); ++it) {
                                    if (*it == avisoWeapon) { bills2D->erase(it); break; }
                                }
                            }
                            delete avisoWeapon;
                            avisoWeapon = nullptr;
                        }
                        //avisoWeapon = new Billboard2D((WCHAR*)L"Textures/Escopeta.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);//LAPTOP
                        avisoWeapon = new Billboard2D((WCHAR*)L"Textures/DEAGLE.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);
                        glm::vec3 scale = glm::vec3(600.0f, 125.0f, 0.0f);
                        avisoWeapon->setScale(&scale);
                        auto bills2D = scene->getLoadedBillboards2D();
                        if (bills2D) bills2D->emplace_back(avisoWeapon);
                        avisoExpireMs = get_nanos() / 1000000.0 + 5000.0;
                    }
                    break;
                }
            } else if (m->name.compare("Escopeta_spawn") == 0) {
                glm::vec3 playerPos = *playerModel->getNextTranslate();
                glm::vec3 spawnPos = *m->getNextTranslate();
                float dist = glm::distance(playerPos, spawnPos);
                if (dist < 16.0f && !scenario->escopetaUnlocked) {
                    scenario->escopetaUnlocked = true;
                    scenario->switchWeapon(2);  // Activar escopeta
                    if (!escopetaBannerShown) {
                        escopetaBannerShown = true;
                        if (avisoWeapon != nullptr) {
                            auto bills2D = scene->getLoadedBillboards2D();
                            if (bills2D) {
                                for (auto it = bills2D->begin(); it != bills2D->end(); ++it) {
                                    if (*it == avisoWeapon) { bills2D->erase(it); break; }
                                }
                            }
                            delete avisoWeapon;
                            avisoWeapon = nullptr;
                        }
                        //avisoWeapon = new Billboard2D((WCHAR*)L"Textures/Escopeta.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);//LAPTOP
                        avisoWeapon = new Billboard2D((WCHAR*)L"Textures/Escopeta.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);
                        glm::vec3 scale = glm::vec3(600.0f, 125.0f, 0.0f);
                        avisoWeapon->setScale(&scale);
                        auto bills2D = scene->getLoadedBillboards2D();
                        if (bills2D) bills2D->emplace_back(avisoWeapon);
                        avisoExpireMs = get_nanos() / 1000000.0 + 5000.0;
                    }
                    break;
                }
            } else if (m->name.compare("AK_spawn") == 0) {
                glm::vec3 playerPos = *playerModel->getNextTranslate();
                glm::vec3 spawnPos = *m->getNextTranslate();
                float dist = glm::distance(playerPos, spawnPos);
                if (dist < 3.0f && !scenario->ak47Unlocked) {
                    scenario->ak47Unlocked = true;
                    scenario->switchWeapon(3);  // Activar AK47
                    if (!akBannerShown) {
                        akBannerShown = true;
                        if (avisoWeapon != nullptr) {
                            auto bills2D = scene->getLoadedBillboards2D();
                            if (bills2D) {
                                for (auto it = bills2D->begin(); it != bills2D->end(); ++it) {
                                    if (*it == avisoWeapon) { bills2D->erase(it); break; }
                                }
                            }
                            delete avisoWeapon;
                            avisoWeapon = nullptr;
                        }
                        //avisoWeapon = new Billboard2D((WCHAR*)L"Textures/Escopeta.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);//LAPTOP
                        avisoWeapon = new Billboard2D((WCHAR*)L"Textures/AK.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);
                        glm::vec3 scale = glm::vec3(600.0f, 125.0f, 0.0f);
                        avisoWeapon->setScale(&scale);
                        auto bills2D = scene->getLoadedBillboards2D();
                        if (bills2D) bills2D->emplace_back(avisoWeapon);
                        avisoExpireMs = get_nanos() / 1000000.0 + 5000.0;
                    }
                    break;
                }
            } else if (m->name.compare("barril_madera") == 0) {
                // Sistema de llave - Colisión con barril de madera
                glm::vec3 playerPos = *playerModel->getNextTranslate();
                glm::vec3 barrilPos = *m->getNextTranslate();
                float dist = glm::distance(playerPos, barrilPos);
                if (dist < 3.0f && !llave) {
                    llave = true;  // Activar variable global de llave
                    // Mostrar aviso 2D por 5s, solo una vez
                    if (!llaveBannerShown) {
                        llaveBannerShown = true;
                        // Limpiar banner activo previo si existe
                        if (avisoWeapon != nullptr) {
                            auto bills2D = scene->getLoadedBillboards2D();
                            if (bills2D) {
                                for (auto it = bills2D->begin(); it != bills2D->end(); ++it) {
                                    if (*it == avisoWeapon) { bills2D->erase(it); break; }
                                }
                            }
                            delete avisoWeapon;
                            avisoWeapon = nullptr;
                        }
                        avisoWeapon = new Billboard2D((WCHAR*)L"Textures/llave.png", 6, 6, 350, 300, 0, playerModel->cameraDetails);
                        glm::vec3 scale = glm::vec3(600.0f, 125.0f, 0.0f);
                        avisoWeapon->setScale(&scale);
                        auto bills2D = scene->getLoadedBillboards2D();
                        if (bills2D) bills2D->emplace_back(avisoWeapon);
                        avisoExpireMs = get_nanos() / 1000000.0 + 5000.0;
                    }
                    break;
                }
            }
        }
        actions->collectWeapon = false;  // Consumir acción
    }
  
    if (actions->menu) {
        menuActivo = !menuActivo;
        
    }
    if (menuActivo) {
        // Navegación del menú con flechas arriba/abajo
        if (actions->menuUp) {
            menuOpcion--;
            actions->menuUp = 0;
        }
        if (actions->menuDown) {
            menuOpcion++;
            actions->menuDown = 0;
        }
        
        memset(KEYS, 0, 256);

        if (menuOpcion == 1 && actions->action) {
            menuActivo = false; // Cerrar menú
            actions->action = false; // Consumir la acción
            // ESC sigue funcionando para abrir/cerrar menú
        }

        if (menuOpcion == 2 && actions->action) {
            RestartGame = true; // Activar reinicio
            actions->action = false;
            
        } 

        if (menuOpcion == 3 && actions->action){
            //Salir del juego
            Gameover = true;
            
            //PostQuitMessage(0);
        }
        return true;
    }
    //lineas a checarsa
    if (actions->lockMouse) {
        mouseEnabled = !mouseEnabled; // alterna estado
        lockCursor(false);
    }

    if (actions->displayHitboxStats) {
        showHitbox = !showHitbox;
        showStats = !showStats;
    }

    //  Sistema de cambio de armas
    if (actions->weaponChanged) {
        Scenario* scenario = dynamic_cast<Scenario*>(scene);
        if (scenario) {
            scenario->switchWeapon(actions->weaponSelected);
        }
        actions->weaponChanged = false;
    }

    if (actions->firstPerson) {
        playerModel->cameraDetails->setFirstPerson(!playerModel->cameraDetails->getFirstPerson());
    }
    /*if (actions->sideAdvance != 0) {
        OGLobj->setNextRotY(OGLobj->getNextRotY() + ((6 * gameTime.deltaTime / 100) * actions->sideAdvance));
    }*/


    //ZITOS
    if (actions->sideAdvance != 0) {
        

        glm::vec3 pos = *playerModel->getNextTranslate();
        float currentRotationY = playerModel->getRotY();

        // MOVIMIENTO LATERAL corregido
        float angle = glm::radians(currentRotationY + (actions->sideAdvance > 0 ? 90.0f : -90.0f));

        pos.x += (3 * gameTime.deltaTime / 100) * glm::sin(angle);
        pos.z += (3 * gameTime.deltaTime / 100) * glm::cos(angle);



        // mantener en el terreno si no está saltando
        if (*actions->jump <= 0)
            pos.y = scene->getTerreno()->Superficie(pos.x, pos.z);

        playerModel->setNextTranslate(&pos);


    }


    //ZITOS

    if (actions->hAdvance != 0) {


        //ZITOS
        glm::vec3 pos = *playerModel->getTranslate();
        float currentRotationY = playerModel->getRotY();

        // MOVIMIENTO HORIZONTAL: en la dirección de mirada (o perpendicular, depende de lo que quieras)
        pos.x += actions->hAdvance * (3 * gameTime.deltaTime / 100) * glm::sin(glm::radians(currentRotationY + 90.0f));
        pos.z += actions->hAdvance * (3 * gameTime.deltaTime / 100) * glm::cos(glm::radians(currentRotationY + 90.0f));
        playerModel->setNextTranslate(&pos);




        //ZITOS
    }



    if (*actions->jump > 0) {
        glm::vec3 pos = *playerModel->getNextTranslate();
        double del = (*actions->jump) * gameTime.deltaTime / 100;
        pos.y += del;
        (*actions->jump) -= del;
        if (*actions->jump < 0.01f)
            *actions->jump = 0.0f;
        // Posicionamos la camara/modelo pixeles arriba de su posicion en el terreno
        playerModel->setNextTranslate(&pos);
    }
    //ZITOS
    if (actions->advance != 0) {


        //ZITOS

        glm::vec3 pos = *playerModel->getNextTranslate();
        float currentRotationY = playerModel->getRotY();

        // MOVIMIENTO ADELANTE/ATRÁS: en la dirección de mirada
        pos.x += actions->advance * (3 * gameTime.deltaTime / 100) * glm::sin(glm::radians(currentRotationY));
        pos.z += actions->advance * (3 * gameTime.deltaTime / 100) * glm::cos(glm::radians(currentRotationY));
        playerModel->setNextTranslate(&pos);



    }

//ZITOS
    //PONER ANIMACIONES

    static int lastAnimationPlayed = -1; // Guardar última animación
    int animationToPlay = 0; // Idle por defecto


    if (*actions->jump > 0) {
        animationToPlay = 5; // Saltar

    }
    else if (actions->advance > 0) {
        animationToPlay = 1; // caminar adelante


        //Player& player = Player::getInstance();

        //// Quitar 20 puntos de vida
        //player.takeDamage(1.0f);
    }

    else if (actions->advance < 0) {
        animationToPlay = 2; // caminar atrás
    }
    else if (actions->sideAdvance < 0) {
        animationToPlay = 3; // caminar derecha
    }
    else if (actions->sideAdvance > 0) {
        animationToPlay = 4; // caminar izquierda
    }
    // else mantiene 0 = idle

    // Solo cambiar animación si es diferente a la anterior
    if (animationToPlay != lastAnimationPlayed) {
        playerModel->setAnimation(animationToPlay);
        lastAnimationPlayed = animationToPlay;
    }

//ZITOS

    if (actions->getAngle() != NULL) {
        //ZITOS
        //OGLobj->cameraDetails->calculateAngleAroundPlayer((*actions->getAngle()) * (6 * gameTime.deltaTime / 100));
    }
    if (actions->getPitch() != NULL) {
        //playerModel->cameraDetails->setPitch(playerModel->cameraDetails->getPitch() + (*actions->getPitch()) * (6 * gameTime.deltaTime / 100));
    }
    if (actions->getZoom() != NULL) {
        playerModel->cameraDetails->setZoom(playerModel->cameraDetails->getZoom() + *actions->getZoom() * (6 * gameTime.deltaTime / 100));
    }
    if (actions->getPlayerZoom() != NULL) {
        playerModel->cameraDetails->calculateZoomPlayer(*actions->getPlayerZoom() * (6 * gameTime.deltaTime / 100));
    }
    


    return true; // siempre buscar colision
}

#ifdef _WIN32
//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
    case WM_CREATE: {
        RECT rect;
        if (GetClientRect(hWnd, &rect))
            windowSize = glm::vec2(rect.right - rect.left, rect.bottom - rect.top);
        else windowSize = glm::vec2(0);
    } break;
    case WM_COMMAND: {
        switch (wParam) {
        case 9999: memset(KEYS, 0, 256 * sizeof(bool));
            break;
        }
    } break;
    case WM_MOUSEMOVE: {
        //int value = lParam;
        // 
        //ZITOS
        //int currMouseX = LOWORD(lParam);
        //int currMouseY = HIWORD(lParam);

        //if (mouseEnabled) {
        //    // Calcula delta solo si el mouse está bloqueado
        //    cDelta.setPosition((float)currMouseX, (float)currMouseY, true);
        //}
        //else {
        //    // Mouse libre, delta cero
        //    cDelta.setPosition((float)currMouseX, (float)currMouseY, false);
        //}
        //ZITOS
        int currMouseX = LOWORD(lParam);
        int currMouseY = HIWORD(lParam);

        if (mouseEnabled) {
            if (ignoreNextDelta) {
                // Ignoramos este movimiento porque proviene de SetCursorPos
                cDelta.setPosition((float)currMouseX, (float)currMouseY, false);
                ignoreNextDelta = false; // limpiar bandera
            }
            else {
                cDelta.setPosition((float)currMouseX, (float)currMouseY, true);
            }
        }
        else {
            cDelta.setPosition((float)currMouseX, (float)currMouseY, false);
        }
        //ZITOS


    }break;
    case WM_TIMER: {
    } break;
    case WM_PAINT: {
    }break;
    case WM_DESTROY: {
        if (newContext) {
            ReleaseDC(hWnd, dc);
            wglDeleteContext(rc);
            PostQuitMessage(0);
        }

        //ZITOS
        ClipCursor(NULL);   // Libera el cursor al sistema
        ShowCursor(TRUE);   // Lo vuelve a mostrar      
        //PostQuitMessage(0);

        //default:
        //return DefWindowProc(hWnd, message, wParam, lParam);
        ////ZITOS
    } break;
    // 🔹 Liberar el cursor antes de cerrar el juego
    //    ClipCursor(NULL);   // Libera el cursor al sistema
    //    ShowCursor(TRUE);   // Lo vuelve a mostrar
    //    PostQuitMessage(0);
    //    break;

    //default:
    //    return DefWindowProc(hWnd, message, wParam, lParam);

    //    return 0;
    case WM_SIZE: {

            //RECT rect;
            //if (newContext) {
            //    //checar esto pra lo del mouse 
            //    
            //    //esta opcion del switch se ejecuta una sola vez al arrancar y si se
            //   // afecta el tama�o de la misma se dispara de nuevo
            //    int height = HIWORD(lParam),
            //        width = LOWORD(lParam);
            //    if (height == 0)
            //        width = 1;

            //    SCR_HEIGHT = height;
            //    SCR_WIDTH = width;

            //    glViewport(0, 0, width, height);

            //    //RECT rect;

            //    if (GetClientRect(hWnd, &rect)) 
            //        windowSize = glm::vec2(rect.right - rect.left, rect.bottom - rect.top);
            //    else windowSize = glm::vec2(0);
            //}



        RECT rect;
        if (newContext) {
            int height = HIWORD(lParam),
                width = LOWORD(lParam);
            if (height == 0)
                width = 1;

            SCR_HEIGHT = height;
            SCR_WIDTH = width;

            glViewport(0, 0, width, height);

            if (GetClientRect(hWnd, &rect))
                windowSize = glm::vec2(rect.right - rect.left, rect.bottom - rect.top);
            else
                windowSize = glm::vec2(0);
        }

        // Bloquear cursor dentro de la ventana al reescalar
        RECT clipRect = rect;
        POINT ul = { clipRect.left, clipRect.top };
        POINT lr = { clipRect.right, clipRect.bottom };
        MapWindowPoints(hWnd, NULL, &ul, 1);
        MapWindowPoints(hWnd, NULL, &lr, 1);
        clipRect.left = ul.x; clipRect.top = ul.y;
        clipRect.right = lr.x; clipRect.bottom = lr.y;
        ClipCursor(&clipRect);

        // Reposicionar cursor al centro
        POINT center = { (clipRect.left + clipRect.right) / 2, (clipRect.top + clipRect.bottom) / 2 };
        SetCursorPos(center.x, center.y);

        // Evitar salto de cámara
        cDelta.setPosition((float)center.x, (float)center.y, false);
        ignoreNextDelta = true;
          

    } break;
    case WM_LBUTTONDOWN: {
        cDelta.setLbtn(true);
    }break;
    case WM_LBUTTONUP: {
        cDelta.setLbtn(false);
    }break;
    case WM_RBUTTONDOWN: {
        cDelta.setRbtn(true);
    }break;
    case WM_RBUTTONUP: {
        cDelta.setRbtn(false);
    }break;
    case WM_MOUSEWHEEL: {
        char delta = HIWORD(wParam);
        cDelta.setMouseWheel(delta);
    }break;
    case WM_KEYDOWN: {
        KEYS[wParam] = true;
    } break;
    case WM_KEYUP: {
//      if (wParam == KEYB_CAMERA || wParam == KEYB_HMOVEMENT)
        KEYS[wParam] = false;
    } break;
        
    }
    return DefWindowProc(hWnd, message, wParam, lParam);
}

bool SetUpPixelFormat(HDC hDC, PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB, PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB) {
    const int pixelAttribs[] = {
        WGL_DRAW_TO_WINDOW_ARB, GL_TRUE,
        WGL_SUPPORT_OPENGL_ARB, GL_TRUE,
        WGL_DOUBLE_BUFFER_ARB, GL_TRUE,
        WGL_PIXEL_TYPE_ARB, WGL_TYPE_RGBA_ARB,
        WGL_COLOR_BITS_ARB, 32,
        WGL_DEPTH_BITS_ARB, 24,
        WGL_STENCIL_BITS_ARB, 8,
//        WGL_SAMPLE_BUFFERS_ARB, GL_TRUE,
//        WGL_SAMPLES_ARB, 4,
        WGL_ACCELERATION_ARB, WGL_FULL_ACCELERATION_ARB,
        WGL_ALPHA_BITS_ARB, 8,
        0 
    };
    int pixelFormatID;
    UINT numFormats;
    bool status = wglChoosePixelFormatARB(hDC, pixelAttribs, NULL, 1, &pixelFormatID, &numFormats);
    if (status == false || numFormats == 0)
        return true;
    PIXELFORMATDESCRIPTOR PFD;
    DescribePixelFormat(hDC, pixelFormatID, sizeof(PFD), &PFD);
    SetPixelFormat(hDC, pixelFormatID, &PFD);
    return false;
}

// Funciones de inicializacion para ventana compatible con OpenGL
int prepareRenderWindow(HINSTANCE hInstance, int nCmdShow) {
    PFNWGLCHOOSEPIXELFORMATARBPROC wglChoosePixelFormatARB = nullptr;
    PFNWGLCREATECONTEXTATTRIBSARBPROC wglCreateContextAttribsARB = nullptr;
    WNDCLASSEX wc;
    ZeroMemory(&wc, sizeof(WNDCLASSEX));
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.lpszClassName = szWindowClass;
    RegisterClassEx(&wc);
    hInst = hInstance;
    HWND fakeWND = CreateWindow(
        szWindowClass, L"Fake Window",      // window class, title
        WS_CLIPSIBLINGS | WS_CLIPCHILDREN, // style
        0, 0,                       // position x, y
        1, 1,                       // width, height
        NULL, NULL,                 // parent window, menu
        hInstance, NULL);           // instance, param
    HDC fakeDC = GetDC(fakeWND);        // Device Context
    PIXELFORMATDESCRIPTOR fakePFD;
    ZeroMemory(&fakePFD, sizeof(fakePFD));
    fakePFD.nSize = sizeof(fakePFD);
    fakePFD.nVersion = 1;
    fakePFD.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    fakePFD.iPixelType = PFD_TYPE_RGBA;
    fakePFD.cColorBits = 32;
    fakePFD.cAlphaBits = 8;
    fakePFD.cDepthBits = 24;
    int fakePFDID = ChoosePixelFormat(fakeDC, &fakePFD);
    if (fakePFDID == 0) {
        MessageBox(fakeWND, L"ChoosePixelFormat() failed.", L"", 0);
        return 1;
    }
    if (SetPixelFormat(fakeDC, fakePFDID, &fakePFD) == false) {
        MessageBox(fakeWND, L"SetPixelFormat() failed.", L"", 0);
        return 1;
    }
    HGLRC fakeRC = wglCreateContext(fakeDC);    // Rendering Contex
    if (fakeRC == 0) {
        MessageBox(fakeWND, L"wglCreateContext() failed.", L"", 0);
        return 1;
    }
    if (wglMakeCurrent(fakeDC, fakeRC) == false) {
        MessageBox(fakeWND, L"wglMakeCurrent() failed.", L"", 0);
        return 1;
    }
    wglChoosePixelFormatARB = reinterpret_cast<PFNWGLCHOOSEPIXELFORMATARBPROC>(wglGetProcAddress("wglChoosePixelFormatARB"));
    if (wglChoosePixelFormatARB == nullptr) {
        MessageBox(fakeWND, L"wglGetProcAddress() failed.", L"", 0);
        return 1;
    }
    wglCreateContextAttribsARB = reinterpret_cast<PFNWGLCREATECONTEXTATTRIBSARBPROC>(wglGetProcAddress("wglCreateContextAttribsARB"));
    if (wglCreateContextAttribsARB == nullptr) {
        MessageBox(fakeWND, L"wglGetProcAddress() failed.", L"", 0);
        return 1;
    }
    gladLoadGL();
     //create window


    //ZITOS
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);
    //ZITOS



    RECT wr = { 0, 0, SCR_WIDTH, SCR_HEIGHT };
    AdjustWindowRect(&wr, WS_OVERLAPPEDWINDOW, FALSE);

    //hWnd = CreateWindow(szWindowClass, szTitle,
    //    WS_OVERLAPPEDWINDOW | WS_VISIBLE,
    //    100, 100,
    //    wr.right - wr.left, //SCR_WIDTH, 
    //    wr.bottom - wr.top, //SCR_HEIGHT,
    //    NULL, NULL, hInstance, NULL);

    //ZITOS
    hWnd = CreateWindow(
        szWindowClass,
        szTitle,
        /*WS_POPUP | WS_VISIBLE,*/
        //WS_OVERLAPPEDWINDOW | WS_VISIBLE,  // Con bordes
        //0, 0,                               // Posición inicial (arriba izquierda)
        //wr.right - wr.left,                 // Ancho ajustado
        //wr.bottom - wr.top,                 // Alto ajustado
        WS_POPUP | WS_VISIBLE,              // Sin bordes para pantalla completa
        0, 0,                               // Esquina superior izquierda
        screenWidth,                        // Ancho completo de la pantalla
        screenHeight,
        NULL, NULL, hInstance, NULL
    );
    //int posX = (screenWidth - (wr.right - wr.left)) / 2;
    //int posY = (screenHeight - (wr.bottom - wr.top)) / 2;
    //SetWindowPos(hWnd, HWND_TOP, posX, posY, wr.right - wr.left, wr.bottom - wr.top, SWP_SHOWWINDOW);
    //ZITOS

    if (hWnd == NULL) {
        return 1;
    }
    dc = NULL;
    dc = GetDC(hWnd);
    if (SetUpPixelFormat(dc, wglChoosePixelFormatARB, wglCreateContextAttribsARB)) {
        MessageBox(hWnd, L"wglChoosePixelFormatARB() failed.", L"", 0);
        return 1;
    }
    const int major_min = 3, minor_min = 3;
    int  contextAttribs[] = {
        WGL_CONTEXT_MAJOR_VERSION_ARB, major_min,
        WGL_CONTEXT_MINOR_VERSION_ARB, minor_min,
        WGL_CONTEXT_PROFILE_MASK_ARB, WGL_CONTEXT_CORE_PROFILE_BIT_ARB,
        0
    };
    rc = NULL;
//    rc = wglCreateContext(dc);
    rc = wglCreateContextAttribsARB(dc, 0, contextAttribs);
    if (rc == NULL) {
        MessageBox(hWnd, L"wglCreateContextAttribsARB() failed.", L"", 0);
        return 1;
    }
//    wglMakeCurrent(dc, rc);
    wglDeleteContext(fakeRC);
    ReleaseDC(fakeWND, fakeDC);
    DestroyWindow(fakeWND);
    if (!wglMakeCurrent(dc, rc)) {
        MessageBox(hWnd, L"wglMakeCurrent() failed.", L"", 0);
        return 1;
    }
    gladLoadGL();
    newContext = true;
    return 0;






    return 0;


}
#else
void window_size_callback(GLFWwindow* window, int width, int height){
    if (height == 0)
        width = 1;
    SCR_HEIGHT = height;
    SCR_WIDTH = width;
    glViewport(0, 0, width, height);
    windowSize = glm::vec2(SCR_WIDTH, SCR_HEIGHT);
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods){
    char k = (key == GLFW_KEY_LEFT_SHIFT)? input.Shift : key;
    if (action == GLFW_PRESS || action == GLFW_REPEAT || action == GLFW_RELEASE){
        if (k > 5 && k < 10)
            switch(k){
                case 6: KEYS[input.Right] = GLFW_RELEASE == action ? false : true;
                    break;
                case 7: KEYS[input.Left] = GLFW_RELEASE == action ? false : true;
                    break;
                case 8: KEYS[input.Down] = GLFW_RELEASE == action ? false : true;
                    break;
                case 9: KEYS[input.Up] = GLFW_RELEASE == action ? false : true;
                    break;
            }
        else
            KEYS[k] = GLFW_RELEASE == action ? false : true;
    }else
        if (k == KEYB_CAMERA || k == KEYB_HMOVEMENT)
            KEYS[k] = false;
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods){
    if (button == GLFW_MOUSE_BUTTON_RIGHT)
        cDelta.setRbtn(action == GLFW_PRESS);
    else if (button == GLFW_MOUSE_BUTTON_LEFT)
        cDelta.setLbtn(action == GLFW_PRESS);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset){
    char delta = yoffset;
    cDelta.setMouseWheel(delta);
}
#endif

//void mouseActions() {
//    double x, y;
//#ifdef _WIN32 
//    POINT p;
//    GetCursorPos(&p);
//    ScreenToClient(hWnd, &p);
//    x = p.x;
//    y = p.y;
//#else
//    glfwGetCursorPos(window, &x, &y);
//#endif
//    glm::vec2 scale = glm::vec2(x, y) / windowSize;
//    OGLobj->getMainModel()->cameraDetails->setPitch(scale.y * 70.0f - 30.f);
//    scale = cDelta.setPosition(x, y, cDelta.getLbtn() || cDelta.getRbtn());
////   scale = cDelta.setPosition(x, y, true);
//    if (scale.x != 0)
//        OGLobj->getMainModel()->cameraDetails->calculateAngleAroundPlayer((scale.x / abs(scale.x)) * -3.0);
//}

//HORIZONTAL SI


void mouseActions() {

    // Si el mouse no está habilitado o el menú está activo, salir de la función
    if (!mouseEnabled || menuActivo) {
        return;
    }
    double x, y;
#ifdef _WIN32 
    POINT p;
    GetCursorPos(&p);
    ScreenToClient(hWnd, &p);
    x = p.x;
    y = p.y;
#else
    glfwGetCursorPos(window, &x, &y);
#endif

    // Obtener el centro de la ventana
    int centerX = windowSize.x / 2.0;
    int centerY = windowSize.y / 2.0;

    // Calcular el desplazamiento del mouse desde el centro
    double deltaX = x - centerX;
    double deltaY = y - centerY;



    // Solo procesar si el mouse se ha movido significativamente
    if (abs(deltaX) > 0.1 || abs(deltaY) > 0.1) {
        Scenario* scenario = dynamic_cast<Scenario*>(OGLobj);
        if (!scenario) return;

        Model* player = scenario->getMainModel();

        // Factor de sensibilidad del mouse - puedes ajustar este valor
        float sensitivity = 0.1f;

        // Rotación horizontal (Yaw) - CORREGIDO: sin invertir
        float rotationAmount = -deltaX * sensitivity;
        float newRotationY = player->getNextRotY() + rotationAmount;
        player->setNextRotY(newRotationY);

        // Rotación vertical (Pitch) - CORREGIDO: quitado el signo negativo
        float pitchChange = deltaY * sensitivity; // Sin negativo para corrección
        float newPitch = player->cameraDetails->getPitch() + pitchChange;

        // Limitar el ángulo de pitch para evitar volteretas
        newPitch = glm::clamp(newPitch, -89.0f, 89.0f);
        player->cameraDetails->setPitch(newPitch);

        // Actualizar la cámara
        player->cameraDetails->CamaraUpdate(player->getNextRotY(), player->getNextTranslate());

         //Centrar el cursor nuevamente en la ventana
#ifdef _WIN32 
        POINT centerPoint = { static_cast<LONG>(centerX), static_cast<LONG>(centerY) };
        ClientToScreen(hWnd, &centerPoint);
        SetCursorPos(centerPoint.x, centerPoint.y);
#else
        glfwSetCursorPos(window, centerX, centerY);
#endif
    }
}




//void mouseActions() {
//    if (!mouseEnabled) return;
//
//    double xpos, ypos;
//#ifdef _WIN32
//    POINT p;
//    GetCursorPos(&p);
//    ScreenToClient(hWnd, &p);
//    xpos = p.x;
//    ypos = p.y;
//#else
//    glfwGetCursorPos(window, &xpos, &ypos);
//#endif
//
//    // Primer movimiento
//    if (firstMouse_cam) {
//        lastX_cam = xpos;
//        lastY_cam = ypos;
//        firstMouse_cam = false;
//    }
//
//    double offsetX = xpos - lastX_cam;
//    double offsetY = ypos - lastY_cam;
//
//    lastX_cam = xpos;
//    lastY_cam = ypos;
//
//    float sensitivity = 0.1f;
//    offsetX *= sensitivity;
//    offsetY *= sensitivity;
//
//    Scenario* scenario = dynamic_cast<Scenario*>(OGLobj);
//    if (!scenario) return;
//    Model* player = scenario->getMainModel();
//    if (!player) return;
//
//    // ✅ Movimiento horizontal libre como en el primer código
//    player->setNextRotY(player->getRotY() - offsetX);
//
//    // ✅ Movimiento vertical limitado
//    float newPitch = player->cameraDetails->getPitch() + offsetY;
//    newPitch = glm::clamp(newPitch, -89.0f, 89.0f);
//    player->cameraDetails->setPitch(newPitch);
//
//    // Actualizar cámara
//    player->cameraDetails->CamaraUpdate(player->getRotY(), player->getTranslate());
//}



















int isProgramRunning(void *ptr){
    double currentTime = get_nanos() / 1000000.0;
    gameTime.deltaTime =  currentTime - gameTime.lastTick; // ms
    gameTime.lastTick = currentTime;  // ms
    int flag = 1;
#ifndef _WIN32
    if (!renderiza){
        glfwSetKeyCallback(window, key_callback);
        glfwSetScrollCallback(window, scroll_callback);
        glfwSetInputMode(window, GLFW_STICKY_KEYS, GLFW_TRUE);
        glfwSetWindowSizeCallback(window, window_size_callback);
        glfwSetMouseButtonCallback(window, mouse_button_callback);
        lockCursor(true);
        renderiza = true;
    }
    flag = !glfwWindowShouldClose(window);
    if (flag)
        glfwPollEvents();
#else
    if (!renderiza){
        renderiza = true;
        lockCursor(true);
    }
    MSG &msg = *(MSG*)ptr;
    if (PeekMessage(&msg, 0, 0, 0, PM_REMOVE)) {
        flag = msg.message == WM_QUIT? 0 : 1;
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
#endif
    return flag;
}

void swapGLBuffers(){
#ifdef _WIN32
    SwapBuffers(dc);
#else
    glfwSwapBuffers(window);
#endif

}




//ZITOS
int finishProgram(void *ptr){
#ifdef _WIN32
    ShowCursor(TRUE); // Siemmostrar el cursor al salir
    MSG& msg = *(MSG*)ptr;
    return (int)msg.wParam;
#else
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL); // Restaurar cursor
    glfwTerminate();
    return 0;
#endif
}
//ZITOS


//        CONTROL DE XBOX
int gamePadEvents(GameActions *actions){
#ifdef _WIN32 
    if (!gamPad->IsConnected()) {
        return 0;
    }

    XINPUT_STATE state = gamPad->GetState();
    WORD buttons = state.Gamepad.wButtons;
    static WORD prevButtons = 0;           // Para detectar flancos (press una sola vez)
    static BYTE prevLT = 0, prevRT = 0;    // Triggers previo
    static double vibrateEndTime = 0.0;    // Tiempo para detener vibración
    const float DEADZONE_L = 0.20f;        // Deadzone stick izquierdo
    const float DEADZONE_R = 0.20f;        // Deadzone stick derecho
    const int TRIGGER_THRESHOLD = 30;      // Umbral para considerar gatillo presionado
    
    //  Detener vibración si expiró el tiempo
    double currentTime = get_nanos() / 1000000.0; // ms
    if (vibrateEndTime > 0.0 && currentTime >= vibrateEndTime) {
        gamPad->Vibrate(0, 0);
        vibrateEndTime = 0.0;
    }

    // ==========================================================
    //  MOVIMIENTO (Stick Izquierdo) -> WASD
    // ==========================================================
    float lx = state.Gamepad.sThumbLX / 32767.0f;
    float ly = state.Gamepad.sThumbLY / 32767.0f;
    if (fabs(lx) > DEADZONE_L) {
        actions->sideAdvance = (lx > 0 ? -1 : 1); // Derecha / Izquierda (invertido para coincidir con lógica)
    }
    if (fabs(ly) > DEADZONE_L) {
        actions->advance = (ly > 0 ? 1 : -1);     // Adelante / Atrás
    }

    // ==========================================================
    //  CÁMARA (Stick Derecho) -> Igual que el mouse
    // ==========================================================
    float rx = state.Gamepad.sThumbRX / 32767.0f;
    float ry = state.Gamepad.sThumbRY / 32767.0f;
    
    if (fabs(rx) > DEADZONE_R || fabs(ry) > DEADZONE_R) {
        Scenario* scenario = dynamic_cast<Scenario*>(OGLobj);
        if (scenario) {
            Model* player = scenario->getMainModel();
            
            // Sensibilidad del joystick - ajustable
            float sensitivity = 2.0f;
            
            // Rotación horizontal (Yaw) - igual que mouse
            if (fabs(rx) > DEADZONE_R) {
                float rotationAmount = -rx * sensitivity;
                float newRotationY = player->getNextRotY() + rotationAmount;
                player->setNextRotY(newRotationY);
            }
            
            // Rotación vertical (Pitch) - invertido para coincidir con mouse
            if (fabs(ry) > DEADZONE_R) {
                float pitchChange = -ry * sensitivity; // Negativo para invertir
                float newPitch = player->cameraDetails->getPitch() + pitchChange;
                
                // Limitar el ángulo de pitch
                newPitch = glm::clamp(newPitch, -89.0f, 89.0f);
                player->cameraDetails->setPitch(newPitch);
            }
            
            // Actualizar la cámara
            player->cameraDetails->CamaraUpdate(player->getNextRotY(), player->getNextTranslate());
        }
    }

    // ==========================================================
    //  TRIGGERS (Disparo / Primera persona)
    // ==========================================================
    BYTE lt = state.Gamepad.bLeftTrigger;
    BYTE rt = state.Gamepad.bRightTrigger;
    if (rt > TRIGGER_THRESHOLD && prevRT <= TRIGGER_THRESHOLD) {
        actions->fired = true; // Disparo (RT reemplaza click izquierdo)
        
        //  Vibración al disparar (100ms)
        gamPad->Vibrate(35000, 35000); // Vibración fuerte en ambos motores
        vibrateEndTime = currentTime + 150.0; // Detener después de 100ms
    }
    if (lt > TRIGGER_THRESHOLD && prevLT <= TRIGGER_THRESHOLD) {
        actions->firstPerson = true; // Alternar a primera persona (LT reemplaza getRbtn)
    }

    // ==========================================================
    //  BOTONES PRINCIPALES
    // ==========================================================
    // A -> Saltar
    if ((buttons & XINPUT_GAMEPAD_A) && !(prevButtons & XINPUT_GAMEPAD_A)) {
        if (*actions->jump == 0) *actions->jump = 20; // Emula Space
    }
    // B -> Enter (action en menú)
    if ((buttons & XINPUT_GAMEPAD_B) && !(prevButtons & XINPUT_GAMEPAD_B)) {
        actions->action = true; // Emula Enter
    }
    // X -> Escape (toggle menú)
    if ((buttons & XINPUT_GAMEPAD_X) && !(prevButtons & XINPUT_GAMEPAD_X)) {
        actions->menu = true; // Emula Escape
    }
    // Y -> Tecla E (recolectar arma / interactuar)
    if ((buttons & XINPUT_GAMEPAD_Y) && !(prevButtons & XINPUT_GAMEPAD_Y)) {
        actions->collectWeapon = true; // Emula tecla E
    }

    // ==========================================================
    //  CICLO DE ARMAS (LB / RB) - reemplaza One / Two / Three
    // ==========================================================
    static int currentWeapon = 1; // Pistola = 1, Escopeta = 2, AK = 3
    if ((buttons & XINPUT_GAMEPAD_RIGHT_SHOULDER) && !(prevButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER)) {
        currentWeapon++;
        if (currentWeapon > 3) currentWeapon = 1;
        actions->weaponSelected = currentWeapon;
        actions->weaponChanged = true;
    }
    if ((buttons & XINPUT_GAMEPAD_LEFT_SHOULDER) && !(prevButtons & XINPUT_GAMEPAD_LEFT_SHOULDER)) {
        currentWeapon--;
        if (currentWeapon < 1) currentWeapon = 3;
        actions->weaponSelected = currentWeapon;
        actions->weaponChanged = true;
    }

    // ==========================================================
    //  CRUCETA (D-PAD) - Menú y estadísticas
    // ==========================================================
    extern bool menuActivo; // usar estado global
    if (menuActivo) {
        // Solo navegar menú si está activo
        if ((buttons & XINPUT_GAMEPAD_DPAD_UP) && !(prevButtons & XINPUT_GAMEPAD_DPAD_UP)) {
            actions->menuUp = 1;
        }
        if ((buttons & XINPUT_GAMEPAD_DPAD_DOWN) && !(prevButtons & XINPUT_GAMEPAD_DPAD_DOWN)) {
            actions->menuDown = 1;
        }
    } else {
        // D-Pad Left -> tecla C (toggle HUD/hitbox stats)
        if ((buttons & XINPUT_GAMEPAD_DPAD_LEFT) && !(prevButtons & XINPUT_GAMEPAD_DPAD_LEFT)) {
            actions->displayHitboxStats = !actions->displayHitboxStats;
        }
    }

    // Guardar estados previos para detección de flancos
    prevButtons = buttons;
    prevLT = lt;
    prevRT = rt;

    return 1;
#else
    if (false)
        ERRORL("This should be the gamepad code", "GAMEPAD");
    return 0;
#endif
}

void updatePosCords(Texto* coordenadas) {
    wchar_t wCoordenadas[350] = { 0 };
	wchar_t componente[100] = { 0 };
	wcscpy_s(wCoordenadas, 350, L"X: ");
	swprintf(componente, 100, L"%f", OGLobj->getMainModel()->getTranslate()->x);
	wcscat_s(wCoordenadas, 350, componente);
	wcscat_s(wCoordenadas, 350, L" Y: ");
	swprintf(componente, 100, L"%f", OGLobj->getMainModel()->getTranslate()->y);
	wcscat_s(wCoordenadas, 350, componente);
	wcscat_s(wCoordenadas, 350, L" Z: ");
	swprintf(componente, 100, L"%f", OGLobj->getMainModel()->getTranslate()->z);
	wcscat_s(wCoordenadas, 350, componente);
	coordenadas->initTexto((WCHAR*)wCoordenadas);
}

void updateFPS(Texto* fps, int totFrames) {
    WCHAR conv[50] = { 0 };
    swprintf((wchar_t*)conv, 50, L"%d", totFrames);
    wcscat_s((wchar_t*)conv, 50, L" FPS");
    fps->initTexto(conv);
}

//  Actualizar texto del contador
void updateTimer(Texto* timerTexto, Scenario* scenario) {
    if (!timerTexto || !scenario) return;
    
    // Actualizar el tiempo del escenario
    scenario->updateTimer(gameTime.deltaTime);
    
    // Obtener tiempo restante en segundos
    double timeRemaining = scenario->getTimeRemaining();
    
    // Convertir a minutos y segundos
    int minutes = (int)(timeRemaining / 60.0);
    int seconds = (int)(timeRemaining) % 60;
    
    // Formatear como MM:SS
    WCHAR timeStr[50] = { 0 };
    swprintf(timeStr, 50, L"%02d:%02d", minutes, seconds);
    
    timerTexto->initTexto(timeStr);
}

//ZITOS
void updateVida(Texto* vidaTexto)
{
    if (!vidaTexto) return;

    Player& player = Player::getInstance();
    float vidaActual = player.getHealth();

    WCHAR conv[100] = { 0 };
    swprintf(conv, 100, L"Vida: %.1f", vidaActual);

    vidaTexto->initTexto(conv);
}

//ZITOS



void lockCursor(bool mouse){
    //ZITOS
#ifdef _WIN32
        if (mouseEnabled) {
            // Bloquea el mouse
            RECT rect;
            GetClientRect(hWnd, &rect);
            POINT ul = { rect.left, rect.top };
            POINT lr = { rect.right, rect.bottom };
            MapWindowPoints(hWnd, NULL, &ul, 1);
            MapWindowPoints(hWnd, NULL, &lr, 1);
            rect.left = ul.x; rect.top = ul.y; rect.right = lr.x; rect.bottom = lr.y;
            ClipCursor(&rect);
            ShowCursor(FALSE);
            firstMouse = mouse; // <-- importante para evitar saltos
        }
        else {
            // Libera el mouse
            ClipCursor(NULL);
            ShowCursor(TRUE);
        }
#else
// Para GLFW
    if (mouseEnabled) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }else{
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
#endif
    //ZITOS
}