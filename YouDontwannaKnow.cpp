// ! Hardcoded !
// ! No oop even so it is c++ !
// ! shitcoded !
// ! inspiration - Vectozavr !
// ! creator - Dior !

#define _USE_MATH_DEFINES
#include <iostream>
#include <windows.h>
#include <cmath>
#include <string>

// default console sizes

constexpr unsigned short CONSOLE_HEIGHT = 60;
constexpr unsigned short CONSOLE_WIDTH = 120;

constexpr unsigned short MAP_HEIGHT = 20;
constexpr unsigned short MAP_WIDTH = 20;

constexpr float FIELD_OF_VIEW = M_PI / 3; // 60 degree

constexpr float RAY_STEP = 0.01f;
constexpr float RAY_MAX_DISTANCE = 20; // max needed is 20 * sqrt(2) -- but 30 is just close

constexpr float SPECIAL_DISTANCE = 10;

struct Vector2 {
    float x;
    float y;
};

struct Vector2I {
    int x;
    int y;
};

struct RayResult {
    wchar_t symbol;
    float distance;
};

int vecto1d(int width, Vector2I vec) {
    return width * vec.y + vec.x;
}

std::string to_str(Vector2 vec) {
    return "x = " + std::to_string(vec.x) + " | y = " + std::to_string(vec.y);
}
std::string to_str(Vector2I vec) {
    return "x = " + std::to_string(vec.x) + " | y = " + std::to_string(vec.y);
}

RayResult raycast(std::wstring& map, Vector2 player_pos, float angle) {
    RayResult res{ '.', 30.0f }; // dot is for difference between space so we can understand is this "out of bounds" (ref to 36 line) or just RAY_MAX_DISTANCE. 

    Vector2 ray_movement{
        std::cosf(angle),
        std::sinf(angle)
    };

    int amount_of_iterations = RAY_MAX_DISTANCE / RAY_STEP;

    for (int iteration = 0; iteration < amount_of_iterations; ++iteration) {
        Vector2 ray_pos{
            player_pos.x + ray_movement.x * iteration * RAY_STEP,
            player_pos.y + ray_movement.y * iteration * RAY_STEP
        };

        Vector2I on_map_pos{
            static_cast<int>(std::round(ray_pos.x)),
            static_cast<int>(std::round(ray_pos.y))
        };

        if (on_map_pos.x < 0 || on_map_pos.x > MAP_WIDTH - 1) {
            res.symbol = '.';
            break;
        }
        else if (on_map_pos.y < 0 || on_map_pos.y > MAP_HEIGHT - 1) {
            res.symbol = ',';
            break;
        }
        else {
            try {
                res.symbol = map.at(vecto1d(MAP_WIDTH, on_map_pos));
            }
            catch (...) {
                std::cout << "omp : " << to_str(on_map_pos) << " & rp : " << to_str(ray_pos) << "   " << std::endl;
                //Sleep(1000);
                res.symbol = 'e';
                res.distance = iteration * RAY_STEP;
                break;
            }
            if (res.symbol != '.' and res.symbol != ' ') {
                res.distance = iteration * RAY_STEP;
                break;
            }
        }
    }
    return res;
}
void draw(std::wstring& map, Vector2 player_pos, float look_angle) {
    std::wstring image(CONSOLE_HEIGHT * CONSOLE_WIDTH + 1, ' ');
    
    float RAY_DENSITY = (float)FIELD_OF_VIEW / CONSOLE_WIDTH;

    float half_fov = (FIELD_OF_VIEW / 2.0f);

    //rayLength * cos(rayAngle - playerAngle)

    /*
     █▓▒░ ;
    */

    for (int c = 0; c < CONSOLE_WIDTH; ++c) {
        float angle = look_angle - half_fov + (RAY_DENSITY * c);
        RayResult ray = raycast(map, player_pos, angle);
        int wall_height = std::round(CONSOLE_HEIGHT * (1 / (ray.distance * std::cosf(angle - look_angle))));
        
        wchar_t symbol = ' ';

        if (ray.symbol == '#') {
            if (ray.distance < (SPECIAL_DISTANCE / 5)*1) {
                symbol = L'█';
            }
            else if (ray.distance < (SPECIAL_DISTANCE / 5) * 2) {
                symbol = L'▓';
            }
            else if (ray.distance < (SPECIAL_DISTANCE / 5) * 3) {
                symbol = L'▒';
            }
            else if (ray.distance < (SPECIAL_DISTANCE / 5) * 4) {
                symbol = L'░';
            }
            else {
                symbol = L'.';
            }
        }

        for (int i = max(31 - wall_height / 2, 0); i < min(30 + wall_height / 2, CONSOLE_HEIGHT); ++i) {
            image.at(i * CONSOLE_WIDTH + c) = symbol;
        }
    }

    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD crd{ 0,0 };
    DWORD cCharsWritten;

    WriteConsoleOutputCharacterW(hConsoleOutput, image.c_str(), image.length(), crd, &cCharsWritten);

    COORD newCursorPos = { 0, 1 };
    SetConsoleCursorPosition(hConsoleOutput, newCursorPos);

    return;
}

int main()
{
    std::wstring map;
    map += L"####################";
    map += L"#.#................#";
    map += L"#.#######..........#";
    map += L"#.#...#............#";
    map += L"#.#.#.#..#####.#####";
    map += L"#.#.#..............#";
    map += L"#.###############.##";
    map += L"#.#.#..............#";
    map += L"#.#.#..............#";
    map += L"#.#.#....###########";
    map += L"#...#....#.........#";
    map += L"#...#....#.........#";
    map += L"#...#....#...###...#";
    map += L"#...#....#...###...#";
    map += L"#...#....#...###...#";
    map += L"#............###...#";
    map += L"##########...###...#";
    map += L"#............###...#";
    map += L"#..................#";
    map += L"####################";

    /*map += L"####################";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"#..................#";
    map += L"####################";*/


    Vector2 player_pos{ 3,10 };
    float player_angle = M_PI; // Radians

    while (true) {
        
        if (GetAsyncKeyState(VK_UP)) {
            Vector2 Dir{ std::cosf(player_angle), std::sinf(player_angle) };

            Vector2 plr_new_pos{ player_pos.x + Dir.x/5, player_pos.y + Dir.y/5 };
            player_pos = plr_new_pos;
        }
        if (GetAsyncKeyState(VK_DOWN)) {
            Vector2 Dir{ std::cosf(player_angle), std::sinf(player_angle) };

            Vector2 plr_new_pos{ player_pos.x - Dir.x/5, player_pos.y - Dir.y/5 };
            player_pos = plr_new_pos;
        }
        if (GetAsyncKeyState(VK_LEFT)) {
            player_angle -= M_PI / 36;
        }
        if (GetAsyncKeyState(VK_RIGHT)) {
            player_angle += M_PI / 36;
        }

        //player_angle += M_PI/36; // 10 gradus every "tick"
        draw(map, player_pos, player_angle);

        Sleep(30);
    }

}
