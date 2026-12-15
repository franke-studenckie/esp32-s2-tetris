#include "Engine.h"
#include "Display.h"
#include "WebController.h"

Engine game(true);
Display screen;
WebController server;
Command command;

unsigned long DROP_INTERVAL_MS = 400;
const unsigned long GAME_OVER_DELAY_MS = 4000;
int acc = 1; //przyspieszenia spaania klocka

unsigned long lastDropTime = 0;
unsigned long gameOverTime = 0;
bool wasGameOver = false;

void setup() {
    Serial.begin(115200);

    if (!screen.begin(90)) {
        Serial.println("Blad inicjalizacji matrycy HUB75!");
        while (true) { delay(1000); }
    }

    screen.render(game);
    lastDropTime = millis();

    server.begin("esp32_tetris", "esp32haslo");

    Serial.println(server.getIP());
}

void loop() {
    unsigned long now = millis();

    server.handleClient();
    

    if (game.isGameOver()) {
        if (!wasGameOver) {
            wasGameOver = true;
            gameOverTime = now;
            screen.render(game);
        } else if (now - gameOverTime >= GAME_OVER_DELAY_MS) {
            game.reset();
            acc = 1;
            DROP_INTERVAL_MS = 400;
            wasGameOver = false;
            lastDropTime = now;
            screen.render(game);
        }
        return;
    }

    if(DROP_INTERVAL_MS > 150){
        if(game.getPoints() >= acc * 500){
            DROP_INTERVAL_MS -= 50;
            acc++;
        }
    }

    if (now - lastDropTime >= DROP_INTERVAL_MS) {
        lastDropTime = now;
        game.moveBlock(0, 1);
        screen.render(game);
    }

    command = server.getCommand();

    switch (command)
    {
    case Command::LEFT:
        game.moveBlock(-1, 0);
        break;
    case Command::RIGHT:
        game.moveBlock(1, 0);
        break;
    case Command::DOWN:
        game.moveBlock(0, 1);
        break;
    case Command::ROTATE:
        game.rotateBlock();
        break;
    case Command::RESET:
        game.reset();
        acc = 1;
        DROP_INTERVAL_MS = 400;
        wasGameOver = false;
        lastDropTime = now;
        break;
    default:
        break;
    }

    if(command != Command::NONE){
        screen.render(game);
    }


}