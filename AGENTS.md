# AGENTS.md

## Назначение

PriceLab — учебное консольное приложение на C++17 для анализа ценовых рядов из CSV. Поддерживай простоту, читаемость, воспроизводимость и соответствие требованиям.

## Структура

- `src/analysis.cpp`, `include/pricelab/analysis.hpp` — финансовые вычисления.
- `src/csv_reader.cpp`, `include/pricelab/csv_reader.hpp` — чтение и валидация данных.
- `src/main.cpp` — CLI.
- `tests/` — GoogleTest и сквозные CTest-сценарии.
- `benchmarks/` — Google Benchmark.
- `data/` — демонстрационные данные.
- `docs/` — требования, архитектура, тестирование, производительность, стиль и Doxygen.
- `.github/workflows/` — CI/CD.

## Команды проверки

Windows (PowerShell):

```powershell
cmake -S . -B build -G "Visual Studio 18 2026" -A x64
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\Release\pricelab.exe data/example.csv --returns
.\build\Release\pricelab_benchmarks.exe --benchmark_min_time=0.1s
```

Linux:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 2
ctest --test-dir build --output-on-failure
./build/pricelab data/example.csv --returns
./build/pricelab_benchmarks --benchmark_min_time=0.1s
```

Генерация документации при установленном Doxygen: `doxygen docs/Doxyfile`.

## Правила работы

- Перед изменениями изучи [требования](docs/requirements.md), [архитектуру](docs/architecture.md) и [стиль кода](docs/code_style.md).
- Сохраняй независимость аналитического ядра от формата данных, файловой системы и CLI.
- Используй C++17, стандартную библиотеку и существующие зависимости. Не вводи абстракции без необходимости.
- При изменении поведения добавляй тесты для типовых, граничных и ошибочных сценариев. Не ослабляй тесты для получения успешного результата.
- Перед завершением задачи собери проект и запусти тесты. Если запуск недоступен, явно сообщи об этом и укажи команды проверки.
- Обновляй документацию и Doxygen-комментарии при изменении публичного API или требований.
- Не меняй CI/CD и версии зависимостей без запроса; не изменяй посторонние файлы.
- Не коммить и не отправляй изменения без явного разрешения пользователя.
- Не заявляй о результатах тестов и измерений, которые не были фактически получены.
- Документация — на русском, идентификаторы, сообщения CLI и коммиты — на английском.
