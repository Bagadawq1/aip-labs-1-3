# Лабораторная работа № 1

## Настройка окружения и параметры сборки

**Выполнил** Трунов Богдан Евгеньевич  
**Группа** 1ИВТ2  **Вариант** 1  
**Задание** [dd-thomas/aip — EnvironmentTest](https://github.com/dd-thomas/aip/tree/83b206ef453d776fad2977f822af338df34a425f/EnvironmentTest/manual)  
**Код** [Коммит 6efb6bde30](https://github.com/Bagadawq1/aip-labs-1-3/commit/6efb6bde305cd4beb6aaeb874857e5999276b314)

## Цель работы

Собрать программу с помощью CMake и проверить, как выбранные настройки отражаются в её выводе.

## Выполненная работа

1. Запустил исходную программу и проверил, что в консоли появилась строка `EnvironmentTest OK`.
2. В [main.cpp](src/main.cpp) добавил вывод имени и версии компилятора, стандарта C++, режима сборки и разрядности указателя.
3. В [CMakeLists.txt](CMakeLists.txt) установил C++17. Для MSVC добавил параметр `/Zc:__cplusplus`. При контрольной сборке с C++14 макрос `__cplusplus` имел значение 201402, после перехода на C++17 — 201703.
4. Создал отдельные каталоги для Debug и Release. Включил запуск программы через CTest и проверку приветствия.
5. Проверил правило `build/` в `.gitignore`. Команда `git check-ignore` показала, что исполняемый файл попадает под это правило.

## Сборка и запуск

Команды выполняются из корня проекта. Использованы Debian GNU/Linux 13, GCC 14.2.0, CMake 3.31.6 и Git 2.56.1.

```bash
cmake -S . -B build/Debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build/Debug
ctest --test-dir build/Debug -C Debug --output-on-failure

cmake -S . -B build/Release -DCMAKE_BUILD_TYPE=Release
cmake --build build/Release
ctest --test-dir build/Release -C Release --output-on-failure
```

В Linux исполняемый файл для отладки находится в `build/Debug/EnvironmentTest/EnvironmentTest`. Для запуска второй сборки в пути нужно заменить `Debug` на `Release`.

### Проверка исключения файлов сборки

```text
$ git check-ignore -v build/Debug/EnvironmentTest/EnvironmentTest
.gitignore:1:build/  build/Debug/EnvironmentTest/EnvironmentTest
```

<!-- page -->

## Проверка результатов

### Конфигурация CMake

```text
$ cmake -S . -B build/Debug -DCMAKE_BUILD_TYPE=Debug
-- The CXX compiler identification is GNU 14.2.0
-- Detecting CXX compiler ABI info
-- Detecting CXX compiler ABI info - done
-- Check for working CXX compiler: /usr/bin/c++ - skipped
-- Detecting CXX compile features
-- Detecting CXX compile features - done
-- Configuring done (0.3s)
-- Generating done (0.0s)
-- Build files have been written to: ./build/Debug

Exit code: 0
```

### Запуск в Debug

```text
$ ./build/Debug/EnvironmentTest/EnvironmentTest
EnvironmentTest OK
Compiler: GCC 14.2.0
__cplusplus: 201703
Build: Debug
Pointer size: 64 bits

Exit code: 0
```

### Запуск в Release

```text
$ ./build/Release/EnvironmentTest/EnvironmentTest
EnvironmentTest OK
Compiler: GCC 14.2.0
__cplusplus: 201703
Build: Release
Pointer size: 64 bits

Exit code: 0
```

### Проверка через CTest

```text
1/3 Test #1: EnvironmentTest ..................   Passed    0.00 sec
100% tests passed, 0 tests failed out of 3
```

Полные журналы CTest для общей сборки — [Debug](../results/ctest-debug.txt) и [Release](../results/ctest-release.txt). Вывод программы в двух конфигурациях — [Debug](results/tests-debug.txt) и [Release](results/tests-release.txt).

## Вывод

Обе программы завершились с кодом 0. Компилятор, стандарт и разрядность совпали. Изменилось только поле `Build`, поскольку в конфигурации Release определён макрос `NDEBUG`.

<!-- page -->

## Ответы на контрольные вопросы

### 1. Какую роль выполняют редактор, компилятор и компоновщик?

В редакторе пишут и меняют код. Компилятор переводит файлы C++ в объектные файлы. Компоновщик связывает их с библиотеками и создаёт программу, которую можно запустить.

### 2. Зачем нужны две команды CMake?

Команда `cmake -S . -B build` читает правила проекта и готовит каталог сборки. Команда `cmake --build build` запускает саму сборку. Если изменился только код, обычно достаточно второй команды.

### 3. Как определяется компилятор?

Препроцессор проверяет макросы `__clang__`, `_MSC_VER` и `__GNUC__`. Например, у GCC три числа версии берутся из макросов `__GNUC__`, `__GNUC_MINOR__` и `__GNUC_PATCHLEVEL__`.

### 4. Чем отличаются Debug и Release?

В Debug удобно идти по программе пошагово и смотреть значения переменных. В Release компилятор включает оптимизацию. Для двух проверенных сборок наличие `NDEBUG` указывает на Release. Если определить макрос вручную, такая проверка может ошибиться.

### 5. Почему программа печатает 201703?

Это значение макроса `__cplusplus` для стандарта C++17. В MSVC параметр `/Zc:__cplusplus` включает вывод значения, соответствующего выбранному стандарту.

### 6. Зачем умножать размер указателя на CHAR_BIT?

`sizeof(void*)` даёт число байтов, а `CHAR_BIT` — число битов в одном байте. У полученной программы указатель занимает 8 байтов. В итоге 8 × 8 = 64 бита.

### 7. Что означает код завершения 0?

`return 0` в конце `main()` сообщает системе, что программа завершилась успешно. Для этой работы CTest также проверяет наличие строки `EnvironmentTest OK`.

### 8. Для чего нужен файл .gitignore?

Он позволяет Git пропускать новые файлы, созданные при сборке. Правило `build/` действует на соответствующие каталоги. Для уже добавленных в Git файлов одного правила недостаточно.
