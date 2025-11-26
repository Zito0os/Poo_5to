#pragma once
#ifndef ENEMY_H
#define ENEMY_H

#include "Base/model.h"
#include "Player.h"
#include <glm/glm.hpp>

//  Estados del enemigo
enum class EnemyState {
    IDLE,       //  Tranquilo - Sin movimiento
    CHASING,    //  Persiguiendo al jugador
    ATTACKING   //  Atacando al jugador
};

/**
 *  Clase Enemy
 * Representa un enemigo individual con IA, vida, estados y sistema de ataque
 */
class Enemy : public Model {
private:
    //  Sistema de vida
    float maxHealth;

    //  Estado comportamental
    EnemyState currentState;

    //  Sistema de ataque
    float attackCooldown;        // Tiempo restante hasta poder atacar
    const float ATTACK_INTERVAL; // Intervalo entre ataques (3 segundos)
    const float ATTACK_DAMAGE;   // Daño por ataque (15 HP)

    //  Rangos de detección
    const float DETECTION_RANGE;  // Distancia para detectar jugador (10 unidades)
    const float ATTACK_RANGE;     // Distancia para atacar (1 unidad)

    //  Sistema de movimiento
    float moveSpeed;             // Velocidad de movimiento
    float speedMultiplier;       // Multiplicador de velocidad (para ajustes globales)
    glm::vec3 spawnPosition;     // Posición inicial de spawn

    //  Target del enemigo
    Model* targetPlayer;         // Referencia al modelo del jugador

    //  Control de rotación suave
    float targetRotationY;       // Rotación objetivo hacia el jugador
    float rotationSpeed;         // Velocidad de rotación

    //  Ruta del modelo (para clonación)
    std::string modelPath;       // Ruta al archivo del modelo 3D
    
    //  Referencia estática al escenario (para efectos visuales)
    static class Scenario* gameScenario;
    
    // 🎬 Rangos de animación
    double idleStartFrame, idleEndFrame;
    double walkStartFrame, walkEndFrame;
    double attackStartFrame, attackEndFrame;

public:
    //  Constructor
    Enemy(string const& path, glm::vec3 spawnPos, Camera* camera,
        float health = 100.0f, float moveSpeed = 2.0f);

    //  Destructor
    virtual ~Enemy();

    // ====  Métodos principales de IA ====


     //Actualiza la lógica del enemigo cada frame
     //deltaTime Tiempo transcurrido desde el último frame
     //playerPos Posición actual del jugador
     //terrainY Altura del terreno en la posición del enemigo

    void updateAI(float deltaTime, glm::vec3 playerPos, float terrainY, int idx = 0);


    //Aplica daño al enemigo
    //amount Cantidad de daño a recibir
    //return true si el enemigo murió, false si sigue vivo

    bool takeDamage(float amount, int idx = 0);


    //Cura al enemigo
    //amount Cantidad de vida a recuperar

    void heal(float amount, int idx = 0);

    // ====  Getters ====
    float getHealth(int idx = 0) { return this->getModelAttributes()->at(idx).life; }
    float getMaxHealth(int idx = 0) const { return maxHealth; }
    bool isAlive(int idx = 0) { return this->getModelAttributes()->at(idx).life > 0.0f; }
    EnemyState getState() const { return currentState; }
    glm::vec3 getSpawnPosition() const { return spawnPosition; }
    std::string getModelPath() const { return modelPath; }
    float getMoveSpeed() const { return moveSpeed; }
    float getSpeedMultiplier() const { return speedMultiplier; }
    
    // 🎬 Getters para rangos de animación
    double getIdleStartFrame() const { return idleStartFrame; }
    double getIdleEndFrame() const { return idleEndFrame; }
    double getWalkStartFrame() const { return walkStartFrame; }
    double getWalkEndFrame() const { return walkEndFrame; }
    double getAttackStartFrame() const { return attackStartFrame; }
    double getAttackEndFrame() const { return attackEndFrame; }

    // ====  Setters ====
    void setTargetPlayer(Model* player) { targetPlayer = player; }
    void setMoveSpeed(float speed) { moveSpeed = speed; }
    void setSpeedMultiplier(float m) { speedMultiplier = m; }
    
    //  Sistema de referencia al escenario
    static void setGameScenario(Scenario* scenario);
    
    //  Sistema de animación por estado
    void setIdleAnimationRange(double startFrame, double endFrame);
    void setWalkAnimationRange(double startFrame, double endFrame);
    void setAttackAnimationRange(double startFrame, double endFrame);
    void updateAnimationByState(int cloneIdx);

private:
    // ====  Métodos internos de IA ====


    //Calcula la distancia al jugador

    float getDistanceToPlayer(glm::vec3 playerPos, int idx = 0);


    //Actualiza el estado según la distancia al jugador

    void updateState(float distanceToPlayer, int idx = 0);


    //Rota suavemente hacia el jugador

    void rotateTowardsPlayer(glm::vec3 playerPos, float deltaTime, int idx = 0);


    //Mueve al enemigo hacia el jugador

    void moveTowardsPlayer(glm::vec3 playerPos, float deltaTime, float terrainY, int idx = 0);


    //Ejecuta el ataque contra el jugador

    void attackPlayer(float deltaTime, int idx = 0);
};

#endif // ENEMY_H