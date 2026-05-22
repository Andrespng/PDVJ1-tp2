#include "EnemyManager.h"
#include "raylib.h"

EnemyManager::EnemyManager() {}

EnemyManager::~EnemyManager() {
    if (enemyTexture.id != 0) UnloadTexture(enemyTexture);
}

void EnemyManager::Init(float left, float right, const std::vector<Platform>& platforms) {
    leftWall = left;
    rightWall = right;

    enemyTexture = LoadTexture("assets/enemy.png");
    if (enemyTexture.id == 0) {
        Image img = GenImageColor(35, 40, RED);
        enemyTexture = LoadTextureFromImage(img);
        UnloadImage(img);
    }

    allEnemies.reserve(24);

    // INICIALIZACIÓN DE COLAS (PISOS 1, 3, 5) 
    // Estructura: Los enemigos se procesan en el orden en que fueron insertados
    // El primer nodo en entrar será el primero en salir
    for (int f = 0; f < 3; f++) {
        float y = platforms[f * 2 + 1].rect.y - 45.0f;

        // Crear 4 nodos (enemigos) para cada cola
        for (int i = 0; i < 4; i++) {
            Enemy e(0, y, f * 2 + 1, false);
            e.SetTexture(enemyTexture);
            e.isActive = false;
            allEnemies.push_back(e);  // Agregar nodo al vector

            // ENCOLAMIENTO: Insertar índice del nodo al final de la cola (operación enqueue)
            queueFloors[f].enemies.push((int)allEnemies.size() - 1);
        }

        queueFloors[f].activeEnemy = -1;
        // Activar el primer nodo de la cola
        ActivateQueueEnemy(f);
    }
}

// ACTIVACIÓN DE NODOS 

void EnemyManager::ActivateQueueEnemy(int floor) {
    auto& q = queueFloors[floor];

    // Si ya hay un nodo activo, no hacer nada
    if (q.activeEnemy != -1) return;
    // Si la cola está vacía, no hay nodos para procesar
    if (q.enemies.empty()) return;

    // DESENCOLAR: Extraer el nodo del frente de la cola (operación dequeue)
    // En FIFO, el primer nodo que entró es el primero que sale
    int idx = q.enemies.front();
    q.enemies.pop();  // Eliminar referencia del nodo de la cola
    q.activeEnemy = idx;  // Este nodo ahora es el activo

    // Configurar el nodo activo para que comience su recorrido
    auto& e = allEnemies[idx];
    e.isActive = true;
    e.position.x = rightWall - e.width - 30;
    e.movingRight = false;
}

void EnemyManager::ActivateStackEnemy(int floor) {
    // Método no implementado (para pilas en futuras versiones)
}

// ACTUALIZACIÓN DE NODOS

void EnemyManager::UpdateQueueFloor(int floor) {
    auto& q = queueFloors[floor];

    // Si no hay nodo activo, activar el siguiente de la cola
    if (q.activeEnemy == -1) {
        ActivateQueueEnemy(floor);
        return;
    }

    auto& e = allEnemies[q.activeEnemy];

    // Verificar si el nodo activo completó su recorrido
    // (llegó al límite izquierdo de la pantalla)
    if (e.position.x <= leftWall + 10) {
        // El nodo terminó su ciclo, desactivarlo
        e.isActive = false;

        // REENCOLAMIENTO: Reinsertar el nodo al final de la cola
        // En FIFO, después de procesar un nodo, vuelve al final de la cola
        q.enemies.push(q.activeEnemy);

        // Marcar que no hay nodo activo
        q.activeEnemy = -1;

        // Activar el siguiente nodo de la cola
        ActivateQueueEnemy(floor);
    }
}

void EnemyManager::UpdateStackFloor(int floor) {
    // no implementado 
}

void EnemyManager::Update(float dt) {
    // ACTUALIZAR MOVIMIENTO DE NODOS ACTIVOS
    // Solo los nodos marcados como activos se mueven
    for (auto& e : allEnemies) {
        if (e.isActive) {
            e.Update(dt, leftWall, rightWall);
        }
    }

    // ACTUALIZAR LÓGICA DE COLAS
    // Procesar cada cola: verificar si el nodo activo terminó
    // y activar el siguiente nodo si es necesario
    for (int i = 0; i < 3; i++) {
        UpdateQueueFloor(i);
    }
}

// AUXILIAR PARA COLORES
// Función que asigna un color a cada nodo según su índice
// Identifica visualmente cada nodo en la fila
Color GetEnemyColor(int idx) {
    switch (idx % 4) {
    case 0: return YELLOW;  // Nodo 0
    case 1: return RED;     // Nodo 1
    case 2: return BLUE;    // Nodo 2
    case 3: return GREEN;   // Nodo 3
    default: return WHITE;
    }
}

void EnemyManager::Draw() const {
    float smallSize = 25.0f;
    float spacing = 35.0f;

    // DIBUJAR LAS 3 COLAS
    // Para cada cola, dibujar:
    // 1. El nodo activo (moviéndose)
    // 2. Los nodos inactivos (en fila, esperando su turno)
    for (int f = 0; f < 3; f++) {
        auto& q = queueFloors[f];
        float y = allEnemies[q.activeEnemy != -1 ? q.activeEnemy : (q.enemies.empty() ? 0 : q.enemies.front())].position.y;
        float queueStartX = rightWall - 30 - smallSize;

        // DIBUJAR NODO ACTIVO 
        // Este nodo está siendo iniciado
        if (q.activeEnemy != -1) {
            const auto& active = allEnemies[q.activeEnemy];
            Color activeColor = GetEnemyColor(q.activeEnemy);
            Texture2D tex = active.GetTexture();

            if (tex.id != 0) {
                DrawTexturePro(tex,
                    { 0, 0, (float)tex.width, (float)tex.height },
                    { active.position.x, y + (active.height - smallSize) / 2, smallSize, smallSize },
                    { 0, 0 }, 0.0f, activeColor);
            }
            else {
                DrawRectangleRec({ active.position.x, y, smallSize, smallSize }, activeColor);
            }
        }

        // DIBUJAR NODOS INACTIVOS (EN COLA)
        // Estos nodos están esperando en la cola para ser procesados
        // Se itera sobre la cola FIFO de izquierda a derecha
        std::queue<int> tempQueue = q.enemies;
        int posInQueue = 1;  // Comienza en 1 porque el activo está en posición 0

        while (!tempQueue.empty()) {
            // ACCESO A NODOS EN COLA: Leer el nodo del frente sin removerlo
            int idx = tempQueue.front();
            tempQueue.pop();

            const auto& e = allEnemies[idx];
            Texture2D tex = e.GetTexture();
            Color enemyColor = GetEnemyColor(idx);
            float staticX = queueStartX + (posInQueue * spacing);

            // Dibujar el nodo en su posición en la fila
            if (tex.id != 0) {
                DrawTexturePro(tex,
                    { 0, 0, (float)tex.width, (float)tex.height },
                    { staticX, y + (e.height - smallSize) / 2, smallSize, smallSize },
                    { 0, 0 }, 0.0f, enemyColor);
            }
            else {
                DrawRectangleRec({ staticX, y, smallSize, smallSize }, enemyColor);
            }

            posInQueue++;
        }
    }
}

void EnemyManager::CheckCollisionWithPlayer(Player& player) {
    Rectangle pr = player.GetRect();
    // Solo verificar colisiones con nodos activos
    for (auto& e : allEnemies) {
        if (e.isActive && CheckCollisionRecs(pr, e.GetRect())) {
            player.position = { (leftWall + rightWall) / 2 - 16, 580 };
            player.velocity = { 0, 0 };
            return;
        }
    }
}