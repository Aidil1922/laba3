#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <vector>

using namespace std;

// ---------- Интерфейс логирования ----------

class ILoggable {
public:
    virtual ~ILoggable() = default;
    virtual void logToScreen() const = 0;
    virtual void logToFile(const std::string& filename) const = 0;
};

// ---------- Интерфейс перемешивания (shuffle) ----------

class IShuffle {
public:
    virtual ~IShuffle() = default;
    virtual void shuffle() = 0;
    virtual void shuffle(size_t i, size_t j) = 0;
};

// ---------- Абстрактный базовый класс для выражений ----------

class ExpressionEvaluator : public ILoggable {
protected:
    size_t operandCount;
    double* operands;

public:
    // Конструктор без параметров: 20 операндов, инициализированы 0
    ExpressionEvaluator()
        : operandCount(20), operands(new double[20])
    {
        for (size_t i = 0; i < operandCount; ++i)
            operands[i] = 0.0;
    }

    // Конструктор с параметром n
    ExpressionEvaluator(size_t n)
        : operandCount(n), operands(new double[n])
    {
        for (size_t i = 0; i < operandCount; ++i)
            operands[i] = 0.0;
    }

    virtual ~ExpressionEvaluator()
    {
        delete[] operands;
    }

    size_t getOperandCount() const { return operandCount; }

    // setOperand по индексу
    void setOperand(size_t pos, double value)
    {
        if (pos < operandCount)
            operands[pos] = value;
    }

    // setOperands группой
    void setOperands(double ops[], size_t n)
    {
        size_t limit = (n < operandCount) ? n : operandCount;
        for (size_t i = 0; i < limit; ++i)
        {
            operands[i] = ops[i];
        }
    }

    virtual double calculate() const = 0;

    // Общая часть логирования: вывод операндов в одной строке
    void logOperands(std::ostream& os) const
    {
        for (size_t i = 0; i < operandCount; ++i)
        {
            os << operands[i];
            if (i + 1 < operandCount) os << ", ";
        }
        os << "\n";
    }

    // ILoggable: базовая реализация вызовет форматирование выражения в подкласе
    // Здесь оставим чисто виртуальные, чтобы каждый подкласс форматировал сам.
    void logToScreen() const override = 0;
    void logToFile(const std::string& filename) const override = 0;
};

// ---------- Subtractor: x1 - x2 - x3 - ... ----------

class Subtractor : public ExpressionEvaluator, public IShuffle {
public:
    using ExpressionEvaluator::ExpressionEvaluator; // наследуем конструкторы

    double calculate() const override
    {
        if (operandCount == 0) return 0.0;
        double result = operands[0];
        for (size_t i = 1; i < operandCount; ++i)
            result -= operands[i];
        return result;
    }

    void printExpression(std::ostream& os) const
    {
        // Первая строка: Operand1, Operand2, ...
        for (size_t i = 0; i < operandCount; ++i)
        {
            os << operands[i];
            if (i + 1 < operandCount) os << ", ";
        }
        os << "\n";

        // Вторая строка в формате "a minus b minus (c) minus d"
        if (operandCount > 0)
        {
            os << operands[0];
            for (size_t i = 1; i < operandCount; ++i)
            {
                os << " minus ";
                if (operands[i] < 0)
                    os << "(" << operands[i] << ")";
                else
                    os << operands[i];
            }
            os << "\n";
        }

        os << "Result = " << calculate() << "\n";
    }

    void logToScreen() const override
    {
        printExpression(std::cout);
    }

    void logToFile(const std::string& filename) const override
    {
        std::ofstream ofs(filename, std::ios::app);
        if (!ofs) return;
        printExpression(ofs);
    }

    // IShuffle
    void shuffle() override
    {
        // отсортировать все положительные операнды по убыванию
        // отрицательные оставим на местах
        // (можно сделать простую сортировку только положительных)
        // Скопируем положительные в отдельный вектор
        std::vector<double> positives;
        for (size_t i = 0; i < operandCount; ++i)
            if (operands[i] > 0)
                positives.push_back(operands[i]);

        std::sort(positives.begin(), positives.end(), std::greater<double>());

        // возвращаем положительные обратно на те же позиции в новом порядке
        size_t posIndex = 0;
        for (size_t i = 0; i < operandCount; ++i)
        {
            if (operands[i] > 0 && posIndex < positives.size())
            {
                operands[i] = positives[posIndex++];
            }
        }
    }

    void shuffle(size_t i, size_t j) override
    {
        if (i < operandCount && j < operandCount)
            std::swap(operands[i], operands[j]);
    }
};

// ---------- Summator: x1 + x2 + ... ----------

class Summator : public ExpressionEvaluator, public IShuffle {
public:
    using ExpressionEvaluator::ExpressionEvaluator;

    double calculate() const override
    {
        double sum = 0.0;
        for (size_t i = 0; i < operandCount; ++i)
            sum += operands[i];
        return sum;
    }

    void printExpression(std::ostream& os) const
    {
        for (size_t i = 0; i < operandCount; ++i)
        {
            os << operands[i];
            if (i + 1 < operandCount) os << " plus ";
        }
        os << "\nResult = " << calculate() << "\n";
    }

    void logToScreen() const override
    {
        printExpression(std::cout);
    }

    void logToFile(const std::string& filename) const override
    {
        std::ofstream ofs(filename, std::ios::app);
        if (!ofs) return;
        printExpression(ofs);
    }

    // IShuffle
    void shuffle() override
    {
        std::vector<double> positives;
        for (size_t i = 0; i < operandCount; ++i)
            if (operands[i] > 0)
                positives.push_back(operands[i]);

        std::sort(positives.begin(), positives.end(), std::greater<double>());

        size_t posIndex = 0;
        for (size_t i = 0; i < operandCount; ++i)
        {
            if (operands[i] > 0 && posIndex < positives.size())
            {
                operands[i] = positives[posIndex++];
            }
        }
    }

    void shuffle(size_t i, size_t j) override
    {
        if (i < operandCount && j < operandCount)
            std::swap(operands[i], operands[j]);
    }
};

// ---------- CustomExpressionEvaluator: (x1 + x2)/2 + x3 + x4 + ... ----------

class CustomExpressionEvaluator : public ExpressionEvaluator, public IShuffle {
public:
    using ExpressionEvaluator::ExpressionEvaluator;

    double calculate() const override
    {
        if (operandCount == 0) return 0.0;
        if (operandCount == 1) return operands[0];

        double result = (operands[0] + operands[1]) / 2.0;
        for (size_t i = 2; i < operandCount; ++i)
            result += operands[i];
        return result;
    }

    void printExpression(std::ostream& os) const
    {
        if (operandCount >= 2)
        {
            os << "(" << operands[0] << " + " << operands[1] << ")/2";
            for (size_t i = 2; i < operandCount; ++i)
            {
                os << " + " << operands[i];
            }
        }
        else if (operandCount == 1)
        {
            os << operands[0];
        }
        else
        {
            os << "0";
        }
        os << "\nResult = " << calculate() << "\n";
    }

    void logToScreen() const override
    {
        printExpression(std::cout);
    }

    void logToFile(const std::string& filename) const override
    {
        std::ofstream ofs(filename, std::ios::app);
        if (!ofs) return;
        printExpression(ofs);
    }

    // IShuffle: тот же функционал по условию
    void shuffle() override
    {
        std::vector<double> positives;
        for (size_t i = 0; i < operandCount; ++i)
            if (operands[i] > 0)
                positives.push_back(operands[i]);

        std::sort(positives.begin(), positives.end(), std::greater<double>());

        size_t posIndex = 0;
        for (size_t i = 0; i < operandCount; ++i)
        {
            if (operands[i] > 0 && posIndex < positives.size())
            {
                operands[i] = positives[posIndex++];
            }
        }
    }

    void shuffle(size_t i, size_t j) override
    {
        if (i < operandCount && j < operandCount)
            std::swap(operands[i], operands[j]);
    }
};

// ---------- main: демонстрация варианта 6 ----------

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    const std::string logFile = "expressions.log";

    // Массив указателей на базовый класс
    ExpressionEvaluator* evaluators[3];

    // 1) Subtractor: 4 операнда, присвоить группой 10.5, 2.5, -3, 1.5.
    Subtractor* sub = new Subtractor(4);
    {
        double ops[] = { 10.5, 2.5, -3.0, 1.5 };
        sub->setOperands(ops, 4);
    }
    evaluators[0] = sub;

    // 2) CustomExpressionEvaluator: 6 операндов, присвоить группой 5, 15, -8, 1, 2, 3.
    CustomExpressionEvaluator* custom = new CustomExpressionEvaluator(6);
    {
        double ops[] = { 5.0, 15.0, -8.0, 1.0, 2.0, 3.0 };
        custom->setOperands(ops, 6);
    }
    evaluators[1] = custom;

    // 3) Summator: 3 операнда, присвоить поэлементно 1.5, -4, 2.5.
    Summator* sum = new Summator(3);
    sum->setOperand(0, 1.5);
    sum->setOperand(1, -4.0);
    sum->setOperand(2, 2.5);
    evaluators[2] = sum;

    // Полиморфизм: вывод лога на экран и в файл + результат
    std::cout << "=== Initial expressions ===\n";
    for (int i = 0; i < 3; ++i)
    {
        std::cout << "Expression " << i + 1 << ":\n";
        evaluators[i]->logToScreen();
        evaluators[i]->logToFile(logFile);
        std::cout << std::endl;
    }

    // Проверка интерфейса IShuffle через dynamic_cast и перемешивание
    std::cout << "=== After shuffle (if supported) ===\n";
    for (int i = 0; i < 3; ++i)
    {
        IShuffle* sh = dynamic_cast<IShuffle*>(evaluators[i]);
        if (sh != nullptr)
        {
            // вызовем shuffle() без параметров
            sh->shuffle();

            std::cout << "Expression " << i + 1 << " after shuffle():\n";
            evaluators[i]->logToScreen();
            std::cout << std::endl;
        }
    }

    // Демонстрация shuffle(i, j) (например, поменять местами 0 и 1 у Subtractor)
    IShuffle* shSub = dynamic_cast<IShuffle*>(evaluators[0]);
    if (shSub != nullptr)
    {
        shSub->shuffle(0, 1);
        std::cout << "Subtractor after shuffle(0,1):\n";
        evaluators[0]->logToScreen();
        std::cout << std::endl;
    }

    // Освобождение памяти
    for (int i = 0; i < 3; ++i)
        delete evaluators[i];

    return 0;
}
