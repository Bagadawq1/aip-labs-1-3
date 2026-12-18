# Алгоритмизация и программирование. Лабораторные работы № 1–3

Трунов Богдан Евгеньевич, группа 1ИВТ2. Вариант 1.

[Исходные задания по курсу](https://github.com/dd-thomas/aip)

| № | Лабораторная работа | Отчёт | Для печати |
|:---:|:---|:---|:---|
| 1 | [Настройка окружения](EnvironmentTest/) | [Markdown](EnvironmentTest/report.md) | [PDF](EnvironmentTest/report.pdf) |
| 2 | [Модульное тестирование](BasicUT/) | [Markdown](BasicUT/report.md) | [PDF](BasicUT/report.pdf) |
| 3 | [Измерение времени сортировки](Benchmark/) | [Markdown](Benchmark/report.md) | [PDF](Benchmark/report.pdf) |

В каждой папке есть свой CMakeLists.txt, исходники и каталог results. Вопросы и ответы находятся в конце каждого отчёта. В корневом каталоге results лежат общие журналы конфигурации, сборки и проверок [Debug](results/ctest-debug.txt) и [Release](results/ctest-release.txt). В журналах путь до корня проекта сокращён до точки.

## Общая сборка в Linux

Требуются компилятор C++17, CMake 3.20 или новее и средство сборки. Сторонние библиотеки для этих трёх работ не нужны.

```bash
cmake -S . -B build/Debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/Debug
ctest --test-dir build/Debug -C Debug --output-on-failure
cmake -S . -B build/Release -DCMAKE_BUILD_TYPE=Release
cmake --build build/Release
ctest --test-dir build/Release -C Release --output-on-failure
```

## Общая сборка в Windows с Visual Studio

Пример команд для PowerShell при установленном генераторе Visual Studio и средствах разработки C++. Журналы в комплекте получены в Linux.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
.\build\EnvironmentTest\Debug\EnvironmentTest.exe
.\build\BasicUT\Debug\BasicUT.exe --mode mass --in 2 --ct 4
.\build\Benchmark\Release\BenchmarkUTRunner.exe
```

## Отдельная сборка

Вместо всей папки можно открыть в VS Code любой из трёх проектов. Из корня проекта для второй работы в Linux подойдут следующие команды.

```bash
cmake -S BasicUT -B build/basic -DCMAKE_BUILD_TYPE=Debug
cmake --build build/basic
ctest --test-dir build/basic --output-on-failure
```
