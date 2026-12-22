#ifndef WEBCONTROLLER_H
#define WEBCONTROLLER_H

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

enum class Command{
        LEFT,
        RIGHT,
        DOWN,
        ROTATE,
        RESET,
        NONE
};


class WebController{
    private:
        WebServer server_;
        WebSocketsServer ws_;
        Command command_ = Command::NONE;

        const char* html_page_ = R"rawliteral(
            <!DOCTYPE html>
            <html lang="pl">
            <head>
            <meta charset="UTF-8">
            <meta name="viewport" content="width=device-width, initial-scale=1.0, maximum-scale=1.0, user-scalable=no">
            <title>Tetris ESP32</title>
            <style>
                * {
                box-sizing: border-box;
                -webkit-tap-highlight-color: transparent;
                -webkit-touch-callout: none;
                -webkit-user-select: none;
                user-select: none;
                }
                html, body {
                margin: 0;
                padding: 0;
                height: 100%;
                background: #0f172a;
                color: #f8fafc;
                font-family: system-ui, -apple-system, sans-serif;
                overflow: hidden;
                touch-action: none;
                }
                .app {
                display: flex;
                flex-direction: column;
                height: 100vh;
                height: 100dvh;
                max-width: 480px;
                margin: 0 auto;
                padding: 16px;
                gap: 14px;
                }
                header {
                display: flex;
                justify-content: space-between;
                align-items: center;
                }
                h1 {
                margin: 0;
                font-size: 1.25rem;
                letter-spacing: 0.15em;
                color: #94a3b8;
                }
                .pad {
                flex: 1;
                display: grid;
                grid-template-columns: 1fr 1fr;
                grid-template-rows: 1fr 1.25fr 1fr;
                gap: 12px;
                }
                button {
                border: none;
                border-radius: 16px;
                background: #1e293b;
                color: #f8fafc;
                font-size: 1.5rem;
                font-weight: 700;
                cursor: pointer;
                touch-action: manipulation;
                box-shadow: 0 4px 0 #020617;
                transition: transform 0.05s, background-color 0.05s;
                }
                button:active {
                transform: translateY(3px);
                background: #334155;
                box-shadow: 0 1px 0 #020617;
                }
                .wide {
                grid-column: 1 / -1;
                }
                .rotate {
                background: #2563eb;
                }
                .rotate:active {
                background: #1d4ed8;
                }
                .reset {
                padding: 10px 16px;
                font-size: 0.95rem;
                border-radius: 10px;
                background: #7f1d1d;
                }
                .reset:active {
                background: #991b1b;
                }
            </style>
            </head>
            <body>
            <div class="app">
                <header>
                <h1>TETRIS ESP32</h1>
                <button class="reset" onclick="send('/reset')">Reset</button>
                </header>
                <div class="pad">
                <button class="wide rotate" onpointerdown="send('/rotate')">&#x21BB; Obróć</button>
                <button onpointerdown="start('/left')" onpointerup="stop()" onpointercancel="stop()">&#x25C0; Lewo</button>
                <button onpointerdown="start('/right')" onpointerup="stop()" onpointercancel="stop()">Prawo &#x25B6;</button>
                <button class="wide" onpointerdown="start('/down')" onpointerup="stop()" onpointercancel="stop()">&#x25BC; Dół</button>
            </div>
            </div>
            <script>
                var ws;

                var timer;

                function start(path) {
                stop();
                send(path);
                timer = setInterval(function() { send(path); }, 150);
                }

                function stop() {
                clearInterval(timer);
                }

                function connect() {
                ws = new WebSocket('ws://' + location.hostname + ':81/');
                ws.onclose = function() { setTimeout(connect, 500); };
                }

                function send(path) {
                if (navigator.vibrate) navigator.vibrate(12);
                if (ws.readyState === 1) ws.send(path);
                else fetch(path, { cache: 'no-store' }).catch(() => {});
                }

                connect();
            </script>
            </body>
</html>

            )rawliteral";

    public:
        WebController(): server_(80), ws_(81) {}
        bool begin(const char* ssid, const char* password){
            WiFi.mode(WIFI_AP);
            WiFi.setSleep(false);

            if(!WiFi.softAP(ssid, password, 11)){ return false; }

            server_.on("/", [this](){
                server_.send(200, "text/html", html_page_);
            });

            server_.on("/left", [this](){
                command_ = Command::LEFT;
                server_.send(200, "text/plain", "OK");
            });

            server_.on("/right", [this](){
                command_ = Command::RIGHT;
                server_.send(200, "text/plain", "OK");
            });

            server_.on("/down", [this](){
                command_ = Command::DOWN;
                server_.send(200, "text/plain", "OK");
            });

            server_.on("/rotate", [this](){
                command_ = Command::ROTATE;
                server_.send(200, "text/plain", "OK");
            });

            server_.on("/reset", [this](){
                command_ = Command::RESET;
                server_.send(200, "text/plain", "OK");
            });


            server_.begin();

            ws_.begin();
            ws_.onEvent([this](uint8_t num, WStype_t type, uint8_t* payload, size_t length){
                if (type != WStype_TEXT) return;
                String path = (char*)payload;
                if      (path == "/left")   command_ = Command::LEFT;
                else if (path == "/right")  command_ = Command::RIGHT;
                else if (path == "/down")   command_ = Command::DOWN;
                else if (path == "/rotate") command_ = Command::ROTATE;
                else if (path == "/reset")  command_ = Command::RESET;
            });

            return true;
        }

        IPAddress getIP() const {
            return WiFi.softAPIP();
        }

        void handleClient(){
            server_.handleClient();
            ws_.loop();
        }

        Command getCommand() {
            Command pom;
            pom = command_;
            command_ = Command::NONE;
            return pom;
        }
};


#endif