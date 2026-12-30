#pragma once

#include <cstddef>
#include <utility>

#include "Generator.h"
#include "Matrix.h"

namespace miit::algebra
{
    /**
     * @brief Базовый абстрактный класс задания
     *
     * Содержит матрицу. В конструкторе сразу создаётся матрица нужного размера
     * и заполняется через переданный генератор.
     * Конкретные задания переопределяют solve().
     */
    class Exercise
    {
    protected:
        /** @brief Матрица, с которой работает задание */
        Matrix<int> matrix;

    public:
        /**
         * @brief Конструктор
         * @param rowCount Количество строк матрицы
         * @param columnCount Количество столбцов матрицы
         * @param gen Генератор значений (ссылка на объект производного класса)
         * @details Сначала создаётся матрица, затем вызывается matrix.fill(gen)
         */
        Exercise(const std::size_t rowCount, const std::size_t columnCount, const Generator& gen)
            : matrix(rowCount, columnCount)
        {
            this->matrix.fill(gen);
        }

        /**
         * @brief Конструктор из уже готовой матрицы
         * @param source Готовая матрица; она перемещается во внутреннее поле
         * @details Нужен, чтобы второе задание работало с ИСХОДНОЙ матрицей,
         * а не с результатом первого задания. Это делает два пункта варианта
         * независимыми, как и требует условие.
         */
        explicit Exercise(Matrix<int> source)
            : matrix(std::move(source))
        {
        }

        /**
         * @brief Виртуальный деструктор по умолчанию
         */
        virtual ~Exercise() = default;

        /**
         * @brief Выполнить задание
         * @details Чисто виртуальный метод: обязателен к переопределению в наследниках
         */
        virtual void solve() = 0;

        /**
         * @brief Получить текущее состояние матрицы
         * @return Константная ссылка на внутреннюю матрицу (изменить её нельзя)
         */
        const Matrix<int>& getMatrix() const noexcept
        {
            return this->matrix;
        }
    };
}
