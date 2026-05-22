#pragma once
#include "Enemy.h"
#include "Platform.h"
#include "Player.h"
#include <vector>
#include <queue>
#include <stack>

// ESTRUCTURAS NODALES
// QueueFloor: Estructura que implementa una COLA (FIFO - First In First Out)
// para gestionar enemigos en los pisos 1, 3 y 5
struct QueueFloor {
    std::queue<int> enemies;    // Cola: almacena índices de enemigos en orden FIFO
    int activeEnemy = -1;       // Nodo activo: enemigo que está siendo procesado (moviéndose)
};

// StackFloor: Estructura que implementa PILAS (LIFO - Last In First Out)
// para gestionar enemigos en los pisos 2, 4 y 6
struct StackFloor {
    std::stack<int> leftStack;  // Pila izquierda: enemigos que llegan desde la derecha
    std::stack<int> rightStack; // Pila derecha: enemigos que llegan desde la izquierda
    int activeEnemy = -1;       // Nodo activo: enemigo que está siendo procesado
    bool movingLeft = true;     // Flag: indica si los enemigos se mueven hacia la izquierda
};

class EnemyManager {
public:
    EnemyManager();
    ~EnemyManager();

    // Inicializa el manager con las posiciones de muros y plataformas
    void Init(float leftWall, float rightWall, const std::vector<Platform>& platforms);

    // Actualiza el estado de todos los enemigos
    void Update(float dt);

    // Dibuja todos los enemigos activos e inactivos
    void Draw() const;

    // Verifica colisiones entre enemigos y el jugador
    void CheckCollisionWithPlayer(Player& player);

private:
    // MÉTODOS DE ACTIVACIÓN

    // Activa el siguiente enemigo de la cola
    // Extrae el nodo del frente de la cola y lo marca como activo
    void ActivateQueueEnemy(int floor);

    // Activa el siguiente enemigo de la pila
    // Extrae el nodo del tope de la pila y lo marca como activo
    void ActivateStackEnemy(int floor);

    // MÉTODOS DE ACTUALIZACIÓN 

    // Actualiza la lógica de la COLA para un piso específico
    // Verifica si el enemigo activo llegó al final del recorrido
    // Si es así, reinserta el nodo en la cola y activa el siguiente
    void UpdateQueueFloor(int floor);

    // Actualiza la lógica de las PILAS para un piso específico
    // Verifica si el enemigo activo llegó al final del recorrido
    // Si es así, lo reinserta en la pila correspondiente y activa el siguiente
    // aunque no llegue a completar las pilas lo deje para intentarlo yo en un futuro
    void UpdateStackFloor(int floor);

    // ESTRUCTURAS DE DATOS
    std::vector<Enemy> allEnemies;      // Vector que almacena todos los nodos (enemigos)
    QueueFloor queueFloors[3];          // Arreglo para enemigos de 3 colas (pisos 1, 3, 5)
    StackFloor stackFloors[3];          // Arreglo para enemigos de 3 pilas (pisos 2, 4, 6)

    Texture2D enemyTexture{};
    float leftWall = 340.0f;
    float rightWall = 940.0f;
};