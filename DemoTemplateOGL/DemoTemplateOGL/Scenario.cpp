#include "Scenario.h"
#include "Ammo.h"
#include "SpriteSec.h"
#include <cstdlib>  // Para std::rand() y std::srand()
#include <ctime>    // Para std::time()
#ifdef __linux__ 
#define ZeroMemory(x,y) memset(x,0,y)
#define wcscpy_s(x,y,z) wcscpy(x,z)
#define wcscat_s(x,y,z) wcscat(x,z)
#endif

Scenario::Scenario(Camera *cam) {
    glm::vec3 translate;
	glm::vec3 scale;
    Model* model = new Model("models/Cube/Cube.obj", cam);
	translate = glm::vec3(0.0f, 0.0f, 3.0f);
	scale = glm::vec3(0.25f, 0.25f, 0.25f);	// it's a bit too big for our scene, so scale it down
	model->setScale(&scale);
	model->setTranslate(&translate);
	model->setNextTranslate(&translate);
	InitGraph(model);
}
Scenario::Scenario(Model *camIni) {
    InitGraph(camIni);
}
void Scenario::InitGraph(Model *main) {
    glm::vec3 translate;
    glm::vec3 translate_2;
    glm::vec3 scale;
    glm::vec3 rotation;
    translate = glm::vec3(140.0f, 3.0f, -82.0f);
    float matAmbient[] = { 1,1,1,1 };
	float matDiff[] = { 1,1,1,1 };
	angulo = 0;
	camara = main;
	//creamos el objeto skydome
	sky = new SkyDome(32, 32, 20, (WCHAR*)L"skydome/nigth.jpg", main->cameraDetails);

    //sky_2 = new SkyDome(32, 32, 20, (WCHAR*)L"skydome/earth.jpg", main->cameraDetails);
    

    //translate = glm::vec3(40.0f, 11.0f, 20.0f);
    //translate_2 = glm::vec3(173.0f, 12.0f, 68.0f);

    //scale = glm::vec3(1.5f, 1.5f, 1.5f);


    //sky->setTranslate(&translate);


 
    //sky_2->setScale(&scale);
    sky->poner_bandera(true);


	//creamos el terreno
	terreno = new Terreno((WCHAR*)L"skydome/terreno.jpg", (WCHAR*)L"skydome/tex_terr_2.jpg", 400, 400, main->cameraDetails);
	water = new Water((WCHAR*)L"textures/terreno.bmp", (WCHAR*)L"textures/water.bmp", 150, 150, camara->cameraDetails);

    

    glm::vec3 translate_water = glm::vec3(133.0f, 7.0f, -70.0f);


	water->setTranslate(&translate_water);

    water->setRotX(180);
    water->setNextRotX(180);
    
	// load models
	// -----------
	ourModel.emplace_back(main);


	/*Model* model;*/
	//model = new Model("models/fogata/fogata.obj", main->cameraDetails);
	//translate = glm::vec3(0.0f, 10.0f, 25.0f);
	//model->setTranslate(&translate);
	//model->setNextTranslate(&translate);
	//rotation = glm::vec3(1.0f, 0.0f, 0.0f); //rotation X
	//model->setNextRotX(45); // 45� rotation
	//ourModel.emplace_back(model);



    //BALAS PARA LAS ARMAS

    Model* bala = new Ammo("models/bullet/bullet_9_mm.glb", main->cameraDetails);
    translate = glm::vec3(0.0f, terreno->Superficie(0.0f, 70.0f) + 5, 70.0f);
    scale = glm::vec3(0.10f, 0.10f, 0.10f);	// it's a bit too big for our scene, so scale it down
    bala->setTranslate(&translate);
    bala->setNextTranslate(&translate);
    bala->setScale(&scale);
    bala->setRotY(-90);
    bala->setNextRotY(-90);
    delete bala->getModelAttributes()->at(0).hitbox;
    bala->getModelAttributes()->at(0).hitbox = NULL;
    ourModel.emplace_back(bala);






    Model* barril;
    barril = new Model("models/barriles/barril.fbx", main->cameraDetails);
    translate = glm::vec3(-130.0f, 25.5f, -100.0f);
    //translate = glm::vec3(40.0f, 50.0f, 10.0f);
    barril->setTranslate(&translate);
    barril->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    scale = glm::vec3(1.0f, 1.0f, 1.0f);
    barril->setScale(&scale);
    barril->setNextRotX(-90); // 45� rotation
    ourModel.emplace_back(barril);






    
    



    //Model* p1;
    //p1 = new Model("models/ak47/rifle.fbx", main->cameraDetails);
    //translate = glm::vec3(-130.0f, 25.5f, -80.0f);
    ////translate = glm::vec3(40.0f, 50.0f, 10.0f);
    //p1->setTranslate(&translate);
    //p1->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    //scale = glm::vec3(.02f, .02f, .02f);  // Escala para FPS
    //p1->setScale(&scale);
    //p1->setNextRotX(-90); // 45� rotation
    //ourModel.emplace_back(p1);
    //
    //Model* p2;
    //p2 = new Model("models/pistola/Pistola.fbx", main->cameraDetails);
    //translate = glm::vec3(-130.0f, 25.5f, -70.0f);
    ////translate = glm::vec3(40.0f, 50.0f, 10.0f);
    //p2->setTranslate(&translate);
    //p2->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    //scale = glm::vec3(.2f, .2f, .2f);  // Escala para FPS
    //p2->setScale(&scale);
    //p2->setNextRotX(-90); // 45� rotation
    //ourModel.emplace_back(p2);



    Model* almacen_1;
    almacen_1 = new Model("models/almacen_1/ALMACEN_1.fbx", main->cameraDetails);
    translate = glm::vec3(-145.0f,25.5f, -115.0f);
    //translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    almacen_1->setTranslate(&translate);
    almacen_1->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    almacen_1->setNextRotY(90); // 45� rotation
    ourModel.emplace_back(almacen_1);

    delete almacen_1->getModelAttributes()->at(0).hitbox;
    almacen_1->getModelAttributes()->at(0).hitbox = NULL;

    //PAREDES DE EL ALMACEN

    //caja de colison vacia 
    almacen_1 = new CollitionBox(-134.0f, 25.5f, -115.12f, 5, 5, 5, main->cameraDetails);
    scale = glm::vec3(.05f, 2.0f, 2.9f);
    almacen_1->setNextTranslate(almacen_1->getTranslate());
    almacen_1->setScale(&scale);
    ourModel.emplace_back(almacen_1);


    almacen_1 = new CollitionBox(-155.8f, 25.5f, -115.12f, 5, 5, 5, main->cameraDetails);
    scale = glm::vec3(.05f, 2.0f, 2.9f);
    almacen_1->setNextTranslate(almacen_1->getTranslate());
    almacen_1->setScale(&scale);
    ourModel.emplace_back(almacen_1);


    almacen_1 = new CollitionBox(-144.9f, 25.5f, -129.12f, 5, 5, 5, main->cameraDetails);
    scale = glm::vec3(.05f, 2.0f, 2.0f);
    almacen_1->setNextTranslate(almacen_1->getTranslate());
    almacen_1->setRotY(90); // 45� rotation
    almacen_1->setNextRotY(90); // 45� rotation
    almacen_1->setScale(&scale);
    ourModel.emplace_back(almacen_1);

    almacen_1 = new CollitionBox(-153.0f, 25.5f, -100.9f, 5, 5, 5, main->cameraDetails);
    scale = glm::vec3(.05f, 2.0f, .4f);
    almacen_1->setNextTranslate(almacen_1->getTranslate());
    almacen_1->setRotY(90); // 45� rotation
    almacen_1->setNextRotY(90); // 45� rotation
    almacen_1->setScale(&scale);
    ourModel.emplace_back(almacen_1);

    almacen_1 = new CollitionBox(-136.8f, 25.9f, -100.9f, 5, 5, 5, main->cameraDetails);
    scale = glm::vec3(.03f, 2.0f, .4f);
    almacen_1->setNextTranslate(almacen_1->getTranslate());
    almacen_1->setRotY(90); // 45� rotation
    almacen_1->setNextRotY(90); // 45� rotation
    almacen_1->setScale(&scale);
    ourModel.emplace_back(almacen_1);


    //segundo piso
    //caminar en hitbox no esta implementada
    //almacen_1 = new CollitionBox(-149.68f, 29.5f, -123.38f, 5, 5, 5, main->cameraDetails);
    //scale = glm::vec3(.05f, 1.1f, 1.1f);
    //almacen_1->setRotZ(90); // 45� rotation
    //almacen_1->setNextRotZ(90); // 45� rotation
    //almacen_1->setNextTranslate(almacen_1->getTranslate());
    //almacen_1->setScale(&scale);
    //ourModel.emplace_back(almacen_1);

    //caja de colison vacia 





    //MODELO PARA LA LLAVE
    Model* barril_madera;
    barril_madera = new Model("models/barril/barril_madera.fbx", main->cameraDetails);
    barril_madera->name = "barril_madera";  // Asignar nombre para identificación
    translate = glm::vec3(-150.1f, 25.5f, -123.9f);
    //translate = glm::vec3(-20.0f, 0.0f, 170.0f);
    barril_madera->setTranslate(&translate);
    barril_madera->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    barril_madera->setNextRotX(-90); // 45� rotation
    scale = glm::vec3(2.10f, 2.10f, 2.10f);	// it's a bit too big for our scene, so scale it down
    barril_madera->setScale(&scale);
    barril_madera->setTranslate(&translate);
    ourModel.emplace_back(barril_madera);







    //--LUGARES DONDE ESTARAN LAS ARMAS--


    //_________ESCOPETA__________
    escopeta_spawn = new Model("models/camion/camion.fbx", main->cameraDetails);
    escopeta_spawn->name = "Escopeta_spawn";   // ← AQUI
    translate = glm::vec3(-153.0f, 24.5f, -79.0f);
    //translate = glm::vec3(-20.0f, 0.0f, 170.0f);
    escopeta_spawn->setTranslate(&translate);
    escopeta_spawn->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    escopeta_spawn->setNextRotY(90); // 45� rotation
    scale = glm::vec3(2.0f, 2.0f, 2.0f);	// it's a bit too big for our scene, so scale it down
    escopeta_spawn->setScale(&scale);

    ourModel.emplace_back(escopeta_spawn);




    //_________PISTOLA__________
    pistola_spawn = new Model("models/chevy_pop/Chevy_pop.fbx", main->cameraDetails);
    pistola_spawn->name = "Pistola_spawn";   // ← AQUI (CORREGIDO)
    translate = glm::vec3(70.0f, 9.0f, 60.0f);
    //translate = glm::vec3(0.0f, 10.0f, 25.0f);
    pistola_spawn->setTranslate(&translate);
    pistola_spawn->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    scale = glm::vec3(.25f, .25f, .25f);
    pistola_spawn->setScale(&scale);
    pistola_spawn->setNextRotX(0); // 45� rotation
    ourModel.emplace_back(pistola_spawn);




    //_________AK-47__________
    ak47_spawn = new Model("models/caja_municion/Caja_arma.obj", main->cameraDetails);
    ak47_spawn->name = "AK_spawn";   // ← AQUI (CORREGIDO)
    translate = glm::vec3(-136.6f, 26.0f, -121.9f);

    ak47_spawn->setTranslate(&translate);
    ak47_spawn->setNextTranslate(&translate);
    ak47_spawn->setRotY(90); // 45� rotation
    ak47_spawn->setNextRotY(90); // 45� rotation

    scale = glm::vec3(3.5f, 3.5f, 3.5f);	// it's a bit too big for our scene, so scale it down
    ak47_spawn->setScale(&scale);
    ak47_spawn->setTranslate(&translate);
    ourModel.emplace_back(ak47_spawn);



    //--LUGARES DONDE ESTARAN LAS ARMAS--









    Model* house;
    house = new Model("models/house/fbxHouse.fbx", main->cameraDetails);
    translate = glm::vec3(33.0f, 10.45f, 90.0f);
    //translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    house->setTranslate(&translate);
    house->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    house->setNextRotY(45); // 45� rotation
    scale = glm::vec3(45.0f, 45.0f, 45.0f);	// it's a bit too big for our scene, so scale it down
    house->setScale(&scale);
    house->setTranslate(&translate);
    ourModel.emplace_back(house);

    delete house->getModelAttributes()->at(0).hitbox;
    house->getModelAttributes()->at(0).hitbox = NULL;

    //ENEMIGOS

    //Model* zombie_1;
    //zombie_1 = new Model("models/zombie_1/zombie.fbx", main->cameraDetails);
    //translate = glm::vec3(-30.0f, terreno->Superficie(10.0f, 60.0f), 90.0f);
    ////translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    //zombie_1->setTranslate(&translate);
    //zombie_1->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    ///*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    //almacen_1->setScale(&scale);*/
    //zombie_1->setNextRotX(0); // 45� rotation
    //scale = glm::vec3(.0045f, .0045f, .0045f);	// it's a bit too big for our scene, so scale it down
    //zombie_1->setScale(&scale);
    //zombie_1->setTranslate(&translate);
    //ourModel.emplace_back(zombie_1);




    //Model* zombie_2;
    //zombie_2 = new Model("models/zombie_2/Zombie_2.fbx", main->cameraDetails);
    //translate = glm::vec3(-30.0f, terreno->Superficie(10.0f, 60.0f), 100.0f);
    ////translate = glm::vec3(20.0f, 100.0f, 100.0f);
    //zombie_2->setTranslate(&translate);
    //zombie_2->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    ///*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    //almacen_1->setScale(&scale);*/
    //zombie_2->setNextRotX(0); // 45� rotation
    //scale = glm::vec3(.02f, .02f, .02f);	// it's a bit too big for our scene, so scale it down
    ////scale = glm::vec3(1.0f, 1.0f, 1.0f);	// it's a bit too big for our scene, so scale it down
    //zombie_2->setScale(&scale);
    //zombie_2->setTranslate(&translate);
    //ourModel.emplace_back(zombie_2);


    //ENEMIGOS

    // 🧟 ==== INICIALIZACIÓN DEL SISTEMA DE ENEMIGOS ====
    // 🎮 Sistema de INSTANCIACIÓN: Similar a los billboards
    // 1️⃣ Se crea UN modelo base (prefab) oculto bajo el mapa (Y=-1000)
    // 2️⃣ Los clones comparten la geometría del prefab
    // 3️⃣ Solo se carga el modelo UNA VEZ desde disco
    // ⚡ Resultado: 95% menos memoria + hasta 4x más FPS
    
    enemyManager = new EnemyManager(main->cameraDetails, terreno, main);
    
    // 📦 Registrar prefabs de enemigos
    // ⚠️ IMPORTANTE: Descomenta AL MENOS UN prefab para tener enemigos
    
    
    EnemyPrefab zombie1Prefab;
    zombie1Prefab.modelPath = "models/zombie_1/Zombie_anim.fbx";
    zombie1Prefab.name = "zombie_1";
    zombie1Prefab.scale = glm::vec3(.00080f, .00080f, .00080f);
    zombie1Prefab.health = 100.0f;
    zombie1Prefab.moveSpeed = 10.0f;          // velocidad base
    zombie1Prefab.speedMultiplier = 1.0f;     // multiplicador (efectivo ≈ 32.4 u/s)
    zombie1Prefab.rotationX = 0.0f;


    
    //  CONFIGURAR RANGOS DE ANIMACIÓN 
    zombie1Prefab.idleRange = AnimationRange(0.0, 12.0);      // Frames de IDLE
    zombie1Prefab.walkRange = AnimationRange(13.0, 14.0);     // Frames de WALK
    zombie1Prefab.attackRange = AnimationRange(15.0, 24.0);  // Frames de ATTACK
    
    enemyManager->registerPrefab(zombie1Prefab);




    //  EJEMPLO: Cómo agregar un segundo tipo de enemigo
    //
    // EnemyPrefab zombie2Prefab;
    // zombie2Prefab.modelPath = "models/zombie_2/Zombie_2.fbx";
    // zombie2Prefab.name = "zombie_2";
    // zombie2Prefab.scale = glm::vec3(.02f, .02f, .02f);
    // zombie2Prefab.health = 150.0f;
    // zombie2Prefab.moveSpeed = 20.0f;            // velocidad base distinta
    // zombie2Prefab.speedMultiplier = 1.0f;       // multiplicador
    // zombie2Prefab.rotationX = 0.0f;
    //
    // //  Configurar animaciones (verifica frames en tu software 3D)
    // zombie2Prefab.idleRange = AnimationRange(0.0, 50.0);     // IDLE más corto
    // zombie2Prefab.walkRange = AnimationRange(51.0, 150.0);   // WALK rápido
    // zombie2Prefab.attackRange = AnimationRange(151.0, 220.0); // ATTACK
    //
    // enemyManager->registerPrefab(zombie2Prefab);
    
    //  Generar clones iniciales de enemigos
    // Este método crea 10 clones por cada prefab registrado
    // Si no hay prefabs registrados, no creará nada (mostrará WARNING)



    enemyManager->spawnEnemies();
    
    //INFO("Sistema de enemigos inicializado con éxito", "SCENARIO");
    // ==== FIN INICIALIZACIÓN ENEMIGOS ====


    // 🔫 ==== SISTEMA DE ARMAS EN PRIMERA PERSONA ====
    // Crear las 3 armas que seguirán al jugador
    
    pistola = new Model("models/pistola/Pistola.fbx", main->cameraDetails);
    translate = glm::vec3(0.0f, -1000.0f, 0.0f);  // Inicialmente fuera de vista
    pistola->setTranslate(&translate);
    pistola->setNextTranslate(&translate);
    pistola->setNextRotX(0);
    scale = glm::vec3(0.3f, 0.3f, 0.3f);  // Escala para FPS
    pistola->setScale(&scale);
    pistola->name = "pistola_fps";
    // Eliminar hitbox (no debe colisionar)
    if (pistola->getModelAttributes()->at(0).hitbox != nullptr) {
        delete pistola->getModelAttributes()->at(0).hitbox;
        pistola->getModelAttributes()->at(0).hitbox = nullptr;
    }
    pistola->ignoreAABB = true;
    ourModel.emplace_back(pistola);





    escopeta = new Model("models/Escopeta/M4.obj", main->cameraDetails);
    translate = glm::vec3(0.0f, -1000.0f, 0.0f);  // Inicialmente fuera de vista
    escopeta->setTranslate(&translate);
    escopeta->setNextTranslate(&translate);

    //escopeta->setRotX(90);   
    //escopeta->setNextRotZ(90);

    scale = glm::vec3(.8f, .8f, .8f);  // Escala para FPS
    escopeta->setScale(&scale);
    escopeta->name = "escopeta_fps";
    // Eliminar hitbox (no debe colisionar)
    if (escopeta->getModelAttributes()->at(0).hitbox != nullptr) {
        delete escopeta->getModelAttributes()->at(0).hitbox;
        escopeta->getModelAttributes()->at(0).hitbox = nullptr;
    }
    escopeta->ignoreAABB = true;
    ourModel.emplace_back(escopeta);





    ak47 = new Model("models/ak47/rifle.obj", main->cameraDetails);
    translate = glm::vec3(0.0f, -1000.0f, 0.0f);  // Inicialmente fuera de vista
    ak47->setTranslate(&translate);
    ak47->setNextTranslate(&translate);
    
    scale = glm::vec3(.02f, .02f, .02f);  // Escala para FPS
    ak47->setScale(&scale);
    ak47->name = "ak47_fps";
    // Eliminar hitbox (no debe colisionar)
    if (ak47->getModelAttributes()->at(0).hitbox != nullptr) {
        delete ak47->getModelAttributes()->at(0).hitbox;
        ak47->getModelAttributes()->at(0).hitbox = nullptr;
    }
    ak47->ignoreAABB = true;
    ourModel.emplace_back(ak47);
    
    // Inicializar sin armas (el jugador debe recogerlas)
    currentWeapon = 0;  // 0 = Sin arma
    pistolUnlocked = false;
    escopetaUnlocked = false;
    ak47Unlocked = false;
    showCollectPrompt = false;
    // ==== FIN SISTEMA DE ARMAS ====











    // ==== SISTEMA DE CONTADOR DE TIEMPO ====
    initTimer(5.0);  // Inicializar con 10 minutos 
    // ==== FIN SISTEMA DE CONTADOR ====





















    Model* arbol;
    arbol = new Model("models/Arbol/ARBOL.fbx", main->cameraDetails);
    translate = glm::vec3(-40.0f, terreno->Superficie(10.0f, 60.0f), 100.0f);
    //translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    arbol->setTranslate(&translate);
    arbol->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    //arbol->setNextRotY(0); // 45� rotation
    //arbol->setNextRotZ(0); // 45� rotation
    arbol->setNextRotX(75); // 45� rotation
    scale = glm::vec3(.005f, .005f, .005f);	// it's a bit too big for our scene, so scale it down
    arbol->setScale(&scale);
    arbol->setTranslate(&translate);
    ourModel.emplace_back(arbol);



    Model* caja_madera;
    caja_madera = new Model("models/cajas_madera/cajas_1.fbx", main->cameraDetails);
    translate = glm::vec3(-121.0f, 25.5f, -113.0f);
    //translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    caja_madera->setTranslate(&translate);
    caja_madera->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    //arbol->setNextRotY(0); // 45� rotation
    //arbol->setNextRotZ(0); // 45� rotation
    caja_madera->setNextRotX(-90); // 45� rotation
    scale = glm::vec3(.05f, .05f, .05f);	// it's a bit too big for our scene, so scale it down
    caja_madera->setScale(&scale);
    caja_madera->setTranslate(&translate);
    ourModel.emplace_back(caja_madera);




    Model* aguila;
    aguila = new Model("models/Aguila/Aguila.fbx", main->cameraDetails);
    aguila->name = "aguila";
    translate = glm::vec3(136.0f, 21.5f, 145.0f);
    //translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    aguila->setTranslate(&translate);
    aguila->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    //arbol->setNextRotY(0); // 45� rotation
    //arbol->setNextRotZ(0); // 45� rotation
    //aguila->setNextRotX(-90); // 45� rotation
    scale = glm::vec3(.06f, .06f, .06f);	// it's a bit too big for our scene, so scale it down
    aguila->setScale(&scale);
    aguila->setTranslate(&translate);
    ourModel.emplace_back(aguila);


    Model* mesa;
    mesa = new Model("models/mesa/mesa.fbx", main->cameraDetails);
    translate = glm::vec3(136.0f, 11.5f, 145.0f);
    //translate = glm::vec3(-80.0f, 3.0f, 60.0f);
    mesa->setTranslate(&translate);
    mesa->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    //arbol->setNextRotY(0); // 45� rotation
    //arbol->setNextRotZ(0); // 45� rotation
    mesa->setNextRotX(-90); // 45� rotation
    scale = glm::vec3(3.0f, 3.0f, 3.0f);	// it's a bit too big for our scene, so scale it down
    mesa->setScale(&scale);
    mesa->setTranslate(&translate);
    ourModel.emplace_back(mesa);








    Model* fuente;
    fuente = new Model("models/fuente/fbxFountain.fbx", main->cameraDetails);
    fuente->name = "fuente";   // ← AQUI
    translate = glm::vec3(124.0f,11.30f , 159.0f);
    //translate = glm::vec3(-20.0f, 0.0f, 170.0f);
    fuente->setTranslate(&translate);
    fuente->setNextTranslate(&translate);
    rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    /*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    almacen_1->setScale(&scale);*/
    fuente->setNextRotX(0); // 45� rotation
    scale = glm::vec3(3.10f, 3.10f, 3.10f);	// it's a bit too big for our scene, so scale it down
    fuente->setScale(&scale);
    fuente->setTranslate(&translate);
    ourModel.emplace_back(fuente);



    Model* botiquin;
    botiquin = new Model("models/botiquin/Botiquin.fbx", main->cameraDetails);
    botiquin->name = "botiquin";
    translate = glm::vec3(-115.0f, 26.4f, -126.0f);
    botiquin->setTranslate(&translate);
    botiquin->setNextTranslate(&translate);
    botiquin->setNextRotX(0);
    ourModel.emplace_back(botiquin);

    //  Sistema de spawn aleatorio: Cada botiquín tiene 5 posibles ubicaciones
    struct CuracionSpawn {
        float x[5], y[5], z[5];  // 5 posibles ubicaciones por botiquín
    };

    //  Definir 5 ubicaciones posibles para cada uno de los 8 botiquines
    CuracionSpawn spawnsAleatorios[8] = {
        // Botiquín 1 - 5 posibles ubicaciones
        {{148, 145, 150, 142, 151}, {12.4, 12.5, 12.3, 12.6, 12.2}, {138, 140, 135, 142, 136}},
        
        // Botiquín 2 - 5 posibles ubicaciones
        {{39, 42, 36, 41, 38}, {10.3, 10.4, 10.2, 10.5, 10.1}, {162, 165, 160, 168, 159}},
        
        // Botiquín 3 - 5 posibles ubicaciones
        {{18, 20, 15, 22, 16}, {10.5, 10.6, 10.4, 10.7, 10.3}, {109, 112, 107, 115, 105}},
        
        // Botiquín 4 - 5 posibles ubicaciones
        {{25, 28, 22, 30, 24}, {11, 11.1, 10.9, 11.2, 10.8}, {97, 100, 95, 102, 94}},
        
        // Botiquín 5 - 5 posibles ubicaciones
        {{64, 67, 62, 69, 61}, {10.4, 10.5, 10.3, 10.6, 10.2}, {63, 66, 60, 68, 59}},
        
        // Botiquín 6 - 5 posibles ubicaciones
        {{85, 88, 82, 90, 83}, {9.9, 10.0, 9.8, 10.1, 9.7}, {-40, -37, -43, -35, -45}},
        
        // Botiquín 7 - 5 posibles ubicaciones
        {{-155, -152, -158, -150, -157}, {26, 26.1, 25.9, 26.2, 25.8}, {-64, -61, -67, -59, -69}},
        
        // Botiquín 8 - 5 posibles ubicaciones
        {{-160, -157, -163, -155, -162}, {26.4, 26.5, 26.3, 26.6, 26.2}, {-105, -102, -108, -100, -110}}
    };

    //  Generar seed aleatorio basado en tiempo
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    //  Para cada botiquín, elegir una ubicación aleatoria de las 5 posibles
    for (int i = 0; i < 8; i++) {
        // Generar número aleatorio entre 0 y 4 (para elegir entre las 5 ubicaciones)
        int randomIndex = std::rand() % 5;
        
        // Obtener la ubicación aleatoria seleccionada
        glm::vec3 pos(
            spawnsAleatorios[i].x[randomIndex],
            spawnsAleatorios[i].y[randomIndex],
            spawnsAleatorios[i].z[randomIndex]
        );

        ModelAttributes cloneAttr;
        cloneAttr.setTranslate(&pos);
        cloneAttr.setNextTranslate(&pos);

        // Crear hitbox para ese clon
        Model* hitbox = CollitionBox::GenerateAABB(
            pos,
            botiquin->AABBsize,
            main->cameraDetails
        );

        hitbox->setTranslate(&pos);
        hitbox->setNextTranslate(&pos);
        cloneAttr.hitbox = hitbox;

        // Añadir el clone con ubicación aleatoria
        botiquin->getModelAttributes()->push_back(cloneAttr);
    }



    ////caja de colison vacia 
    //fuente = new CollitionBox(70.0f, 9.0f, 60.0f, 5, 5, 5, main->cameraDetails);
    //scale = glm::vec3(1.0f, 1.0f, 1.0f);
    //fuente->setNextTranslate(fuente->getTranslate());
    //fuente->setScale(&scale);
    //ourModel.emplace_back(fuente);
    ////caja de colison vacia 







    //----------------SALIDA----------------//
    Model* MURO_FINAL;
    MURO_FINAL = new Model("models/Puerta_muro/muro.fbx", main->cameraDetails);
    MURO_FINAL->name = "final";   // ← AQUI
    translate = glm::vec3(-171.35f, 9.0f, 172.5f);
    //translate = glm::vec3(-20.0f, 0.0f, 170.0f);
    MURO_FINAL->setTranslate(&translate);
    MURO_FINAL->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    scale = glm::vec3(0.015f, 0.018f, 0.018f);
    MURO_FINAL->setScale(&scale);
    MURO_FINAL->setNextRotY(-35); // 45� rotation
    //scale = glm::vec3(2.10f, 2.10f, 2.10f);	// it's a bit too big for our scene, so scale it down
    //barril_madera->setScale(&scale);
    //barril_madera->setTranslate(&translate);
    ourModel.emplace_back(MURO_FINAL);


    Model* pared_muro;
    pared_muro = new Model("models/pared_muro/pared_new.fbx", main->cameraDetails);
    translate = glm::vec3(-138.0f, 9.0f, 196.0f);
    //translate = glm::vec3(-20.0f, 0.0f, 170.0f);
    pared_muro->setTranslate(&translate);
    pared_muro->setNextTranslate(&translate);

    scale = glm::vec3(.150f,.150f, .150f);
    pared_muro->setScale(&scale);
    pared_muro->setNextRotX(-90); 
    pared_muro->setNextRotZ(-35); 

    ourModel.emplace_back(pared_muro);
    ModelAttributes m;
    ModelAttributes clon;
    for (int i = 0; i < 8;i++) {
        if (i == 4) {
            
            translate.x -= 7.5;
            translate.z -= 5.9;
            continue;
        }

        translate.x -= 6.6;
        translate.z -= 4.6;

        clon.setTranslate(&translate);
        clon.setNextTranslate(&translate);
        clon.setScale(&scale);

        clon.setNextRotX(-90);
        clon.setRotX(-90);

        clon.setNextRotZ(-35);
        clon.setRotZ(-35);

        Model *hitbox = CollitionBox::GenerateAABB(clon.translate, pared_muro->AABBsize, main->cameraDetails);
        hitbox->setTranslate(&clon.translate);
        hitbox->setNextTranslate(&clon.translate);
        hitbox->setScale(&scale);


        hitbox->setNextRotX(-90);
        hitbox->setRotX(-90);

        hitbox->setNextRotZ(-35);
        hitbox->setRotZ(-35);

        clon.hitbox = hitbox;
        pared_muro->getModelAttributes()->push_back(clon);


    }
    




    //Model* cerca;
    //cerca = new Model("models/Cerca/muro.obj", main->cameraDetails);
    //translate = glm::vec3(-71.0f, 9.3f, 197.0f);
    ////translate = glm::vec3(-20.0f, 0.0f, 170.0f);
    //cerca->setTranslate(&translate);
    //cerca->setNextTranslate(&translate);
    //rotation = glm::vec3(0.0f, 0.0f, 0.0f); //rotation X
    ///*scale = glm::vec3(1.0f, 1.0f, 1.0f);
    //almacen_1->setScale(&scale);*/
    //cerca->setNextRotY(90); // 45� rotation
    //scale = glm::vec3(1.2f, 1.2f, 1.2f);	// it's a bit too big for our scene, so scale it down
    //cerca->setScale(&scale);
    //cerca->setTranslate(&translate);
    //ourModel.emplace_back(cerca);







	//Model *pez = new Model("models/pez/pez.obj", main->cameraDetails);
	//translate = glm::vec3(0.0f, terreno->Superficie(0.0f, 50.0f), 50.0f);
	//pez->setNextTranslate(&translate);
	//pez->setTranslate(&translate);
	//ourModel.emplace_back(pez);
	//ModelAttributes m;
	//m.setTranslate(&translate);
	//m.setNextTranslate(&translate);
	//m.translate.x = 5;
	//model = CollitionBox::GenerateAABB(m.translate, pez->AABBsize, main->cameraDetails);
	//model->setTranslate(&m.translate);
	//model->setNextTranslate(&m.translate);
	//m.hitbox = model;
	//pez->getModelAttributes()->push_back(m);
	//m.setTranslate(&translate);
	//m.setNextTranslate(&translate);
	//m.translate.x = 10;
	//model = CollitionBox::GenerateAABB(m.translate, pez->AABBsize, main->cameraDetails);
	//model->setTranslate(&m.translate);
	//model->setNextTranslate(&m.translate);
	//m.hitbox = model; // Le decimos al ultimo ModelAttribute que tiene un hitbox asignado
	//pez->getModelAttributes()->push_back(m);

	//model = new Model("models/dancing_vampire/dancing_vampire.dae", main->cameraDetails);
	//translate = glm::vec3(0.0f, terreno->Superficie(0.0f, 60.0f), 60.0f);
	//scale = glm::vec3(0.02f, 0.02f, 0.02f);	// it's a bit too big for our scene, so scale it down
	//model->setTranslate(&translate);
	//model->setNextTranslate(&translate);
	//model->setScale(&scale);
	//model->setNextRotY(90);
	//ourModel.emplace_back(model);
	//try{
	//	std::vector<Animation> animations = Animation::loadAllAnimations("models/dancing_vampire/dancing_vampire.dae", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
	//	std::vector<Animation> animation = Animation::loadAllAnimations("models/dancing_vampire/dancing_vampire.dae", model->GetBoneInfoMap(), model->getBonesInfo(), model->GetBoneCount());
	//	std::move(animation.begin(), animation.end(), std::back_inserter(animations));
	//	for (Animation animation : animations)
	//		model->setAnimator(Animator(animation));
	//	model->setAnimation(1);
	//}catch(...){
	//	ERRORL("Could not load animation!", "ANIMACION");
	//}

	//Model* silly = new Model("models/Silly_Dancing/Silly_Dancing.fbx", main->cameraDetails);
	//translate = glm::vec3(10.0f, terreno->Superficie(10.0f, 60.0f) , 60.0f);
	//scale = glm::vec3(0.02f, 0.02f, 0.02f);	// it's a bit too big for our scene, so scale it down
	//silly->setTranslate(&translate);
	//silly->setNextTranslate(&translate);
	//silly->setScale(&scale);
	//silly->setNextRotY(180);
	//ourModel.emplace_back(silly);
	//try{
	//	std::vector<Animation> animations = Animation::loadAllAnimations("models/Silly_Dancing/Silly_Dancing.fbx", silly->GetBoneInfoMap(), silly->getBonesInfo(), silly->GetBoneCount());
	//	for (Animation animation : animations)
	//		silly->setAnimator(Animator(animation));
	//	silly->setAnimation(0);
	//}catch(...){
	//	ERRORL("Could not load animation!", "ANIMACION");
	//}
	//m.setTranslate(&translate);
	//m.setNextTranslate(&translate);
	//m.translate.x += 10;
	//m.setScale(&scale);
	//m.setNextRotY(180);
	//m.setRotY(180);
	//model = CollitionBox::GenerateAABB(m.translate, silly->AABBsize, main->cameraDetails);
	//model->setTranslate(&m.translate);
	//model->setNextTranslate(&m.translate);
	//model->setScale(&scale);
	//model->setNextRotY(180);
	//model->setRotY(180);
	//m.hitbox = model; // Le decimos al ultimo ModelAttribute que tiene un hitbox asignado
	//silly->getModelAttributes()->push_back(m);
	//// Import model and clone with bones and animations
	//model = new Model("models/Silly_Dancing/Silly_Dancing.fbx", main->cameraDetails);
	//translate = glm::vec3(30.0f, terreno->Superficie(30.0f, 60.0f) , 60.0f);
	//scale = glm::vec3(0.02f, 0.02f, 0.02f);	// it's a bit too big for our scene, so scale it down
	//model->name = "Silly_Dancing1";
	//model->setTranslate(&translate);
	//model->setNextTranslate(&translate);
	//model->setScale(&scale);
	//model->setNextRotY(180);
	//ourModel.emplace_back(model);
    
	//// Para clonar la animacion se eliminan los huesos del modelo actual y se copian los modelos y animators
	//model->GetBoneInfoMap()->clear();
	//model->getBonesInfo()->clear();
	//*model->GetBoneInfoMap() = *silly->GetBoneInfoMap();
	//*model->getBonesInfo() = *silly->getBonesInfo();
	//model->setAnimator(silly->getAnimator());




	//	model = new Model("models/IronMan.obj", main->cameraDetails);
//	translate = glm::vec3(0.0f, 20.0f, 30.0f);
//	scale = glm::vec3(0.025f, 0.025f, 0.025f);	// it's a bit too big for our scene, so scale it down
//	model->setScale(&scale);
//	model->setTranslate(&translate);
//	ourModel.emplace_back(model);




	//model = new Model("models/backpack/backpack.obj", main->cameraDetails, false, false);
	//translate = glm::vec3(20.0f, terreno->Superficie(20.0f, 0.0f) + 2, 0.0f);
	//scale = glm::vec3(1.0f, 1.0f, 1.0f);	// it's a bit too big for our scene, so scale it down
	//model->setTranslate(&translate);
	//model->setNextTranslate(&translate);
	//model->setScale(&scale);
	//ourModel.emplace_back(model);
	//model->lightColor = glm::vec3(10,0,0);
	//model = new CollitionBox(60.0f, 15.0f, 10.0f, 10, 10, 10, main->cameraDetails);
	//scale = glm::vec3(1.0f, 1.0f, 1.0f);	// it's a bit too big for our scene, so scale it down
	//model->setNextTranslate(model->getTranslate());
	//model->setScale(&scale);
	//ourModel.emplace_back(model);
	

	inicializaBillboards();
	//std::wstring prueba(L"Esta es una prueba");
	//ourText.emplace_back(new Texto(prueba, 20, 0, 0, SCR_HEIGHT, 0, camara));


	//  Inicializar icono del arma (manos por defecto - sin arma)
	weaponIcon = new Billboard2D((WCHAR*)L"billboards/manos.png", 6, 6, 1750, 100, 0, camara->cameraDetails);
	scale = glm::vec3(100.0f, 100.0f, 0.0f);	// it's a bit too big for our scene, so scale it down
	weaponIcon->setScale(&scale);
	billBoard2D.emplace_back(weaponIcon);
	// El icono se actualizará cuando se recoja un arma



    contador = new Billboard2D((WCHAR*)L"Textures/contador.png", 6, 6, 950, 100, 0, camara->cameraDetails);
    scale = glm::vec3(360.0f, 200.0f, 0.0f);	// it's a bit too big for our scene, so scale it down
    contador->setScale(&scale);
    billBoard2D.emplace_back(contador);


    //Aviso = new Billboard2D((WCHAR*)L"Textures/presion.png", 6, 6, 775, 300, 0, camara->cameraDetails); //LAPTOP
    Aviso = new Billboard2D((WCHAR*)L"Textures/presion.png", 6, 6, 950, 300, 0, camara->cameraDetails);
    scale = glm::vec3(700.0f, 150.0f, 0.0f);	// it's a bit too big for our scene, so scale it down
    Aviso->setScale(&scale);
    billBoard2D.emplace_back(Aviso);


    Aviso_ins = new Billboard2D((WCHAR*)L"Textures/Instrucciones.png", 4, 4, 375, 950, 0, camara->cameraDetails);
    scale = glm::vec3(605.0f, 115.0f, 0.0f);	// it's a bit too big for our scene, so scale it down
    Aviso_ins->setScale(&scale);
    billBoard2D.emplace_back(Aviso_ins);
    
    //  Sistema de efecto de daño (overlay rojo pantalla completa)
    damageOverlay = new Billboard2D((WCHAR*)L"Textures/damage_red.png", 6, 6, 960, 540, 0, camara->cameraDetails);
    scale = glm::vec3(1920.0f, 1080.0f, 0.0f);  // Pantalla completa
    damageOverlay->setScale(&scale);
    // Crear shader personalizado para el overlay con soporte de opacidad
    damageShader = new Shader("shaders/text_shader.vs", "shaders/damage_overlay.fs");
    damageOverlay->gpuDemo = damageShader;  // Asignar el shader personalizado
    damageOverlay->setDefaultShader(true);
    // NO agregamos al vector billBoard2D para controlarlo manualmente
    // billBoard2D.emplace_back(damageOverlay);
    damageEffectActive = false;
    damageEffectTimer = 0.0;
    
    //  Inicializar animación circular del águila
    eagleAngle = 0.0f;
    eagleCenter = glm::vec3(136.0f, 21.5f, 145.0f);  // Posición inicial del águila
    eagleRadius = 15.0f;      // Radio de 15 unidades
    eagleSpeed = 30.0f;       // 30 grados por segundo (12 segundos por vuelta completa)
    eagleHeight = 21.5f;      // Altura constante de vuelo
}

//arboles


void Scenario::inicializaBillboards() {
	float ye = terreno->Superficie(0, 0);
	//billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/Arbol.png", 6, 6, 0, ye - 1, 0, camara->cameraDetails));

    //cerca

    

    // Carga la textura una sola vez
    WCHAR* arbolTex = (WCHAR*)L"billboards/Arbol.png";



    // Estructura para almacenar los datos de cada billboard
    struct BillboardData {
        float x, y, z;
        float width, height;
    };

    // Lista completa de billboards
    BillboardData arboles[] = {
        // Sección 1
        {125, 12, 32, 6, 6},{135, 12, 25, 6, 6},{120, 12, 37, 6, 6},
        {192, 12, 18, 6, 6},{195, 12, 22, 6, 6},{194, 12, 35, 6, 6},{192, 12, 40, 6, 6},
        {180, 12, 35, 6, 6},{185, 12, 35, 6, 6},{183, 12, 31, 6, 6},{188, 12, 26, 6, 6},
        {190, 12, 31, 6, 6},{171, 12, 31, 6, 6},{171, 12, 25, 6, 6},{179, 12, 23, 6, 6},
        {182, 12, 30, 6, 6},{199, 12, 15, 6, 6},{188, 12, 47, 6, 6},{178, 12, 38, 6, 6},
        {168, 12, 36, 6, 6},{159, 12, 29, 6, 6},{165, 12, 21, 6, 6},{196, 12, 49, 6, 6},
        {185, 12, 41, 6, 6},{124, 12, 23, 6, 6},{110, 12, 21, 6, 6},{111, 12, 34, 6, 6},
        {102, 12, 29, 6, 6},{95, 12, 13, 6, 6},{120, 12, 15, 6, 6},{108, 12, 2, 6, 6},
        {196, 12, 61, 6, 6},{195, 12, 68, 6, 6},{189, 12, 77, 6, 6},{193, 12, 86, 6, 6},
        {185, 12, 105, 6, 6},{177, 13, 108, 6, 6},{178, 12, 121, 6, 6},{189, 12, 126, 6, 6},
        {152, 14, 109, 6, 6},{191, 12, 57, 6, 6},{189, 12, 66, 6, 6},{194, 12, 96, 6, 6},
        {194, 12, 112, 6, 6},{177, 13, 113, 6, 6},{183, 12, 92, 6, 6},{196, 12, 74, 6, 6},
        {183, 12, 82, 6, 6},{187, 12, 71, 6, 6},{197, 12, 91, 6, 6},{193, 12, 102, 6, 6},
        {174, 13, 98, 6, 6},{129, 12, 24, 6, 6},{117, 12, 21, 6, 6},{112, 12, 27, 6, 6},
        {112, 12, 11, 6, 6},{105, 12, 13, 6, 6},{98, 12, 20, 6, 6},{99, 12, 2, 6, 6},
        {91, 12, 1, 6, 6},{86, 12, -11, 6, 6},{81, 12, -28, 6, 6},

        // Sección 2
        {145, 14, 117, 6, 6},{167, 13, 112, 6, 6},{105, 15, 118, 6, 6},{112, 14, 101, 6, 6},
        {131, 14, 106, 6, 6},{120, 14, 107, 6, 6},{115, 14, 112, 6, 6},{140, 14, 108, 6, 6},
        {155, 14, 118, 6, 6},{102, 14, 105, 6, 6},{108, 14, 93, 6, 6},{125, 14, 97, 6, 6},
        {133, 14, 110, 6, 6},{159, 14, 118, 6, 6},{145, 14, 111, 6, 6},{118, 14, 101, 6, 6},
        {123, 14, 117, 6, 6},{158, 14, 104, 6, 6},{95, 14, 118, 6, 6},{119, 14, 118, 6, 6},
        {135, 14, 119, 6, 6},{118, 14, 94, 6, 6},{93, 14, 98, 6, 6},{90, 14, 107, 6, 6},
        {86, 14, 115, 6, 6},{86, 14, 127, 6, 6},{93, 14, 123, 6, 6},{97, 14, 89, 6, 6},
        {98, 14, 149, 6, 6},{102, 14, 143, 6, 6},{104, 14, 134, 6, 6},{92, 14, 139, 6, 6},
        {95, 14, 130, 6, 6},{99, 14, 97, 6, 6},{79, 14, 123, 6, 6},{88, 14, 139, 6, 6},
        {107, 15, 106, 6, 6},{101, 15, 124, 6, 6},{128, 15, 118, 6, 6},{107, 15, 127, 6, 6},

        // Sección 3
        {57, 12, 198, 6, 6},{54, 12, 190, 6, 6},{48, 12, 179, 6, 6},{38, 12, 168, 6, 6},
        {24, 12, 161, 6, 6},{6, 12, 160, 6, 6},{-18, 12, 169, 6, 6},{-7, 12, 158, 6, 6},
        {59, 12, 194, 6, 6},{-53, 12, 181, 6, 6},{-41, 12, 169, 6, 6},{-27, 12, 158, 6, 6},
        {-17, 12, 165, 6, 6},{-6, 12, 171, 6, 6},{5, 12, 179, 6, 6},{23, 12, 184, 6, 6},
        {42, 12, 185, 6, 6},{-54, 12, 196, 6, 6},{-52, 12, 190, 6, 6},{-42, 12, 193, 6, 6},
        {-39, 12, 180, 6, 6},{-30, 12, 172, 6, 6},{-26, 12, 183, 6, 6},{-28, 12, 192, 6, 6},
        {-20, 12, 186, 6, 6},{-14, 12, 181, 6, 6},{-8, 12, 190, 6, 6},{-1, 12, 196, 6, 6},
        {10, 12, 193, 6, 6},{12, 12, 180, 6, 6},{5, 12, 169, 6, 6},{-6, 12, 164, 6, 6},
        {-28, 12, 165, 6, 6},{-12, 12, 181, 6, 6},{49, 12, 194, 6, 6},{39, 12, 193, 6, 6},
        {34, 12, 186, 6, 6},{38, 12, 179, 6, 6},{30, 12, 171, 6, 6},{22, 12, 170, 6, 6},
        {14, 12, 166, 6, 6},{29, 12, 184, 6, 6},{21, 12, 192, 6, 6},{14, 12, 186, 6, 6},
        {21, 12, 172, 6, 6},{15, 12, 164, 6, 6},{-3, 12, 177, 6, 6},{-17, 12, 193, 6, 6},
        {-22, 12, 175, 6, 6},{-46, 12, 179, 6, 6},{63, 12, 196, 6, 6},{29, 12, 193, 6, 6},
        {13, 12, 174, 6, 6},{7, 12, 186, 6, 6},{-3, 12, 185, 6, 6},{-14, 12, 173, 6, 6},
        {-32, 12, 179, 6, 6},{-36, 12, 189, 6, 6},{-45, 12, 185, 6, 6},{-36, 12, 196, 6, 6},
        {-36, 12, 159, 6, 6},{-14, 12, 154, 6, 6},{47, 12, 187, 6, 6},{26, 12, 177, 6, 6},
        {18, 12, 178, 6, 6},{0, 12, 163, 6, 6},{30, 12, 161, 6, 6},{42, 12, 197, 6, 6},
        {33, 12, 197, 6, 6},{24, 12, 197, 6, 6},{16, 12, 197, 6, 6},{6, 12, 197, 6, 6},
        {2, 12, 191, 6, 6}
    };




    Billboard* arbol = new Billboard((WCHAR*)L"billboards/Arbol.png", 6, 6, 120, 12, 30, camara->cameraDetails);

    billBoard.emplace_back(arbol);


    // --- Añadir las transformaciones de cada árbol ---
    ModelAttributes mAttr;

    for (auto& b : arboles) {
        glm::vec3 pos(b.x, b.y, b.z);
        mAttr.setTranslate(&pos);
        arbol->getModelAttributes()->push_back(mAttr);
    }





    

    //struct Curacion {
    //    float x, y, z;
    //    float width, height;
    //};


    //BillboardData curaciones[] = {
    //    // Sección 1
    //    {148, 12.4, 138, 2, 2},{39, 10.3, 162, 2, 2},{18, 10.5, 109, 2, 2},{25, 11, 97, 2, 2},{64, 10.4, 63, 2, 2},
    //    {85, 9.9, -40, 2, 2},{-155, 26, -64, 2, 2},{-160, 26.4, -105, 2, 2}
    //};

    //Billboard* venda = new Billboard((WCHAR*)L"billboards/vendas.png", 2, 2, -115.0f, 26.4f, -126.0f, camara->cameraDetails);
    //
    //billBoard.emplace_back(venda);

    //ModelAttributes mAttr_c;

    //for (auto& b : curaciones) {
    //    glm::vec3 pos(b.x, b.y, b.z);
    //    mAttr_c.setTranslate(&pos);
    //    venda->getModelAttributes()->push_back(mAttr_c);
    //}



    //Crear los billboards de forma iterativa
    //for (auto& b : arboles) {
    //    billBoard.emplace_back(new Billboard(arbolTex, b.width, b.height, b.x, b.y, b.z, camara->cameraDetails));
    //}
    




    //billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/cerca_n.png", 6, 6, -101, 9, 185, camara->cameraDetails));
    //agregar variable para que no use lo de girar
    
    //billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/cerca.png", 6, 6, -101, 9, 195, camara->cameraDetails));


    //billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/Arbol.png", 6, 6, 3, ye - 1, 0, camara->cameraDetails));


	ye = terreno->Superficie(-9, -15);
	//billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/CAMINAR/caminar.png", 8, 8, -9, ye - 1, -15, camara->cameraDetails));
	//billBoard.emplace_back(new Billboard((WCHAR*)L"billboards/Arbol3.png", 8, 8, -9, ye - 1, -15, camara->cameraDetails));

	BillboardAnimation *billBoardAnimated = new BillboardAnimation();
	ye = terreno->Superficie(5, -5);
	/*for (int frameArbol = 1; frameArbol < 5; frameArbol++){
		wchar_t textura[50] = {L"billboards/CAMINAR/caminar"};
		if (frameArbol != 1){
			wchar_t convert[25];
			swprintf(convert, 25, L"%d", frameArbol);
			wcscat_s(textura, 50, convert);
		}
		wcscat_s(textura, 50, L".png");
		billBoardAnimated->pushFrame(new Billboard((WCHAR*)textura, 6, 6, 5, ye - 1, -5, camara->cameraDetails));		
	}*/
	billBoardAnim.emplace_back(billBoardAnimated);




    //animacionsp *anim = new animacionsp();
    //ye = terreno->Superficie(5, -5);
    //for (int frameArbol = 1; frameArbol < 5; frameArbol++) {
    //    wchar_t textura[50] = { L"billboards/CAMINAR/caminar" };
    //    if (frameArbol != 1) {
    //        wchar_t convert[25];
    //        swprintf(convert, 25, L"%d", frameArbol);
    //        wcscat_s(textura, 50, convert);
    //    }
    //    wcscat_s(textura, 50, L".png");
    //    anim->pushFrame(new Billboard((WCHAR*)textura, 6, 6, 5, ye - 1, -5, camara->cameraDetails));
    //}
    //billBoardAnim.emplace_back(anim);



    //ZITOS PRACTICA
    // Crear animación del árbol
    // Crear animación del árbol


}

	//el metodo render toma el dispositivo sobre el cual va a dibujar
	//y hace su tarea ya conocida
Scene* Scenario::Render() {
	//borramos el biffer de color y el z para el control de profundidad a la 
	//hora del render a nivel pixel.
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
//	glClearColor(255.0f, 255.0f, 255.0f, 255.0f);

	if (this->animacion > 10) { // Timer se ejecuta cada 1000/30 = 33.333 ms
		for (BillboardAnimation *b : billBoardAnim){
			b->nextAnimation();
		}
		this->animacion = 0;
	} else {
		animacion = animacion + (1 * gameTime.deltaTime/100);
	}
	// Decimos que dibuje la media esfera
	sky->Draw();
    //sky_2->Draw();
	// Ahora el terreno
	terreno->Draw();
	water->Draw();
	// Dibujamos cada billboard que este cargado en el arreglo de billboards.
	for (int i = 0; i < billBoard.size(); i++)
		billBoard[i]->Draw();
	for (int i = 0; i < billBoardAnim.size(); i++)
		billBoardAnim[i]->Draw();


    //aviso de presionar e
	//  Solo renderizar HUD si está visible (no menú activo)
	if (showHUD) {
		for (int i = 0; i < billBoard2D.size(); i++) {
			// Solo mostrar el aviso si showCollectPrompt está activo
			if (billBoard2D[i] == Aviso && !showCollectPrompt) {
				continue;  // Saltar el aviso si no hay colisión con arma
			}
			billBoard2D[i]->Draw();
		}
	}
	// Dibujamos cada modelo que este cargado en nuestro arreglo de modelos
	for (int i = 0; i < ourModel.size(); i++) {
			ourModel[i]->Draw();
	}
	
	//  Renderizar todos los enemigos
	if (enemyManager != nullptr) {
		enemyManager->drawEnemies();
	}
	
	//  Solo renderizar textos si el HUD está visible
	if (showHUD) {
		for (int i = 0; i < ourText.size(); i++) {
			ourText[i]->Draw();
		}
	}
	
    //PANTALLA ROJA DE DAÑOOOOOOOOOO
    // 
    // 
	//  Renderizar overlay de daño al final (encima de todo)
	if (damageEffectActive && damageOverlay) {
		// Calcular alpha basado en el tiempo transcurrido (fade out)
		float fadeAlpha = 1.0f - (float)(damageEffectTimer / DAMAGE_EFFECT_DURATION);
		if (fadeAlpha > 0.0f) {
			// Aplicar opacidad usando shader personalizado
			float finalAlpha = DAMAGE_OVERLAY_OPACITY * fadeAlpha;
			
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			
			// Usar shader personalizado con uniform de opacidad
			damageShader->use();
			damageShader->setFloat("alphaMultiplier", finalAlpha);
			damageOverlay->prepShader(*damageShader, 0);
			damageShader->setInt("tsexture_diffuse1", 0);
			damageOverlay->Draw(*damageShader);
			
			damageShader->desuse();
			glDisable(GL_BLEND);
		}
	}
		// Le decimos a winapi que haga el update en la ventana



	return this;
}
	
std::vector<Model*> *Scenario::getLoadedModels() {
	return &ourModel;
}
std::vector<Billboard*> *Scenario::getLoadedBillboards() {
	return &billBoard;
}
std::vector<Billboard2D*> *Scenario::getLoadedBillboards2D(){
	return &billBoard2D;
}
std::vector<Texto*> *Scenario::getLoadedText(){
	return &ourText;
}
std::vector<BillboardAnimation*> *Scenario::getLoadedBillboardsAnimation(){
	return &billBoardAnim;
}

Model* Scenario::getMainModel() {
	return this->camara;
}
void Scenario::setMainModel(Model* mainModel){
	this->camara = mainModel;
}
float Scenario::getAngulo() {
	return this->angulo;
}
void Scenario::setAngulo(float angulo) {
	this->angulo = angulo;
}
SkyDome* Scenario::getSky() {
	return sky;
}
Terreno* Scenario::getTerreno() {
	return terreno;
}

void Scenario::replaceSky(SkyDome* newSky){
    if (newSky == NULL) return;
    if (sky != NULL){
        delete sky;
    }
    sky = newSky;
    sky->poner_bandera(true);
}

//  Sobrescribir update() para incluir actualización de enemigos
int Scenario::update() {
	// Actualizar enemigos primero
	if (enemyManager != nullptr) {
		enemyManager->updateEnemies(gameTime.deltaTime);
		enemyManager->reloadEnemies(gameTime.deltaTime);
	}
	
	//  Actualizar posición del arma activa
	updateWeaponPosition();
	
	//  Actualizar efecto de daño
	if (damageEffectActive) {
		damageEffectTimer += gameTime.deltaTime;
		if (damageEffectTimer >= DAMAGE_EFFECT_DURATION) {
			damageEffectActive = false;
			damageEffectTimer = 0.0;
		}
	}
	
	//  Animación de rotación constante para botiquines
	for (Model* model : ourModel) {
		if (model->name == "botiquin" || model->name == "fuente") {
			// Rotar en Y a velocidad constante (90 grados por segundo)
			float rotationSpeed = 90.0f * (gameTime.deltaTime / 1000.0f);
			for (int j = 0; j < model->getModelAttributes()->size(); j++) {
				float currentRotY = model->getRotY(j);
				float newRotY = currentRotY + rotationSpeed;
				if (newRotY >= 360.0f) newRotY -= 360.0f;
				model->setRotY(newRotY, j);
				model->setNextRotY(newRotY, j);
			}
		}
	}
	
	//  Animación circular para el águila (vuelo en círculos)
	for (Model* model : ourModel) {
		if (model->name == "aguila") {
			// Actualizar ángulo (velocidad angular * deltaTime)
			eagleAngle += eagleSpeed * (gameTime.deltaTime / 1000.0f);
			if (eagleAngle >= 360.0f) eagleAngle -= 360.0f;
			
			// Convertir ángulo a radianes
			float angleRad = glm::radians(eagleAngle);
			
			// Calcular nueva posición en el círculo
			float newX = eagleCenter.x + eagleRadius * cos(angleRad);
			float newZ = eagleCenter.z + eagleRadius * sin(angleRad);
			glm::vec3 newPosition(newX, eagleHeight, newZ);
			
			// Actualizar posición del águila
			model->setTranslate(&newPosition);
			model->setNextTranslate(&newPosition);
			
			// Calcular la dirección del movimiento (tangente al círculo)
			// La velocidad tangencial es perpendicular al radio
			float nextAngleRad = angleRad + glm::radians(1.0f);  // Pequeño incremento
			float nextX = eagleCenter.x + eagleRadius * cos(nextAngleRad);
			float nextZ = eagleCenter.z + eagleRadius * sin(nextAngleRad);
			
			// Vector de dirección (hacia donde se mueve)
			glm::vec3 direction = glm::normalize(glm::vec3(nextX - newX, 0.0f, nextZ - newZ));
			
			// Calcular el ángulo de rotación Y basado en la dirección
			// atan2 nos da el ángulo en radianes, lo convertimos a grados
			float lookAngle = glm::degrees(atan2(direction.x, direction.z));
			lookAngle += 180;
			
			// Ajustar para que el frente del modelo apunte correctamente
			// Prueba diferentes offsets si el modelo sigue mirando de lado:
			// lookAngle += 0;    // Si el modelo ya está bien orientado
			// lookAngle += 90;   // Si el modelo mira 90° a la derecha
			// lookAngle += 180;  // Si el modelo mira hacia atrás
			// lookAngle += 270;  // Si el modelo mira 90° a la izquierda
			
			for (int j = 0; j < model->getModelAttributes()->size(); j++) {
				model->setRotY(lookAngle, j);
				model->setNextRotY(lookAngle, j);
			}
		}
	}
	
	// Ejecutar la lógica base de actualización (copiada de Scene)
	float angulo = getAngulo() + 1.5 * gameTime.deltaTime / 100;
	angulo = angulo >= 360 ? angulo - 360.0 : angulo;
	setAngulo(angulo);
	getSky()->setRotY(angulo);
	Model* camara = getMainModel();
	
	for (int i = 0; i < getLoadedModels()->size(); i++) {
		auto it = getLoadedModels()->begin() + i;
		Model* collider = NULL, * model = *it;
		for (int j = 0; j < model->getModelAttributes()->size(); j++) {
			int idxCollider = -1;
			bool objInMovement = (*model->getNextTranslate(j)) != (*model->getTranslate(j));
			glm::vec3& posM = objInMovement ? *model->getNextTranslate(j) : *model->getTranslate(j);
			glm::vec3 ejeColision = glm::vec3(0);
			bool isPrincipal = model == camara;
			float terrainY = getTerreno()->Superficie(posM.x, posM.z);
			ModelCollider mcollider = model->update(terrainY, *getLoadedModels(), ejeColision, isPrincipal, j);
			if (mcollider.model != NULL) {
				collider = (Model*)mcollider.model;
				idxCollider = mcollider.attrIdx;
			}
			if (model->name.compare("bullet_9_mm") == 0) {
                if (mcollider.model != NULL) {
                    // Impacto con estructura/objeto con hitbox: mantener bala visible
                    ModelAttributes& bulletAttr = model->getModelAttributes()->at(j);
                    if (bulletAttr.hit == false) {
                        bulletAttr.hit = true;
                    }
                    // No eliminar la bala por impacto a estructura
                    mcollider.hitGround = false;
                }
				else {
					//  Verificar si impactó a un enemigo (cuando no hay hitbox de colisión)
					ModelAttributes& bulletAttr = model->getModelAttributes()->at(j);
					mcollider.hitGround = handleBulletMiss(bulletAttr) || mcollider.hitGround;
                    if (mcollider.hitGround && bulletAttr.hit == false) {
                        bulletAttr.hit = true;
                        mcollider.hitGround = false;
                    }
				}
                if (mcollider.hitGround) {
                    removeCollideModel(model, j);
                    j--;
                }
			}
            if (collider != NULL && collider->name.compare("botiquin") == 0 && isPrincipal) {
                    if (ejeColision.x == 1 || ejeColision.y == 1 ){
                        Player& player = Player::getInstance();
                        player.takehealth(25.0f);
                        
                        if (removeCollideModel(collider, idxCollider))
                            i--;
                    }
            }
            if (collider != NULL && collider->name.compare("fuente") == 0 && isPrincipal) {
                if (ejeColision.x == 1 || ejeColision.y == 1) {
                    Player& player = Player::getInstance();
                    player.takehealth(25.0f);

                }
            }
            


            //  Detección de victoria - Solo mostrar aviso, activar con E en DemoTemplateOGL.cpp
            // (La lógica de victoria está en checkInput cuando se presiona E)
            

            //AQUI SE PONEN AVISOS Y COLISIONES
            //  Detección de spawns de armas y barril de llave
            if (collider != NULL && isPrincipal) {
                bool isWeaponSpawn = false;
                
                if (collider->name.compare("Pistola_spawn") == 0) {
                    isWeaponSpawn = true;
                    showCollectPrompt = true;  // Mostrar aviso
                } else if (collider->name.compare("Escopeta_spawn") == 0) {
                    isWeaponSpawn = true;
                    showCollectPrompt = true;
                } else if (collider->name.compare("AK_spawn") == 0) {
                    isWeaponSpawn = true;
                    showCollectPrompt = true;
                } else if (collider->name.compare("barril_madera") == 0) {
                    isWeaponSpawn = true;
                    showCollectPrompt = true;  // Mostrar aviso para la llave
                }
                else if (collider->name.compare("final") == 0) {
                    isWeaponSpawn = true;
                    showCollectPrompt = true;  // Mostrar aviso para el final
                }
                

                
                
                // Si no hay colisión, ocultar aviso
                if (!isWeaponSpawn && showCollectPrompt) {
                    showCollectPrompt = false;
                }
            } else if (isPrincipal && showCollectPrompt) {
                // Si el jugador no colisiona con nada, ocultar aviso
                showCollectPrompt = false;
            }
            
			if (j < 0) j = 0;
		}
		if (i < 0) i = 0;
	}
	
    
	// Actualizar la cámara
	camara->cameraDetails->CamaraUpdate(camara->getRotY(), camara->getTranslate());
	return -1;
}


//MANEJAR DIFERENTES TIPOS DE ARMAS

//  Ocultar elementos del HUD cuando el juego termina
void Scenario::hideGameHUD() {
	// Buscar y eliminar del vector billBoard2D: contador, Aviso_ins, weaponIcon
	for (int i = billBoard2D.size() - 1; i >= 0; i--) {
		if (billBoard2D[i] == contador || 
		    billBoard2D[i] == Aviso_ins || 
		    billBoard2D[i] == weaponIcon) {
			billBoard2D.erase(billBoard2D.begin() + i);
		}
	}
	
	// Eliminar textos de timer y vida del vector ourText
	for (int i = ourText.size() - 1; i >= 0; i--) {
		if (ourText[i]->name == "Timer" || ourText[i]->name == "Vida") {
			ourText.erase(ourText.begin() + i);
		}
	}
}

//  Manejar balas que no impactaron objetos (verificar colisión con enemigos)
bool Scenario::handleBulletMiss(ModelAttributes& bulletAttr) {
    bool hitEnemy = false;
    if (enemyManager != nullptr && bulletAttr.hit != true) {
		glm::vec3 bulletDir = glm::normalize(bulletAttr.forward);
		//  Usar el daño de la bala (asignado según el arma)
		float damage = bulletAttr.damage > 0.0f ? bulletAttr.damage : 25.0f;
		hitEnemy = enemyManager->checkBulletCollision(
			bulletAttr.origin, bulletDir, damage);
		
		if (hitEnemy) {
			//  La bala impactó a un enemigo (daño ya aplicado en checkBulletCollision)
			//INFO("Bala impactó a un enemigo!", "ENEMY_HIT");
		}
	}
    return hitEnemy;
}

//LOGICA PARA EL ARMA COMO FPS 
// Actualizar posición del arma activa (seguir al jugador)
void Scenario::updateWeaponPosition() {
	Model* player = getMainModel();
	if (!player) return;

    // Ocultar armas en tercera persona (solo visibles en primera persona)
    bool isFirstPerson = player->cameraDetails->getFirstPerson();
    glm::vec3 hidePos(0.0f, -1000.0f, 0.0f);
    if (isFirstPerson) {
        if (pistola) { pistola->setTranslate(&hidePos); pistola->setNextTranslate(&hidePos); }
        if (escopeta) { escopeta->setTranslate(&hidePos); escopeta->setNextTranslate(&hidePos); }
        if (ak47)    { ak47->setTranslate(&hidePos);    ak47->setNextTranslate(&hidePos); }
        return;
    }

    glm::vec3 playerPos = *player->getNextTranslate();
    glm::vec3 frontRaw = player->cameraDetails->getFront();
    // Rotar 90 grados alrededor del eje Y para corregir dirección
    // Invertir Y para que el arma siga correctamente el movimiento vertical
    glm::vec3 playerFront = glm::vec3(frontRaw.z, -frontRaw.y, -frontRaw.x);
    glm::vec3 playerRight = glm::normalize(glm::cross(playerFront, glm::vec3(0, 1, 0)));
    
    float playerRotY = player->getRotY();
    

    // Offsets ajustados para centrar frente al jugador
    float forwardOffset = 1.2f;   // distancia hacia adelante
    float rightOffset = 0.0f;     // ligero desplazamiento a la derecha (positivo = derecha)
    //float upOffset = 1.2f;       // ajuste vertical
    float upOffset = -.8f;       // ajuste vertical

    glm::vec3 weaponPos = playerPos;
    weaponPos += playerFront * forwardOffset;
    weaponPos += playerRight * rightOffset;
    //weaponPos.y += player->cameraDetails->getCharacterHeight() / 2.0f + upOffset;
    weaponPos.y += player->cameraDetails->getCharacterHeight() + upOffset;

    // hidePos definido arriba

    switch(currentWeapon) {
        case 0: // Sin arma - ocultar todas
            pistola->setTranslate(&hidePos);
            pistola->setNextTranslate(&hidePos);
            escopeta->setTranslate(&hidePos);
            escopeta->setNextTranslate(&hidePos);
            ak47->setTranslate(&hidePos);
            ak47->setNextTranslate(&hidePos);
            break;
        case 1: // Pistola
            pistola->setTranslate(&weaponPos);
            pistola->setNextTranslate(&weaponPos);
            pistola->setRotY(playerRotY + 180.0f);
            pistola->setNextRotY(playerRotY + 180.0f);



            escopeta->setTranslate(&hidePos);
            escopeta->setNextTranslate(&hidePos);
            ak47->setTranslate(&hidePos);
            ak47->setNextTranslate(&hidePos);
            break;
        case 2: // Escopeta
            escopeta->setTranslate(&weaponPos);
            escopeta->setNextTranslate(&weaponPos);


            escopeta->setRotY(playerRotY + 180.0f);
            escopeta->setNextRotY(playerRotY + 180.0f);  



            pistola->setTranslate(&hidePos);
            pistola->setNextTranslate(&hidePos);
            ak47->setTranslate(&hidePos);
            ak47->setNextTranslate(&hidePos);

            break;
        case 3: // AK47

            ak47->setTranslate(&weaponPos);
            ak47->setNextTranslate(&weaponPos);
            ak47->setRotY(playerRotY + 0.0f);
            ak47->setNextRotY(playerRotY + .0f);



            pistola->setTranslate(&hidePos);
            pistola->setNextTranslate(&hidePos);
            escopeta->setTranslate(&hidePos);
            escopeta->setNextTranslate(&hidePos);
            break;
    }
}

//  Activar efecto de pantalla roja cuando recibe daño
void Scenario::triggerDamageEffect() {
    damageEffectActive = true;
    damageEffectTimer = 0.0;
}

//  Cambiar de arma
void Scenario::switchWeapon(int weaponNumber) {
	// Verificar que el arma esté desbloqueada antes de cambiar
	if (weaponNumber >= 1 && weaponNumber <= 3) {
		bool canSwitch = false;
		
		if (weaponNumber == 1 && pistolUnlocked) canSwitch = true;
		else if (weaponNumber == 2 && escopetaUnlocked) canSwitch = true;
		else if (weaponNumber == 3 && ak47Unlocked) canSwitch = true;
		
		if (canSwitch) {
			currentWeapon = weaponNumber;
			updateWeaponIcon();  // Actualizar icono del HUD
			//INFO("Arma cambiada a: " + std::to_string(weaponNumber), "WEAPON_SYSTEM");
		}
	}
}

//  Actualizar icono del arma en el HUD
void Scenario::updateWeaponIcon() {
	if (!weaponIcon) return;
	
	// Buscar el índice del weaponIcon en billBoard2D
	int iconIndex = -1;
	for (int i = 0; i < billBoard2D.size(); i++) {
		if (billBoard2D[i] == weaponIcon) {
			iconIndex = i;
			break;
		}
	}
	
	// Eliminar el billboard anterior
	if (iconIndex != -1) {
		delete weaponIcon;
		billBoard2D.erase(billBoard2D.begin() + iconIndex);
		weaponIcon = nullptr;
	}
	
	// Si no hay arma activa (currentWeapon == 0), no mostrar icono
	if (currentWeapon == 0) {
		return;
	}
	
	// Cambiar la textura según el arma actual
	WCHAR* iconPath = nullptr;
	switch(currentWeapon) {
		case 1: // Pistola
			iconPath = (WCHAR*)L"billboards/Deagle.png";
			break;
		case 2: // Escopeta
			iconPath = (WCHAR*)L"billboards/escopeta.png";
			break;
		case 3: // AK47
			iconPath = (WCHAR*)L"billboards/AK-47.png";
			break;
		default:
			return;  // No crear icono si el arma no es válida
	}
	
	// Crear nuevo billboard con la textura correcta
	weaponIcon = new Billboard2D(iconPath, 200, 6, 1400, 100, 0, camara->cameraDetails);
	glm::vec3 scale(200.0f, 100.0f, 0.0f);
	weaponIcon->setScale(&scale);
	billBoard2D.push_back(weaponIcon);
}

//  Obtener daño del arma actual
float Scenario::getCurrentWeaponDamage() const {
	switch(currentWeapon) {
		case 1: return getPistolDamage();     // 20 daño
		case 2: return getEscopetaDamage();   // 50 daño
		case 3: return getAK47Damage();       // 35 daño
		default: return 0.0f;  // Sin arma = sin daño
	}
}









//  ==== IMPLEMENTACIÓN DEL SISTEMA DE CONTADOR ====

// Inicializar el contador con minutos
void Scenario::initTimer(double minutes) {
	initialTime = minutes * 60.0;  // Convertir minutos a segundos
	timeRemaining = initialTime;
	timerActive = true;
	lastTimerUpdate = 0.0;
}

// Actualizar el contador (llamar en cada frame)
void Scenario::updateTimer(double deltaTime) {
	if (!timerActive || timeRemaining <= 0.0) return;
	
	timeRemaining -= deltaTime / 1000.0;  // deltaTime está en milisegundos
	
	if (timeRemaining < 0.0) {
		timeRemaining = 0.0;
		timerActive = false;  // Detener cuando llegue a 0
		// Aquí puedes agregar lógica cuando el tiempo se acabe
		//INFO("¡Tiempo agotado!", "TIMER");
	}
}

// Cambiar el tiempo del contador
void Scenario::setTimerMinutes(double minutes) {
	initialTime = minutes * 60.0;
	timeRemaining = initialTime;
	timerActive = true;
}

// ==== FIN IMPLEMENTACIÓN CONTADOR ====

Scenario::~Scenario() {
	//  Limpiar sistema de enemigos
	if (this->enemyManager != NULL) {
		delete this->enemyManager;
		this->enemyManager = NULL;
	}
	
	//  Liberar shader de daño
	if (this->damageShader != NULL) {
		delete this->damageShader;
		this->damageShader = NULL;
	}
	
	if (this->sky != NULL) {
		delete this->sky;
		this->sky = NULL;
	}
	if (this->terreno != NULL) {
		delete this->terreno;
		this->terreno = NULL;
	}
	if (billBoard.size() > 0)
		for (int i = 0; i < billBoard.size(); i++)
			delete billBoard[i];
	if (billBoardAnim.size() > 0)
		for (int i = 0; i < billBoardAnim.size(); i++)
			delete billBoardAnim[i];
	if (billBoard2D.size() > 0)
		for (int i = 0; i < billBoard2D.size(); i++)
			delete billBoard2D[i];
	this->billBoard.clear();
	if (ourText.size() > 0)
		for (int i = 0; i < ourText.size(); i++)
			if (!(ourText[i]->name.compare("FPSCounter") || ourText[i]->name.compare("Coordenadas")))
				delete ourText[i];
	this->ourText.clear();
	if (ourModel.size() > 0)
		for (int i = 0; i < ourModel.size(); i++)
			if (ourModel[i] != camara)
			delete ourModel[i];
	this->ourModel.clear();
}
