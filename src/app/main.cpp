#include <any>
#include <filesystem>
#include <iostream>
#include <locale>
#include <limits>
#include <cstdint>
#include <variant>

template<typename Derived> class Drawable
{
public:
    void draw() const
    {
        static_cast<const Derived *>(this)->draw();
    }
};

class Circle: public Drawable<Circle>
{
public:
    void draw() const
    {
        std::cout << "Drawing Circle" << std::endl;
    }
};

class Rectangle: public Drawable<Rectangle>
{
public:
    void draw() const
    {
        std::cout << "Drawing Rectangle" << std::endl;
    }
};

template<typename T>
concept HasDraw = requires(const T &t)
{
    { t.draw() } -> std::same_as<void>;
};

void drawShape(const HasDraw auto &shape)
{
    shape.draw();
}

namespace fs = std::filesystem;

int main()
{
    std::vector<std::any> shapes;
    shapes.emplace_back(Circle{});
    shapes.emplace_back(Rectangle{});

    for (const auto &shape : shapes) {
        if (shape.type() == typeid(Circle)) {
            std::any_cast<Circle>(shape).draw();
        }
        else if (shape.type() == typeid(Rectangle)) {
            std::any_cast<Rectangle>(shape).draw();
        }
    }
    drawShape(Circle{});
    drawShape(Rectangle{});


    std::locale::global(std::locale("en_US.utf8"));
    std::wcout.imbue(std::locale());
    std::cout << +std::numeric_limits<uint8_t>::max();
    std::cout << "\n";

#ifdef _WIN32
    fs::path dir = L"test_äöü";
#else
    fs::path dir = u8"test_äöü";
#endif
    std::cout << "Dir name: " << dir.string();
    fs::create_directory(dir);

    for (const auto &entry : fs::directory_iterator(".")) {
        std::wcout << L"File: " << entry.path().wstring() << std::endl;
    }
    return 0;
}
