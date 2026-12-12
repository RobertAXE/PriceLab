# PriceLab

**Консольное приложение для количественного анализа исторических цен финансовых инструментов.**

Версия 0.2 — учебный проект курса «Программная инженерия и C++ для количественного анализа и алгоритмической торговли».

[![CI](https://github.com/RobertAXE/PriceLab/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/RobertAXE/PriceLab/actions/workflows/ci.yml)

## Возможности

PriceLab читает локальный CSV с историческими ценами закрытия одного инструмента, проверяет данные и рассчитывает:

- общую ценовую доходность;
- периодические доходности между соседними наблюдениями;
- волатильность (выборочное стандартное отклонение доходностей за период, без годового пересчёта);
- максимальную просадку относительно предыдущих максимумов.

Программа не требует базы данных, сервера или графического интерфейса. Экспорт результатов и дополнительные источники данных предусмотрены как направления развития. Это учебный аналитический инструмент, не торговая система.

## Быстрый старт

Понадобятся Git, CMake 3.20+, компилятор C++17, инструмент сборки и доступ к GitHub для загрузки зависимостей при первой конфигурации. GoogleTest и Google Benchmark подключаются автоматически через CMake FetchContent с зафиксированными версиями.

### Windows (PowerShell)

Проверенное окружение: Visual Studio Build Tools 2026 с компонентами C++ и Windows SDK.

```powershell
git clone https://github.com/RobertAXE/PriceLab.git
cd PriceLab
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
.\build\Release\pricelab.exe data/example.csv --returns
```

Если установлен другой совместимый генератор CMake, используйте его и отдельный каталог сборки.

### Linux

Проверенное окружение: Ubuntu 24.04, GCC 13.3.0.

```bash
git clone https://github.com/RobertAXE/PriceLab.git
cd PriceLab
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
./build/pricelab data/example.csv --returns
```

## Формат входных данных

CSV с заголовком `date,close`, датой YYYY-MM-DD и положительной конечной ценой в десятичной записи. Даты должны строго возрастать, необходимо минимум три записи. Демонстрационный файл содержит синтетические данные.

```csv
date,close
2026-01-12,100
2026-01-13,120
2026-01-14,90
2026-01-15,110
```

Результат запуска с `--returns`:

```text
PriceLab v0.2
Observations: 4
Total Return: 10.00%
Volatility (per period): 26.65%
Maximum Drawdown: 25.00%
Periodic Returns:
  1: 20.00%
  2: -25.00%
  3: 22.22%
```

Без флага `--returns` выводится сводный отчёт. Флаг `--help` показывает справку. При некорректных данных программа выводит диагностику в stderr и завершает работу с ненулевым кодом: 1 — ошибка чтения или расчёта, 2 — неверные аргументы.

## Архитектура

Модульный монолит: один исполняемый файл и две библиотеки CMake.

| Компонент | Ответственность |
| --- | --- |
| `pricelab_core` | Финансовые вычисления, независимо от ввода-вывода |
| `pricelab_data` | Чтение и валидация CSV |
| `pricelab` | CLI, управление сценарием анализа и вывод отчёта |

```text
PriceLab/
  include/pricelab/     Публичные заголовочные файлы
  src/                  Реализация модулей и CLI
  data/                 Демонстрационный CSV
  tests/                Unit-тесты и сквозные тесты
  benchmarks/           Измерение производительности
  docs/                 Инженерная документация и Doxyfile
  .github/workflows/    GitHub Actions
  CMakeLists.txt        Сборка
  AGENTS.md             Правила работы ИИ-агента
  .clang-format         Настройки форматирования C++
```

## Тестирование и производительность

Windows:

```powershell
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pricelab_benchmarks.exe --benchmark_min_time=0.1s
```

Linux:

```bash
ctest --test-dir build --output-on-failure
./build/pricelab_benchmarks --benchmark_min_time=0.1s
```

На версии fe8eda0 успешно пройдены 31 из 31 автоматизированных тестов (24 unit-теста и 7 сквозных) на Windows и Linux. Медиана времени полного анализа 100 000 синтетических цен в Release: 0,849 мс на Windows и 0,913 мс на Linux. Целевой предел — 1 000 мс. Чтение CSV и вывод не входят в замер. Методика, окружения и ограничения описаны в отчёте о производительности.

## CI/CD и документация

При каждом push GitHub Actions собирает проект на Linux, запускает тесты и бенчмарки, генерирует Doxygen. После успешной проверки основной ветки документация публикуется на GitHub Pages.

Для локальной генерации HTML установите Doxygen и из корня проекта выполните `doxygen docs/Doxyfile`. Результат — `build/docs/html/index.html`.

| Документ | Содержание |
| --- | --- |
| [Требования](https://github.com/RobertAXE/PriceLab/blob/main/docs/requirements.md) | Функциональные и технические требования, критерии приёмки |
| [Архитектура](https://github.com/RobertAXE/PriceLab/blob/main/docs/architecture.md) | Компоненты, диаграммы, альтернативы и обоснование выбора |
| [Тестирование](https://github.com/RobertAXE/PriceLab/blob/main/docs/testing.md) | Стратегия и связь тестов с требованиями |
| [Производительность](https://github.com/RobertAXE/PriceLab/blob/main/docs/performance.md) | Методика, фактические измерения и выводы |
| [Стиль кода](https://github.com/RobertAXE/PriceLab/blob/main/docs/code_style.md) | Правила оформления и сопровождения |
| [Doxygen API](https://robertaxe.github.io/PriceLab/) | Документация публичного интерфейса |
| [GitHub Actions](https://github.com/RobertAXE/PriceLab/actions) | Журналы автоматических проверок |

## Стек

C++17 · CMake · GoogleTest · Google Benchmark · Doxygen · GitHub Actions.
