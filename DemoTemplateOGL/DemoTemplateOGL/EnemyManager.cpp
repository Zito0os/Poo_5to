#include "EnemyManager.h"
#include "SharedVariables.h"
#include <algorithm>
#include <random>
#include <ctime>

//  Constructor
//ESTE ARCHIVO MANEJA LA INSTANCIACIÓN DE ENEMIGOS Y SU GESTIÓN
EnemyManager::EnemyManager(Camera* camera, Terreno* terrain, Model* player)
    : gameCamera(camera),
    gameTerrain(terrain),
    playerModel(player),
    respawnTimer(0.0f),
    RESPAWN_INTERVAL(20000.0f),  // 60 segundos en milisegundos
    MAX_ACTIVE_ENEMIES(20),
    CLONES_PER_PREFAB(10),
    SPAWN_SPACING(10.0f),
    totalSpawned(0),
    totalKilled(0)
{
    //INFO(" EnemyManager inicializado con sistema de INSTANCIACIÓN", "ENEMY_MANAGER");
    //INFO(" Sistema similar a billboards:", "ENEMY_MANAGER");
    //INFO("   1️⃣ Se crea UN modelo base (prefab) oculto bajo el mapa (Y=-1000)", "ENEMY_MANAGER");
    //INFO("   2️⃣ Los clones INSTANCIAN ese modelo (comparten geometría)", "ENEMY_MANAGER");
    //INFO("   3️⃣ Cada clon solo tiene posición/rotación única", "ENEMY_MANAGER");
    //INFO("    Optimización: Solo se carga el modelo UNA VEZ desde disco", "ENEMY_MANAGER");
}

//  Destructor
EnemyManager::~EnemyManager() {
    //INFO(" Limpiando EnemyManager...", "ENEMY_MANAGER");

    // Limpiar prefabs (modelos base que permanecen toda la ejecución)
    //INFO("   Eliminando " + std::to_string(enemyPrefabs.size()) + " prefabs base...", "ENEMY_MANAGER");
    for (Enemy* prefab : enemyPrefabs) {
        if (prefab) delete prefab;
    }
    enemyPrefabs.clear();

    // Limpiar enemigos activos (clones instanciados)
    //INFO("   Eliminando " + std::to_string(activeEnemies.size()) + " clones activos...", "ENEMY_MANAGER");
    for (Enemy* enemy : activeEnemies) {
        //        if (enemy) delete enemy;
    }
    activeEnemies.clear();

    //INFO(" EnemyManager destruido. Estadísticas:", "ENEMY_MANAGER");
    //INFO("   Total spawneado: " + std::to_string(totalSpawned), "ENEMY_MANAGER");
    //INFO("   Total eliminado: " + std::to_string(totalKilled), "ENEMY_MANAGER");
}

//  Registrar un prefab (MODELO BASE OCULTO - como los billboards)
void EnemyManager::registerPrefab(const EnemyPrefab& prefab) {
    //  Crear enemigo base OCULTO debajo del mapa (Y = -1000)
    // Este es el ÚNICO modelo que se carga desde disco
    // Similar a: Billboard* arbol = new Billboard(...);
    glm::vec3 basePos = glm::vec3(0.0f, 0.0f, 0.0f);  // Oculto bajo el terreno
    Enemy* enemyPrefab = new Enemy(prefab.modelPath, basePos, gameCamera,
        prefab.health, prefab.moveSpeed);

    // Configurar propiedades del prefab
    enemyPrefab->name = prefab.name + "_PREFAB_BASE";
    glm::vec3 scale = prefab.scale;
    enemyPrefab->setScale(&scale);
    enemyPrefab->setRotX(prefab.rotationX);
    enemyPrefab->setNextRotX(prefab.rotationX);
    enemyPrefab->setSpeedMultiplier(prefab.speedMultiplier);


    
    //  Configurar rangos de animación
    if (prefab.idleRange.endFrame > prefab.idleRange.startFrame) {
        enemyPrefab->setIdleAnimationRange(prefab.idleRange.startFrame, prefab.idleRange.endFrame);
    }
    if (prefab.walkRange.endFrame > prefab.walkRange.startFrame) {
        enemyPrefab->setWalkAnimationRange(prefab.walkRange.startFrame, prefab.walkRange.endFrame);
    }
    if (prefab.attackRange.endFrame > prefab.attackRange.startFrame) {
        enemyPrefab->setAttackAnimationRange(prefab.attackRange.startFrame, prefab.attackRange.endFrame);
    }

    //  Desactivar completamente el prefab (NO renderizar, NO colisiones)
    enemyPrefab->ignoreAABB = true;
    enemyPrefab->setActive(true);

    // Eliminar hitbox del prefab (no la necesita)
    if (enemyPrefab->getModelAttributes()->at(0).hitbox != nullptr) {
        


        delete (Model*)enemyPrefab->getModelAttributes()->at(0).hitbox;
        enemyPrefab->getModelAttributes()->at(0).hitbox = nullptr;
    }

    enemyPrefabs.push_back(enemyPrefab);

    //INFO(" Prefab base creado (oculto bajo mapa): " + prefab.name + 
    //     " - Este modelo permanecerá toda la ejecución", "ENEMY_MANAGER");
    activeEnemies.push_back(enemyPrefab);
}

//  Generar todos los enemigos iniciales
void EnemyManager::spawnEnemies() {
    if (enemyPrefabs.empty()) {
        WARNING("No hay prefabs registrados para generar enemigos", "ENEMY_MANAGER");
        return;
    }

    // Generar clones para cada prefab
    for (int i = 0; i < enemyPrefabs.size(); i++) {
        createClonesFromPrefab(i, CLONES_PER_PREFAB);
    }

    //INFO("Spawn inicial completado. Enemigos activos: " + 
    //     std::to_string(activeEnemies.size()), "ENEMY_MANAGER");
}

//  Crear clones INSTANCIADOS desde un prefab 
void EnemyManager::createClonesFromPrefab(int prefabIndex, int count) {
    if (prefabIndex < 0 || prefabIndex >= enemyPrefabs.size()) {
        return;
    }

    Enemy* prefab = enemyPrefabs[prefabIndex];
    
    // ============================================================
    //  UBICACIONES DE SPAWN - MODIFICAR AQUÍ LAS 4 POSICIONES
    // ============================================================
    // Cada ubicación spawneará 5 zombies con separación automática
    glm::vec3 spawnLocations[4] = {
        glm::vec3(-150.0f, 0.0f, -120.0f),  //  Ubicación 1: Cerca del almacén
        glm::vec3(78.0f, 0.0f, -88.5f),      //  Ubicación 2: Cerca del lago
        glm::vec3(-146.10f, 0.0f, 177.71f),     //  Ubicación 3: Cerca de la salida
        glm::vec3(119.0f, 0.0f, 189.5f)     //  Ubicación 4: Cerca de la fuente
    };
    // ============================================================
    
    const int ZOMBIES_PER_LOCATION = 5;  // 5 zombies en cada ubicación
    int totalCreated = 0;

    //  Iterar sobre las 4 ubicaciones
    for (int locationIdx = 0; locationIdx < 4; locationIdx++) {
        glm::vec3 basePosition = spawnLocations[locationIdx];
        
        //  Crear 5 zombies en esta ubicación
        for (int i = 0; i < ZOMBIES_PER_LOCATION; i++) {
            // Calcular posición con offset en X para separar zombies
            glm::vec3 spawnPos = calculateSpawnPosition(basePosition, i * SPAWN_SPACING);

        //   Usar la ruta del modelo del prefab
        std::string modelPath = prefab->getModelPath();

        //  Crear clon INSTANCIADO (ligero, solo referencias)
        // Este clon comparte la geometría del prefab, no la vuelve a cargar
//        Enemy* clone = new Enemy(modelPath, spawnPos, gameCamera, 
//                                 prefab->getMaxHealth(), prefab->getMoveSpeed());
        ModelAttributes nuevo = prefab->getModelAttributes()->at(0);


        nuevo.origin = spawnPos;
        nuevo.translate = spawnPos;
        nuevo.nextTranslate = spawnPos;


        prefab->getModelAttributes()->push_back(nuevo);
        int idNuevo = prefab->getModelAttributes()->size() - 1;
        
        //  Clonar animator para esta nueva instancia
        prefab->cloneAnimatorsForNewInstance();
        
        //  Configurar animación inicial (IDLE) para el clon
        if (prefab->getIdleEndFrame() > prefab->getIdleStartFrame()) {
            prefab->setAnimationRangeForClone(idNuevo, prefab->getIdleStartFrame(), prefab->getIdleEndFrame());
        }
        // Generar hitbox individual para cada clon
//        if (clone->getModelAttributes()->at(0).hitbox == nullptr) {
        Node n = prefab->AABBsize;
       

        float width = prefab->AABBsize.m_halfWidth;
        float Height = prefab->AABBsize.m_halfHeight;
        float Depth = prefab->AABBsize.m_halfDepth;

        n.m_center.y = 2200;
        n.m_center.z = 600;
        n.m_halfWidth = width * 5;
        n.m_halfHeight = Height * 5.5;
        n.m_halfDepth = Depth * 10.5;


        prefab->getModelAttributes()->at(idNuevo).hitbox =
        CollitionBox::GenerateAABB(spawnPos, n, gameCamera);


        //}
        // Copiar propiedades visuales del prefab
        //        clone->name = prefab->name.substr(0, prefab->name.find("_PREFAB_BASE")) + 
        //                     "_clone_" + std::to_string(totalSpawned);
        //        clone->setScale(prefab->getScale(), idNuevo);
        //        clone->setRotX(prefab->getRotX(), idNuevo);
        //        clone->setNextRotX(prefab->getNextRotX(), idNuevo);

        prefab->setScale(prefab->getScale(), idNuevo);
        prefab->setRotX(prefab->getRotX(), idNuevo);
        prefab->setNextRotX(prefab->getNextRotX(), idNuevo);

        // Configurar IA y movimiento
        prefab->setTargetPlayer(playerModel);
        prefab->setSpeedMultiplier(prefab->getSpeedMultiplier());

        //  Activar colisiones SOLO para el clon (el prefab NO tiene colisiones)
        prefab->ignoreAABB = false;
        //        clone->setActive(true, idNuevo);
        prefab->setActive(true, idNuevo);

        //        activeEnemies.push_back(clone);
        totalSpawned++;
        totalCreated++;
        }
    }

    //INFO(" Clones creados en 4 ubicaciones: " + std::to_string(totalCreated) + 
    //     " | Total activos: " + std::to_string(activeEnemies.size()), "CLONE_SYSTEM");
}

//  Calcular posición de spawn válida
glm::vec3 EnemyManager::calculateSpawnPosition(glm::vec3 basePosition, float offset) {
    glm::vec3 spawnPos = basePosition;
    spawnPos.x += offset;

    // Ajustar altura al terreno
    if (gameTerrain) {
        spawnPos.y = gameTerrain->Superficie(spawnPos.x, spawnPos.z);
    }

    return spawnPos;
}

//  Actualizar todos los enemigos
void EnemyManager::updateEnemies(float deltaTime) {
    if (!playerModel) {
        return;
    }

    glm::vec3 playerPos = *playerModel->getNextTranslate();

    // Actualizar cada enemigo activo
    for (Enemy* enemy : activeEnemies) {
        if (enemy && enemy->isAlive()) {
            for (int i = 1; i < enemy->getModelAttributes()->size(); i++) {
                ModelAttributes& clon = enemy->getModelAttributes()->at(i);
                // Obtener altura del terreno en la posición del enemigo
                glm::vec3 enemyPos = clon.nextTranslate;
                float terrainY = gameTerrain ?
                    gameTerrain->Superficie(enemyPos.x, enemyPos.z) : enemyPos.y;

                // Actualizar IA
                enemy->updateAI(deltaTime, playerPos, terrainY, i);

                // Sincronizar posiciones
                enemy->setTranslate(enemy->getNextTranslate(i), i);
                enemy->setRotY(enemy->getNextRotY(i), i);
                // Actualizar hitbox si existe
                if (enemy->getModelAttributes()->at(i).hitbox != nullptr) {
                    Model* hitbox = (Model*)enemy->getModelAttributes()->at(i).hitbox;
                    hitbox->setTranslate(enemy->getNextTranslate(i));
                    hitbox->setNextTranslate(enemy->getNextTranslate(i));
                }
            }
        }
    }

    // Limpiar enemigos muertos
    cleanupDeadEnemies();
}

//  Renderizar todos los enemigos
void EnemyManager::drawEnemies() {
    for (Enemy* enemy : activeEnemies) {
        enemy->setActive(true, 0);
        if (enemy && enemy->isAlive() && enemy->getActive()) {
            enemy->Draw();
        }
        enemy->setActive(false, 0);
    }
}

//  Sistema de recarga automática
void EnemyManager::reloadEnemies(float deltaTime) {
    //respawnTimer += deltaTime;
    //
    //// Verificar si pasó el intervalo de respawn (60 segundos)
    //if (respawnTimer >= RESPAWN_INTERVAL) {
    //    respawnTimer = 0.0f;
    //    
    //    int activeCount = getActiveEnemyCount();
    //    
    //    //INFO("Sistema de recarga: " + std::to_string(activeCount) + 
    //    //    " enemigos activos", "ENEMY_RELOAD");
    //    
    //    // Si hay menos de 20 enemigos, crear nuevos
    //    if (activeCount < MAX_ACTIVE_ENEMIES && !enemyPrefabs.empty()) {
    //        int enemiesToSpawn = MAX_ACTIVE_ENEMIES - activeCount;
    //        
    //        // Distribuir spawns entre los prefabs disponibles
    //        int spawnsPerPrefab = std::max(1, enemiesToSpawn / (int)enemyPrefabs.size());
    //        
    //        for (int i = 0; i < enemyPrefabs.size() && enemiesToSpawn > 0; i++) {
    //            int spawnCount = std::min(spawnsPerPrefab, enemiesToSpawn);
    //            createClonesFromPrefab(i, spawnCount);
    //            enemiesToSpawn -= spawnCount;
    //        }
    //        
    //        //INFO("Recarga completada. Nuevos enemigos: " + 
    //        //     std::to_string(MAX_ACTIVE_ENEMIES - activeCount), "ENEMY_RELOAD");
    //    }
    //}
}

//  Manejar muerte de enemigo
void EnemyManager::handleEnemyDeath(Enemy* enemy) {
    if (!enemy) return;

    //INFO("Enemigo eliminado: " + enemy->name, "ENEMY_DEATH");
    totalKilled++;

    // El enemigo será eliminado en cleanupDeadEnemies()
}

//  Limpiar enemigos muertos
void EnemyManager::cleanupDeadEnemies() {
    auto it = activeEnemies.begin();
    while (it != activeEnemies.end()) {
        Enemy* enemy = *it;
        for (int i = 1; i < enemy->getModelAttributes()->size(); i++) {
            if (!enemy->isAlive(i)) {
                // Eliminar hitbox si existe
                if (enemy->getModelAttributes()->at(i).hitbox != nullptr) {
                    delete (Model*)enemy->getModelAttributes()->at(0).hitbox;
                    enemy->getModelAttributes()->at(i).hitbox = nullptr;
                }

                handleEnemyDeath(enemy);
//                delete enemy;
//                it = activeEnemies.erase(it);
                enemy->getModelAttributes()->erase(
                    enemy->getModelAttributes()->begin() + i);
                i--;
            }
        }
        ++it;
    }
}

//  Verificar colisión con balas
bool EnemyManager::checkBulletCollision(glm::vec3 bulletOrigin, glm::vec3 bulletDir, float damage) {
    float closestDistance = 100000.0f;
    Enemy* hitEnemy = nullptr;
    //Zitos
    int hitCloneIndex = -1;

    // Buscar el enemigo más cercano al rayo de la bala
    for (Enemy* enemy : activeEnemies) {

        for (int i = 1; i < enemy->getModelAttributes()->size(); i++) {
            ModelAttributes& clon = enemy->getModelAttributes()->at(i);

            // Verificar si el clon está activo
            if (!clon.active) continue;

            float distance = 0.0f;
            // Verificar intersección del rayo con este clon específico
            if (enemy->intersectaRayo(bulletOrigin, bulletDir, true, distance, i)) {
                if (distance < closestDistance) {
                    closestDistance = distance;
                    hitEnemy = enemy;
                    hitCloneIndex = i;
                }
            }
        }
    }
    //Zitos

    //  Si impactó a un enemigo, aplicar daño
    if (hitEnemy) {
        //  LÓGICA DE DAÑO: Aquí es donde la bala le hace daño al enemigo
        // Descomenta estas líneas para activar el sistema de daño:

        //INFO(" Bala impactó a: " + hitEnemy->name + " (Distancia: " + 
        //     std::to_string(closestDistance) + ")", "BULLET_HIT");

        //  Aplicar daño al enemigo (25 HP por bala, configurado en Scenario.cpp)
        hitEnemy->takeDamage(damage, hitCloneIndex);

        return true;  // Bala impactó
    }

    return false;  // Bala no impactó
}

//  Obtener índice aleatorio de prefab
int EnemyManager::getRandomPrefabIndex() const {
    if (enemyPrefabs.empty()) return -1;

    static std::mt19937 rng(std::time(nullptr));
    std::uniform_int_distribution<int> dist(0, enemyPrefabs.size() - 1);

    return dist(rng);
}
