#include "Menu.hpp"
#include "Canvas.hpp"
#include "Exporter.hpp"
#include "FloodFill.hpp"
#include "Shapes.hpp"
#include "TruchetTiles.hpp"

#include <filesystem>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Ввод завершён");
    }
    if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Пустой ввод");
    }
    return line;
}

int readInt(const std::string& prompt) {
    std::istringstream input(readLine(prompt));
    int value;
    char extra;

    if (!(input >> value) || input >> extra) {
        throw std::invalid_argument("Введите целое число");
    }

    return value;
}

float readFloat(const std::string& prompt) {
    std::istringstream input(readLine(prompt));
    float value;
    char extra;

    if (!(input >> value) || input >> extra) {
        throw std::invalid_argument("Введите число");
    }

    return value;
}

Point readPoint(const std::string& prompt) {
    std::istringstream input(readLine(prompt));
    Point point;
    char extra;
    if (!(input >> point.x >> point.y) || input >> extra) {
        throw std::invalid_argument("Введите две целые координаты");
    }
    return point;
}

Color readColor(const std::string& prompt) {
    std::istringstream input(readLine(prompt + " (R G B, 0..255): "));
    int r, g, b;
    char extra;
    if (!(input >> r >> g >> b) || input >> extra ||
        r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
        throw std::invalid_argument("Введите три числа RGB от 0 до 255");
    }
    return Color::from_bytes(static_cast<std::uint8_t>(r), static_cast<std::uint8_t>(g),
                             static_cast<std::uint8_t>(b));
}

Image makeImage() {
    const int width = readInt("Ширина холста: ");
    const int height = readInt("Высота холста: ");
    if (width <= 0 || height <= 0 || 1LL * width * height > 10000000) {
        throw std::invalid_argument(
            "Размеры холста должны быть положительными и не более 10 млн пикселей");
    }
    const Color background = readColor("Цвет фона");
    return Image(width, height, background);
}

void saveBoth(const Image& image, const std::string& name) {
    std::filesystem::create_directories("output");
    P3Exporter().save(image, "output/" + name + ".ppm");
    P2Exporter().save(image, "output/" + name + ".pgm");
    std::cout << "Созданы output/" << name << ".ppm и .pgm (" << image.getWidth() << " x "
              << image.getHeight() << ")\n";
}

void saveChosen(const Image& image) {
    const int format = readInt("Формат: 1 — PPM P3, 2 — PGM P2: ");
    if (format != 1 && format != 2) {
        throw std::invalid_argument("Неизвестный формат изображения");
    }
    std::string name = readLine("Имя файла: ");
    if (name == "." || name == ".." || name.find_first_of("/\\:") != std::string::npos) {
        throw std::invalid_argument("Укажите только имя файла без пути");
    }
    const std::string extension = format == 1 ? ".ppm" : ".pgm";
    if (name.size() < extension.size() ||
        name.substr(name.size() - extension.size()) != extension) {
        name += extension;
    }
    std::filesystem::create_directories("output");
    const std::string path = "output/" + name;
    if (format == 1) {
        P3Exporter().save(image, path);
    } else {
        P2Exporter().save(image, path);
    }
    std::cout << "Сохранено: " << path << " (" << image.getWidth() << " x " << image.getHeight()
              << ")\n";
}

void drawRectangle(Canvas& canvas) {
    const Point center = readPoint("Центр прямоугольника (x y): ");
    const int width = readInt("Ширина прямоугольника: ");
    const int height = readInt("Высота прямоугольника: ");
    const Color outline = readColor("Цвет контура");
    const Color fill = readColor("Цвет заливки");
    const int thickness = readInt("Толщина контура: ");
    const int filled = readInt("Заливка: 0 — нет, 1 — да: ");
    if (filled != 0 && filled != 1) {
        throw std::invalid_argument("Признак заливки должен быть 0 или 1");
    }
    Rectangle(center.x, center.y, width, height, outline, fill, thickness, filled == 1)
        .draw(canvas);
}

void drawSquares(Canvas& canvas) {
    const Point center = readPoint("Центр квадратов (x y): ");
    const int side = readInt("Начальная сторона: ");
    const int count = readInt("Количество квадратов: ");
    const int step = readInt("Шаг уменьшения: ");
    const Color start = readColor("Первый цвет");
    const Color end = readColor("Последний цвет");
    NestedSquares(center.x, center.y, side, count, step, start, end).draw(canvas);
}

void runShapes(Canvas& canvas) {
    const int choice = readInt("1 — прямоугольник, 2 — квадраты, 3 — вместе: ");
    if (choice < 1 || choice > 3) {
        throw std::invalid_argument("Неизвестный вариант фигур");
    }
    if (choice == 1 || choice == 3) {
        drawRectangle(canvas);
    }
    if (choice == 2 || choice == 3) {
        drawSquares(canvas);
    }
}

void runLines(Canvas& canvas) {
    const Point start = readPoint("Начало отрезка (x y): ");
    const Point end = readPoint("Конец отрезка (x y): ");
    const int choice = readInt("Алгоритм: 1 — Ву, 2 — Брезенхем: ");
    if (choice != 1 && choice != 2) {
        throw std::invalid_argument("Неизвестный алгоритм линии");
    }
    const Color color = readColor("Цвет линии");
    LineAlgorithm algorithm = LineAlgorithm::Wu;
    int thickness = 1;

    if (choice == 2) {
        algorithm = LineAlgorithm::Bresenham;
        thickness = readInt("Толщина линии: ");
    }

    LineSegment line(start.x, start.y, end.x, end.y,
                    color, algorithm, thickness);

    line.draw(canvas);
}

void runPolygon(Canvas& canvas) {
    const int count = readInt("Количество вершин (от 3): ");
    if (count < 3 || count > 10000) {
        throw std::invalid_argument("Количество вершин должно быть от 3 до 10000");
    }
    std::vector<Point> vertices;
    vertices.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        vertices.push_back(readPoint("Вершина " + std::to_string(i + 1) + " (x y): "));
    }
    const Color outline = readColor("Цвет контура");
    const int thickness = readInt("Толщина контура: ");
    Polygon(vertices, outline, thickness).draw(canvas);
    const Point seed = readPoint("Начальная точка заливки (x y): ");
    const Color fill = readColor("Цвет заливки");
    const float tolerance = readFloat("Допуск RGB (например 0.05): ");
    FloodFill::fill(canvas, seed, fill, tolerance);
}

void runTiles(Canvas& canvas) {
    const int columns = readInt("Клеток по горизонтали: ");
    const int rows = readInt("Клеток по вертикали: ");
    const Color first = readColor("Первый цвет клеток");
    const Color second = readColor("Второй цвет клеток");
    const Color pattern = readColor("Цвет узора");
    const int margin = readInt("Отступ от краёв: ");
    const int choice = readInt("Режим: 1 — доска, 2 — диагонали, 3 — дуги: ");
    TruchetMode mode;

    if (choice == 1) {
        mode = TruchetMode::Chessboard;
    }
    else if (choice == 2) {
        mode = TruchetMode::Diagonal;
    }
    else if (choice == 3) {
        mode = TruchetMode::Arcs;
    }
    else {
        throw std::invalid_argument("Неизвестный режим узора");
    }

    TruchetTiles tiles(columns, rows, first, second,
                    pattern, margin, mode);

    tiles.draw(canvas);
    }

void runExamples() {
    const Color dark = Color::from_bytes(20, 25, 40);
    const Color white = Color::from_bytes(255, 255, 255);
    const Color blue = Color::from_bytes(35, 155, 230);
    const Color orange = Color::from_bytes(255, 110, 40);

    Image image(480, 320, dark);
    Canvas canvas(image);
    Rectangle(240, 160, 330, 210, white, blue, 8, true).draw(canvas);
    saveBoth(image, "rectangle");

    image.resize(480, 480, dark);
    NestedSquares(240, 240, 420, 13, 16, orange, blue).draw(canvas);
    saveBoth(image, "nested_squares");

    image.resize(480, 320, dark);
    LineSegment(25, 280, 450, 35, white, LineAlgorithm::Wu).draw(canvas);
    LineSegment(25, 45, 445, 210, orange, LineAlgorithm::Wu).draw(canvas);
    saveBoth(image, "line_wu");

    canvas.clear(dark);
    LineSegment(25, 260, 440, 50, blue, LineAlgorithm::Bresenham, 5).draw(canvas);
    LineSegment(60, 35, 420, 285, orange, LineAlgorithm::Bresenham, 15).draw(canvas);
    saveBoth(image, "line_bresenham");

    image.resize(480, 360, dark);
    Polygon({{60, 70}, {310, 35}, {430, 180}, {280, 310}, {70, 285}}, white, 3).draw(canvas);
    FloodFill::fill(canvas, {230, 160}, blue);
    saveBoth(image, "polygon_fill");

    const Color cell1 = Color::from_bytes(235, 230, 210);
    const Color cell2 = Color::from_bytes(45, 65, 95);
    // Шахматная
    image.resize(512, 512, white);

    TruchetTiles board(8, 8, cell1, cell2, orange, 16,
                   TruchetMode::Chessboard);

    board.draw(canvas);
    saveBoth(image, "chessboard");

    // Диагонали
    image.resize(512, 512, white);

    TruchetTiles diagonal(8, 8, cell1, cell2, orange, 16,
                        TruchetMode::Diagonal);

    diagonal.draw(canvas);
    saveBoth(image, "truchet_diagonal");

    // Дуги
    image.resize(512, 512, white);

    TruchetTiles arcs(8, 8, cell1, cell2, orange, 16,
        TruchetMode::Arcs);

    arcs.draw(canvas);
    saveBoth(image, "truchet_arcs");
    }
} 

void runMenu() {
    while (true) {
        try {
            std::cout << "\nГЕНЕРАТОР РАСТРОВЫХ ИЗОБРАЖЕНИЙ\n"
                      << "Лабораторная работа №1, вариант №2\n"
                      << "1. Прямоугольник и вложенные квадраты\n"
                      << "2. Отрезки: Ву и Брезенхем\n"
                      << "3. Многоугольник и заливка\n"
                      << "4. Шахматная доска и узоры Трюше\n"
                      << "5. Контрольные изображения\n"
                      << "0. Выход\n";
            const int choice = readInt("Выберите пункт меню: ");
            if (choice == 0) {
                return;
            }
            if (choice == 5) {
                runExamples();
                continue;
            }
            if (choice < 1 || choice > 4) {
                throw std::invalid_argument("Нет такого пункта меню");
            }

            Image image = makeImage();
            Canvas canvas(image);
            switch (choice) {
                case 1:
                    runShapes(canvas);
                    break;
                case 2:
                    runLines(canvas);
                    break;
                case 3:
                    runPolygon(canvas);
                    break;
                case 4:
                    runTiles(canvas);
                    break;
            }
            saveChosen(image);
        } catch (const std::exception& error) {
            if (!std::cin) {
                return;
            }
            std::cerr << "Ошибка: " << error.what() << '\n';
        }
    }
}
