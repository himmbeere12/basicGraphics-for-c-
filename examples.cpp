#include "basicGraphics.hpp"


//das hier, ist ein basic biespiel, das ein rechteck zeichnet eine spielr mit wasd bewegung eine text ausgabe als ShowFps und eine Fenster erstellung mit farbkodierung
//das ist nur ein beispiel exemplar nicht zum weiter coden gedacht
int main() {
    re::Init("Minimal Game", 800, 600);
    re::WindowColor({30, 30, 30});

    re::Player p;
    re::initPlayer(p, 40, {0, 255, 0});

    while (true) {
        float sx = 0, sy = 0;
        if (GetAsyncKeyState('D')) sx = 4;
        if (GetAsyncKeyState('A')) sx = -4;
        if (GetAsyncKeyState('W')) sy = -4;
        if (GetAsyncKeyState('S')) sy = 4;

        re::DrawRect({ 400, 300, 100, 100, {0, 0, 255} });

        p.x += sx;
        p.y += sy;
        re::CheckCollision(p, sx, sy);

        re::DrawRect({ (int)p.x, (int)p.y, p.size, p.size, p.color });

        re::ShowFPS(10 ,10 , {0 ,255, 0});
        re::DrawText("Example", 10, 10, {255, 0, 0});

        re::RenderWindow();
        Sleep(10);
    }
    return 0;
}