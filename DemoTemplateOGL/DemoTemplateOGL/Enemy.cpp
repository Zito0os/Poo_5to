#include "Enemy.h"
#include "SharedVariables.h"
#include "Scenario.h"
#include <algorithm>
#include <cmath>

//  Inicializar puntero estático
Scenario* Enemy::gameScenario = nullptr;

// 🏗️ Constructor principal
Enemy::Enemy(string const& path, glm::vec3 spawnPos, Camera* camera,
    float health, float moveSpeed)
    : Model(path, camera, false, true, false),
    maxHealth(health),
    currentState(EnemyState::IDLE),
    attackCooldown(0.0f),
    ATTACK_INTERVAL(2000.0f),  // 2 segundos en milisegundos (ajustado correctamente)
    ATTACK_DAMAGE(25.0f),
    DETECTION_RANGE(70.0f),
    ATTACK_RANGE(2.0f),
    moveSpeed(moveSpeed),
    speedMultiplier(1.0f),    // inicializar multiplicador
    spawnPosition(spawnPos),
    targetPlayer(nullptr),
    targetRotationY(0.0f),
    rotationSpeed(180.0f),  // 180 grados por segundo
    modelPath(path),         //  Guardar la ruta del modelo


    idleStartFrame(0.0), idleEndFrame(0.0),
    walkStartFrame(0.0), walkEndFrame(0.0),
    attackStartFrame(0.0), attackEndFrame(0.0)
{
    this->getModelAttributes()->at(0).life = health;
    this->setModelType("enemy");
    glm::vec3 pos = spawnPos;
    this->setTranslate(&pos);
    this->setNextTranslate(&pos);
    
    //  Cargar animaciones del archivo FBX
    std::vector<Animation> animations = Animation::loadAllAnimations(path, this->GetBoneInfoMap(), this->getBonesInfo(), this->GetBoneCount());
    
    if (!animations.empty()) {
        // Crear animadores a partir de las animaciones
        for (Animation& anim : animations) {
            Animator animator(anim);
            this->setAnimator(animator);
        }
        
        //("Animaciones cargadas para " + path + ": " + std::to_string(animations.size()), "ENEMY_ANIM");
        
        // Configurar animador 0 como activo inicialmente
        this->setAnimation(0);
    } else {
        WARNING("⚠️ No se encontraron animaciones en: " + path, "ENEMY_ANIM");
    }
}

//  Destructor
Enemy::~Enemy() {
    // Limpieza si es necesaria
}

//  Actualización principal de IA
void Enemy::updateAI(float deltaTime, glm::vec3 playerPos, float terrainY, int idx) {
    if (!isAlive() || !targetPlayer) {
        return;
    }

    // Calcular distancia al jugador
    float distance = getDistanceToPlayer(playerPos, idx);

    // Actualizar estado según distancia
    updateState(distance, idx);

    // Ejecutar comportamiento según estado
    switch (currentState) {
    case EnemyState::IDLE:
        //  Estado tranquilo - Animación idle
        updateAnimationByState(idx);
        break;

    case EnemyState::CHASING:
        //  Perseguir al jugador - Animación walk
        updateAnimationByState(idx);
        rotateTowardsPlayer(playerPos, deltaTime, idx);
        moveTowardsPlayer(playerPos, deltaTime, terrainY, idx);
        //attackCooldown = 0.0f;      ARREGLAS EL COLDOWN PARA QUE NO SE QUEDE ATACANDO HASTA QUE LLEGE AL JUGADOR
        break;

    case EnemyState::ATTACKING:
        //  Atacar al jugador - Animación attack
        updateAnimationByState(idx);
        rotateTowardsPlayer(playerPos, deltaTime);
        attackPlayer(deltaTime);
        break;
    }
}



//Para las animaciones no puedo asignarselo solo al madre porque todos seguiran al madre 
//opcion 1 de alguna manera el clon hereda als animaciones
//opcion 2 animacion que corra y ataque al mismo tiempo


//todas las animacioones en una sola animacion y que la animacion sea de keyframe a keyframe 



//  Recibir daño
bool Enemy::takeDamage(float amount, int idx) {
    float& health = this->getModelAttributes()->at(idx).life;
    health = std::max(0.0f, health - amount);

    // Log del daño recibido
    if (health <= 0.0f) {
        /*INFO("Enemy " + this->name + " ha muerto!", "ENEMY_DEATH");*/
        return true;  // Enemigo murió
    }

    return false;  // Enemigo sigue vivo
}

//  Curar
void Enemy::heal(float amount, int idx) {
    float& health = this->getModelAttributes()->at(idx).life;
    health = std::min(maxHealth, health + amount);
}

//  Calcular distancia al jugador
float Enemy::getDistanceToPlayer(glm::vec3 playerPos, int idx) {
    glm::vec3 enemyPos = *this->getNextTranslate(idx);

    // Distancia en el plano XZ (ignorando altura)
    float dx = playerPos.x - enemyPos.x;
    float dz = playerPos.z - enemyPos.z;

    return std::sqrt(dx * dx + dz * dz);
}

//  Actualizar estado según distancia
void Enemy::updateState(float distanceToPlayer, int idx) {
    if (distanceToPlayer <= ATTACK_RANGE) {
        //  Dentro del rango de ataque
        currentState = EnemyState::ATTACKING;
    }
    else if (distanceToPlayer <= DETECTION_RANGE) {
        //  Dentro del rango de detección - perseguir
        
        currentState = EnemyState::CHASING;
        //attackCooldown = 0.0f;
    }
    else {
        //  Fuera de rango - estado tranquilo
        currentState = EnemyState::IDLE;
    }
}

//  Rotar hacia el jugador
void Enemy::rotateTowardsPlayer(glm::vec3 playerPos, float deltaTime, int idx) {

    glm::vec3 enemyPos = *this->getNextTranslate(idx);

    // Calcular dirección hacia el jugador
    glm::vec3 direction = playerPos - enemyPos;
    direction.y = 0.0f;  // Mantener rotación en el plano horizontal

    // Calcular ángulo objetivo
    float targetAngle = std::atan2(direction.x, direction.z) * 180.0f / M_PI;

    // Normalizar ángulos [-180, 180]
    float currentAngle = this->getNextRotY(idx);
    while (currentAngle > 180.0f) currentAngle -= 360.0f;
    while (currentAngle < -180.0f) currentAngle += 360.0f;
    while (targetAngle > 180.0f) targetAngle -= 360.0f;
    while (targetAngle < -180.0f) targetAngle += 360.0f;

    // Calcular diferencia angular
    float angleDiff = targetAngle - currentAngle;
    if (angleDiff > 180.0f) angleDiff -= 360.0f;
    if (angleDiff < -180.0f) angleDiff += 360.0f;

    // Interpolar suavemente hacia el ángulo objetivo
    float rotationDelta = rotationSpeed * (deltaTime / 1000.0f);

    if (std::abs(angleDiff) < rotationDelta) {
        // Ya estamos cerca, aplicar directamente
        this->setNextRotY(targetAngle, idx);
    }
    else {
        // Rotar gradualmente
        float newAngle = currentAngle + (angleDiff > 0 ? rotationDelta : -rotationDelta);
        this->setNextRotY(newAngle, idx);
    }

}

//  Moverse hacia el jugador
void Enemy::moveTowardsPlayer(glm::vec3 playerPos, float deltaTime, float terrainY, int idx) {
    glm::vec3 enemyPos = *this->getNextTranslate(idx);

    // Calcular dirección normalizada hacia el jugador
    glm::vec3 direction = playerPos - enemyPos;
    direction.y = 0.0f;  // Mantener movimiento en el plano horizontal

    float distance = glm::length(direction);
    if (distance > 0.001f) {
        direction = glm::normalize(direction);

        // Calcular movimiento basado en velocidad y deltaTime
        float dtSec = (deltaTime / 1000.0f);
        float effectiveSpeed = moveSpeed * speedMultiplier;
        float moveAmount = effectiveSpeed * dtSec;

        // No acercarse más del rango de ataque
        if (distance > ATTACK_RANGE) {
            glm::vec3 newPos = enemyPos + direction * moveAmount;

            // Mantener en el terreno
            newPos.y = terrainY;

            this->setNextTranslate(&newPos, idx);
        }
    }
}

//  Atacar al jugador
void Enemy::attackPlayer(float deltaTime, int idx) {
    // Reducir cooldown
    if (attackCooldown > 0.0f) {
        attackCooldown -= deltaTime;
        return;
    }

    // Ejecutar ataque
    Player& player = Player::getInstance();
    player.takeDamage(ATTACK_DAMAGE);
    
    // Activar efecto visual de daño
    if (gameScenario) {
        gameScenario->triggerDamageEffect();
    }

    // Log del ataque
    //INFO("Enemy " + this->name + " ataca al jugador! Daño: " + 
    //    std::to_string(ATTACK_DAMAGE), "ENEMY_ATTACK");

    // Reiniciar cooldown
    attackCooldown = ATTACK_INTERVAL;
}

//  ===== SISTEMA DE REFERENCIA AL ESCENARIO =====

void Enemy::setGameScenario(Scenario* scenario) {
    gameScenario = scenario;
}

//  ===== SISTEMA DE ANIMACIÓN POR ESTADO =====

void Enemy::setIdleAnimationRange(double startFrame, double endFrame) {
    idleStartFrame = startFrame;
    idleEndFrame = endFrame;
}

void Enemy::setWalkAnimationRange(double startFrame, double endFrame) {
    walkStartFrame = startFrame;
    walkEndFrame = endFrame;
}

void Enemy::setAttackAnimationRange(double startFrame, double endFrame) {
    attackStartFrame = startFrame;
    attackEndFrame = endFrame;
}

void Enemy::updateAnimationByState(int cloneIdx) {
    // Configurar rango de animación según el estado actual
    switch (currentState) {
    case EnemyState::IDLE:
        if (idleEndFrame > idleStartFrame) {
            this->setAnimationRangeForClone(cloneIdx, idleStartFrame, idleEndFrame);
        }
        break;
        
    case EnemyState::CHASING:
        if (walkEndFrame > walkStartFrame) {
            this->setAnimationRangeForClone(cloneIdx, walkStartFrame, walkEndFrame);
        }
        break;
        
    case EnemyState::ATTACKING:
        if (attackEndFrame > attackStartFrame) {
            this->setAnimationRangeForClone(cloneIdx, attackStartFrame, attackEndFrame);
        }
        break;
    }
}
