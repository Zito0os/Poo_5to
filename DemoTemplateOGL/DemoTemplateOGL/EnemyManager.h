#pragma once
#ifndef ENEMY_MANAGER_H
#define ENEMY_MANAGER_H

#include "Enemy.h"
#include "Base/camera.h"
#include "Terreno.h"
#include "CollitionBox.h"
#include <vector>
#include <string>

/**
 *  Estructura para definir prefabs de enemigos
 * Define los tipos base de enemigos que se pueden clonar
 */
//  Estructura para rangos de animación
struct AnimationRange {
    double startFrame;  // Frame inicial
    double endFrame;    // Frame final
    
    AnimationRange() : startFrame(0.0), endFrame(0.0) {}
    AnimationRange(double start, double end) : startFrame(start), endFrame(end) {}
};

struct EnemyPrefab {
    std::string modelPath;     // Ruta al modelo 3D
    std::string name;          // Nombre identificador
    glm::vec3 scale;          // Escala del modelo
    float health;             // Vida inicial
    float moveSpeed;          // Velocidad base (unidades/segundo)
    float rotationX;          // Rotación en X (para ajustar modelo)
    float speedMultiplier;
    
    //  Rangos de animación (frames inicio-fin)
    AnimationRange idleRange;    // Ej: (0, 12)
    AnimationRange walkRange;    // Ej: (13, 24)
    AnimationRange attackRange;  // Ej: (25, 37)
};


//EnemyManager
// Gestiona todos los enemigos del juego: creación, clones, actualización y respawn
// 
// Implementa el sistema de prefabs y clones

 
class EnemyManager {
private:
    //  Prefabs base (valse) - Plantillas sin colisión
    std::vector<Enemy*> enemyPrefabs;
    
    //  Clones activos - Enemigos en el mapa con colisión
    std::vector<Enemy*> activeEnemies;
    
    //  Referencias del sistema
    Camera* gameCamera;
    Terreno* gameTerrain;
    Model* playerModel;
    
    //  Sistema de respawn
    float respawnTimer;              // Timer para respawn automático
    const float RESPAWN_INTERVAL;   // Intervalo de respawn (60 segundos)
    const int MAX_ACTIVE_ENEMIES;   // Máximo de enemigos activos (20)
    const int CLONES_PER_PREFAB;    // Clones por prefab (10)
    const float SPAWN_SPACING;      // Espaciado entre clones (10 unidades en X)
    
    //  Estadísticas
    int totalSpawned;
    int totalKilled;
    
public:
    //  Constructor
    EnemyManager(Camera* camera, Terreno* terrain, Model* player);
    
    //  Destructor
    ~EnemyManager();
    
    // ====  Métodos principales ====
    
    
     //Registra un prefab de enemigo (valse)
     //prefab Configuración del prefab
     
    void registerPrefab(const EnemyPrefab& prefab);
    
    
       //Genera todos los clones iniciales desde los prefabs
     
    void spawnEnemies();
    
    
     //  Actualiza todos los enemigos activos
     //deltaTime Tiempo transcurrido desde el último frame
     
    void updateEnemies(float deltaTime);
    
    
     //  Renderiza todos los enemigos activos
    
    void drawEnemies();
    
    
     //Sistema de recarga automática de enemigos
     //cada minuto si hay menos de 20 enemigos y crea nuevos
     //deltaTime Tiempo transcurrido
     
    void reloadEnemies(float deltaTime);
    
    
    //la muerte de un enemigo
    //enemy Enemigo que murió
     
    void handleEnemyDeath(Enemy* enemy);
    
    // colisiones de balas con enemigos
    //  bulletOrigin Origen de la bala
    // bulletDir Dirección de la bala
    //damage Daño de la bala
    //true si impactó a un enemigo
     
    bool checkBulletCollision(glm::vec3 bulletOrigin, glm::vec3 bulletDir, float damage);
    
    // ====  Getters ====
    std::vector<Enemy*>& getActiveEnemies() { return activeEnemies; }
    int getActiveEnemyCount() const { return activeEnemies.size(); }
    int getTotalSpawned() const { return totalSpawned; }
    int getTotalKilled() const { return totalKilled; }
    
    // ====  Setters ====
    void setPlayerModel(Model* player) { playerModel = player; }
    
private:
    // ====  Métodos internos ====
    //
    // Crea clones de un prefab específico
    //prefabIndex Índice del prefab en el vector
    // count Cantidad de clones a crear
     
    void createClonesFromPrefab(int prefabIndex, int count);
    
    //
    //Calcula una posición de spawn válida
    //  basePosition Posición base
    // offset Desplazamiento en X
    //  Posición ajustada al terreno
    
    glm::vec3 calculateSpawnPosition(glm::vec3 basePosition, float offset);
    
    
    // Limpia enemigos muertos del vector de activos
    
    void cleanupDeadEnemies();
    
    
      //Obtiene un índice aleatorio de prefab
    
    int getRandomPrefabIndex() const;
};

#endif // ENEMY_MANAGER_H
