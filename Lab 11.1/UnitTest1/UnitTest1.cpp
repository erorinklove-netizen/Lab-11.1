#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// Копіюємо сюди логіку фільтрації для тесту
void filterExponentialValues(const std::string& inputName, const std::string& outputName) {
    std::ifstream fin(inputName, std::ios::binary);
    std::ofstream fout(outputName, std::ios::binary);
    if (!fin || !fout) return;

    double value;
    while (fin.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        if (value > 0) { // Значення exp(x) завжди додатні
            fout.write(reinterpret_cast<char*>(&value), sizeof(value));
        }
    }
    fin.close();
    fout.close();
}

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestFiltrationLogic)
        {
            // Назви файлів для тесту
            std::string testIn = "test_in.bin";
            std::string testOut = "test_out.bin";

            // 1. Створюємо вхідні дані: {5.0, -2.0, 10.5}
            std::ofstream fout(testIn, std::ios::binary);
            double val1 = 5.0, val2 = -2.0, val3 = 10.5;
            fout.write(reinterpret_cast<char*>(&val1), sizeof(val1));
            fout.write(reinterpret_cast<char*>(&val2), sizeof(val2));
            fout.write(reinterpret_cast<char*>(&val3), sizeof(val3));
            fout.close();

            // 2. Викликаємо функцію
            filterExponentialValues(testIn, testOut);

            // 3. Перевіряємо результат
            std::ifstream fin(testOut, std::ios::binary);
            double result;
            int count = 0;
            double lastVal = 0;

            while (fin.read(reinterpret_cast<char*>(&result), sizeof(result))) {
                count++;
                lastVal = result;
            }
            fin.close();

            // Перевіряємо: мало залишитися 2 числа, останнє має бути 10.5
            Assert::AreEqual(2, count);
            Assert::AreEqual(10.5, lastVal);

            // Видаляємо сміття
            remove(testIn.c_str());
            remove(testOut.c_str());
        }
    };
}