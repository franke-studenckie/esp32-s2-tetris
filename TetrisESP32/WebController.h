#ifndef WEBCONTROLLER_H
#define WEBCONTROLLER_H

#include <WiFi.h>
#include <WebServer.h>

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
        Command command_ = Command::NONE;

        const char* html_page_ = R"rawliteral(
            <!DOCTYPE html>
            <html>
            <body>
            <button onclick="fetch('/left')">Lewo</button>
            <button onclick="fetch('/right')">Prawo</button>
            <button onclick="fetch('/down')">Dół</button>
            <button onclick="fetch('/rotate')">Obróć</button>
            <button onclick="fetch('/reset')">Reset</button>
            </body>
            </html>
            )rawliteral";

    public:
        WebController(): server_(80) {}
        bool begin(const char* ssid, const char* password){
            WiFi.mode(WIFI_AP);

            if(!WiFi.softAP(ssid, password)){ return false; }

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

            return true;
        }

        IPAddress getIP() const {
            return WiFi.softAPIP();
        }

        void handleClient(){
            server_.handleClient();
        }

        Command getCommand() {
            Command pom;
            pom = command_;
            command_ = Command::NONE;
            return pom;
        }
};


#endif