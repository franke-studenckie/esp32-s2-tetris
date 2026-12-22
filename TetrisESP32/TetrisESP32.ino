#include "Engine.h"
#include "Display.h"
#include "WebController.h"

enum class GameState {
  WAITING,
  PLAYING,
  GAME_OVER
};

Engine game(true);
Display screen;
WebController server;
Command command;
GameState gamestate = GameState::WAITING;

unsigned long DROP_INTERVAL_MS = 400;
int acc = 1;  //przyspieszenia spaania klocka

unsigned long lastDropTime = 0;


void setup() {
  Serial.begin(115200);
  delay(3000);

  server.begin("esp32_tetris", "esp32haslo");

  if (!screen.begin(90)) {
    Serial.println("Blad inicjalizacji matrycy HUB75!");
    while (true) { delay(1000); }
  }

  screen.render(game);
  lastDropTime = millis();

  Serial.println(server.getIP());
}

void loop() {
  unsigned long now = millis();

  server.handleClient();
  command = server.getCommand();


  if (command == Command::RESET) {
    game.reset();
    acc = 1;
    DROP_INTERVAL_MS = 400;
    lastDropTime = now;
    gamestate = GameState::PLAYING;
    screen.render(game);
    return;
  }


  switch (gamestate) {
    case GameState::WAITING:
      break;
    case GameState::GAME_OVER:
      break;
    case GameState::PLAYING:

      switch (command) {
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
        default:
          break;
      }

      if (command != Command::NONE) {
        screen.render(game);
      }


      if (DROP_INTERVAL_MS > 150) {
        if (game.getPoints() >= acc * 500) {
          DROP_INTERVAL_MS -= 50;
          acc++;
        }
      }

      if (now - lastDropTime >= DROP_INTERVAL_MS) {
        lastDropTime = now;
        game.moveBlock(0, 1);
        screen.render(game);
      }

      if (game.isGameOver()) {
        gamestate = GameState::GAME_OVER;
        screen.render(game);
      }
      break;

    default:
      break;
  }
}