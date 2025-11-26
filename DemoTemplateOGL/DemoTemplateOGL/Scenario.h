#ifndef GRAPHICSRR_H
#define GRAPHICSRR_H

#ifdef _WIN32 
#include <windows.h>
#include <windowsx.h>
#endif
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include "Base/camera.h"
#include "Base/Billboard.h"
#include "Base/BillboardAnimation.h"
#include <iostream>
#include "Base/Scene.h"
#include "Base/shader.h"
#include "Texto.h"
#include "Billboard2D.h"
//ZITOS 
//#include "SpriteSec.h"
//ZITOS
#include "CollitionBox.h"
#include "EnemyManager.h"

// Enum para estados finales del juego
enum class EstadoFinal { NINGUNO, GANASTE, PERDISTE };

class Scenario : public Scene {
private:
	SkyDome* sky;
	SkyDome* sky_2;
	Terreno* terreno;
	std::vector<Billboard*> billBoard;
	std::vector<BillboardAnimation*> billBoardAnim;

 
	std::vector<Billboard2D*> billBoard2D;
	std::vector<Model*> ourModel;
	Model* camara;
	Water* water;
	float angulo;
	float animacion = 0;
	std::vector<Texto*> ourText;
	
	//  Sistema de gestión de enemigos
	EnemyManager* enemyManager;
	
	//  Sistema de armas en primera persona
	Model* pistola;
	Model* escopeta;
	Model* ak47;
	int currentWeapon;  // 0=Sin arma, 1=Pistola, 2=Escopeta, 3=AK47
	Billboard2D* weaponIcon;  // Icono del arma actual en HUD
	Billboard2D* contador;  // Imagen de fondo del contador
	Billboard2D* Aviso;  // Imagen de fondo del contador
	Billboard2D* Aviso_ins;  // Imagen de fondo del contador
	
	//  Sistema de efecto de daño visual
	Billboard2D* damageOverlay;  // Overlay rojo cuando recibe daño
	Shader* damageShader;        // Shader personalizado para el overlay
	bool damageEffectActive;     // Si el efecto está activo
	double damageEffectTimer;    // Timer para fade del efecto
	const double DAMAGE_EFFECT_DURATION = 500.0;  // Duración en ms
	
	Model* pistola_spawn;  // Spawn de pistola
	Model* escopeta_spawn; // Spawn de escopeta
	Model* ak47_spawn;     // Spawn de AK47
	bool showCollectPrompt; // Mostrar aviso de recolección
	
	//  Daño por arma
	float getPistolDamage() const { return 20.0f; }
	float getEscopetaDamage() const { return 50.0f; }
	float getAK47Damage() const { return 35.0f; }
	
	//  Sistema de contador de tiempo
	double timeRemaining;  // Tiempo restante en segundos
	double initialTime;    // Tiempo inicial configurado (en segundos)
	bool timerActive;      // Si el contador está activo
	double lastTimerUpdate; // Último tick del timer
	
	//  Control de visibilidad del HUD
	bool showHUD;  // Si false, oculta HUD (billboards2D y textos)
	
	//  Sistema de animación circular para el águila
	float eagleAngle;          // Ángulo actual en el círculo (0-360°)
	glm::vec3 eagleCenter;     // Centro del círculo donde vuela el águila
	float eagleRadius;         // Radio del círculo de vuelo
	float eagleSpeed;          // Velocidad angular (grados por segundo)
	float eagleHeight;         // Altura de vuelo

public:
	Scenario(Camera *cam);
	Scenario(Model *camIni);
	void InitGraph(Model *main);

	void inicializaBillboards();

	//el metodo render toma el dispositivo sobre el cual va a dibujar
	//y hace su tarea ya conocida
	Scene* Render();

	std::vector<Model*> *getLoadedModels();
	std::vector<Billboard*> *getLoadedBillboards();
	std::vector<BillboardAnimation*> *getLoadedBillboardsAnimation();
	std::vector<Billboard2D*> *getLoadedBillboards2D();
	std::vector<Texto*> *getLoadedText();
	Model* getMainModel();
	void setMainModel(Model* mainModel);
	float getAngulo();
	void setAngulo(float angulo);
	SkyDome* getSky();
	Terreno* getTerreno();
	// Reemplazar el SkyDome actual por uno nuevo
	void replaceSky(SkyDome* newSky);
	
	//  Acceso al EnemyManager
	EnemyManager* getEnemyManager() { return enemyManager; }
	
	//  Sistema de armas
	void updateWeaponPosition();
	void switchWeapon(int weaponNumber);
	void updateWeaponIcon();  // Actualizar icono del arma en HUD
	float getCurrentWeaponDamage() const;
	
	// 🔫 Variables públicas de desbloqueo de armas
	bool pistolUnlocked;
	bool escopetaUnlocked;
	bool ak47Unlocked;
	
	//  Sistema de contador de tiempo
	void initTimer(double minutes);  // Inicializar contador con minutos
	void updateTimer(double deltaTime);  // Actualizar el contador
	double getTimeRemaining() const { return timeRemaining; }  // Obtener tiempo restante
	void setTimerMinutes(double minutes);  // Cambiar tiempo del contador
	bool isTimerFinished() const { return timeRemaining <= 0.0 && timerActive; }
	void pauseTimer() { timerActive = false; }
	void resumeTimer() { timerActive = true; }
	
	//  Control de visibilidad del HUD
	void setShowHUD(bool show) { showHUD = show; }
	bool getShowHUD() const { return showHUD; }
	void hideGameHUD();  // Ocultar HUD del juego (contador, instrucciones, arma)
	
	//  Sistema de efecto de daño
	void triggerDamageEffect();  // Activar efecto de pantalla roja
	const float DAMAGE_OVERLAY_OPACITY = 0.3f;  // Opacidad del overlay (0.0 = transparente, 1.0 = opaco)
	
	//  Sobrescribir métodos para integrar sistema de enemigos
	int update() override;
	bool handleBulletMiss(ModelAttributes& bulletAttr) override;
	
//    void update() override;
    ~Scenario();
};

#endif