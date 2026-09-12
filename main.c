#include "include/raylib.h"

#define ROW_COUNT 96
#define COLUMN_COUNT 128
#define CELL_SIZE 10

#define DEBUG_TEXT_SIZE 36
#define DEBUG_TEXT_COLOR WHITE

int index_of(int x, int y) {
    return y * COLUMN_COUNT + x;
}

void draw_grid(int *states) {
    for (int y = 0; y < ROW_COUNT; y++) {
        for (int x = 0; x < COLUMN_COUNT; ++x) {
            int state = states[index_of(x, y)];

            Color color;
            if (state == 0) {
                color = BLACK;
            }
            else {
                color = MAGENTA;
            }

            DrawRectangle(x * CELL_SIZE, y * CELL_SIZE,
                          CELL_SIZE, CELL_SIZE,
                          color);
        }
    }
}

int cell_at(int x, int y, int *states) {
    if (0 > x || x >= COLUMN_COUNT) return -1;
    if (0 > y || y >= ROW_COUNT) return -1;
    return states[index_of(x, y)];
}

int index_with_offset(int y, int x, int x_offset, int y_offset) {
    if (0 < x + x_offset || x + x_offset >= COLUMN_COUNT) return -1;
    if (0 < y + y_offset || y + y_offset >= ROW_COUNT) return -1;

    return (y + y_offset) * ROW_COUNT + x + x_offset;
}

int get_alive_neighbors(int x, int y, int *states) {
    int count = 0;
    
    if (cell_at(x + 0, y + 1, states) >= 1) count++;
    if (cell_at(x + 0, y - 1, states) >= 1) count++;
    if (cell_at(x + 1, y + 0, states) >= 1) count++;
    if (cell_at(x - 1, y + 0, states) >= 1) count++;

    // Diagonals
    if (cell_at(x + 1, y + 1, states) >= 1) count++;
    if (cell_at(x + -1, y + -1, states) >= 1) count++;
    if (cell_at(x + 1, y + -1, states) >= 1) count++;
    if (cell_at(x + -1, y + 1, states) >= 1) count++;

    return count;
}

void simulation_tick(int *states, int *future_states) {
    for (int y = 0; y < ROW_COUNT; y++) {
        for (int x = 0; x < COLUMN_COUNT; ++x) {
            int alive_neighbors = get_alive_neighbors(x, y, states);

            if (cell_at(x, y, states) == 1) {
                if (alive_neighbors < 2) {
                    future_states[index_of(x, y)] = 0;
                }
                else if (alive_neighbors <= 3) {
                    future_states[index_of(x, y)] = 1;
                }
                else {
                    future_states[index_of(x, y)] = 0;
                }
            }
            else {
                if (alive_neighbors == 3) {
                    future_states[index_of(x, y)] = 1;
                }
            }
        }
    }

    // Convert future grid to current grid
    for (int y = 0; y < ROW_COUNT; y++) {
        for (int x = 0; x < COLUMN_COUNT; ++x) {
            int index = index_of(x, y);
            states[index] = future_states[index];
        }
    }
}

int main() {
    int simulationSpeed = 50;
    int states[ROW_COUNT * COLUMN_COUNT] = {0};
    int future_states[ROW_COUNT * COLUMN_COUNT] = {0};
    char string_buffer[1024];
    
    bool isSimulationRunning = false;
    int lastProcessingTick = 0;
    int generationIndex = 0;

    InitWindow(COLUMN_COUNT * CELL_SIZE, ROW_COUNT * CELL_SIZE, "GOL");
    SetTargetFPS(120);

    int initialState[10][10] = {
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 1, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
        {1, 1, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    };

    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            states[index_of(x, y)] = initialState[y][x];
        }
    }
    

    while (!WindowShouldClose()) {
        lastProcessingTick++;
        
        BeginDrawing();

        ClearBackground(BLACK);
        if (IsKeyPressed(KEY_SPACE)) {
            isSimulationRunning = !isSimulationRunning;
        }
        if (IsKeyPressed(KEY_MINUS)) {
            simulationSpeed += 2;
        }
        if (IsKeyPressed(KEY_EQUAL) && IsKeyDown(KEY_LEFT_SHIFT)) {
            simulationSpeed -= 2;
        }
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            const int mouseX = GetMouseX();
            const int mouseY = GetMouseY();

            const int gridX = mouseX / CELL_SIZE;
            const int gridY = mouseY / CELL_SIZE;
            
            states[index_of(gridX, gridY)] = 1;
        }
        
        draw_grid(states);
        if (isSimulationRunning && lastProcessingTick >= simulationSpeed) {
            lastProcessingTick = 0;
            simulation_tick(states, future_states);
            generationIndex++;
        }
        
        DrawText(TextFormat("Fps: %d", GetFPS()), 15, 20, DEBUG_TEXT_SIZE, DEBUG_TEXT_COLOR);
        DrawText(TextFormat("Generation: %d", generationIndex), 15, 20 + DEBUG_TEXT_SIZE , DEBUG_TEXT_SIZE, DEBUG_TEXT_COLOR);
        DrawText(TextFormat("Simulation speed: %d", simulationSpeed), 15, 20 + DEBUG_TEXT_SIZE * 2 , DEBUG_TEXT_SIZE, DEBUG_TEXT_COLOR);
        

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
