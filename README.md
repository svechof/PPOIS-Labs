# Лабораторная работа №1 — основы ООП

Консольное приложение на C++17 с двумя независимыми классами:

- `tic_tac_toe::TicTacToe` — игровое поле «Крестики-нолики» размером от 3×3 до 10×10;
- `polynomial::Polynomial` — многочлен от одной переменной с арифметическими операциями.

Доменная логика отделена от консольного интерфейса (`lab1_cli`).

## Требования

- CMake 3.20 или новее;
- компилятор с поддержкой C++17 (g++ 11+ или clang++ 14+);
- Git и доступ к интернету для первоначальной загрузки GoogleTest.

## Сборка и запуск

Команды выполнять из корня репозитория.

```bash
cmake -S lab1 -B lab1/build
cmake --build lab1/build --parallel
./lab1/build/bin/lab1_cli
```

## Тесты

```bash
ctest --test-dir lab1/build --output-on-failure
```

Тесты находятся в `lab1/tests/`: `test_tic_tac_toe.cpp`, `test_polynomial.cpp` и `test_cli.cpp`.

## Документация API

Сгенерировать документацию Doxygen и открыть её на macOS:

```bash
doxygen lab1/Doxyfile
open lab1/docs/html/index.html
```

На Linux вместо `open` можно использовать `xdg-open lab1/docs/html/index.html`.

## Релизы и артефакты

Workflow в `.github/workflows/lab1.yml` собирает архив `lab1-cli-linux-x86_64.tar.gz` при отправке тега версии с префиксом `v`. Архив сохраняется в артефактах запуска GitHub Actions и прикрепляется к GitHub Release.

После проверки изменений и успешных CI-проверок релиз запускается тегом. Номер версии каждый раз новый, уже использованный тег повторно ставить нельзя:

```bash
git tag v1.0.1
git push origin v1.0.1
```

Артефакт GitHub Actions хранится ограниченное время; прикреплённый к опубликованному релизу архив остаётся доступен в разделе **Releases**.

## Проверка по чеклисту

Команды выполнять из корня репозитория.

### 1. Репозиторий и процесс

**Один репозиторий на GitHub, доступный преподавателю.** Проверить на GitHub: Settings, Collaborators (для приватного репозитория).

**Папки `lab1`, `lab2`, `lab3`, `lab4`.**

```bash
ls -d lab1 lab2 lab3 lab4
```

**Нет лишних файлов, есть `.gitignore`.** Оба вывода должны быть пустыми:

```bash
git ls-files | grep -E "DS_Store|build|docs/html"
git status --short
```

**Работа в feature-ветке, в `main` через одобренный Pull Request.** Ветки, затем вкладка Pull requests на GitHub:

```bash
git branch -a
```

**Содержательные сообщения коммитов.** Список коммитов, которые войдут в Pull Request:

```bash
git log --oneline origin/main..HEAD
```

### 2. Тестирование и сборка

**Проект собирается из консоли.**

```bash
cmake -S lab1 -B lab1/build
cmake --build lab1/build --parallel
```

**Тесты запускаются из консоли.** Нужно ожидать 122 успешных теста из 122:

```bash
ctest --test-dir lab1/build --output-on-failure
```

**Покрытие больше 90%.** Отдельная сборка с инструментацией, отчёт в `lab1/coverage/project.html`:

```bash
cmake -S lab1 -B lab1/build-coverage -DCMAKE_BUILD_TYPE=Debug -DLAB1_COVERAGE=ON
cmake --build lab1/build-coverage --parallel
ctest --test-dir lab1/build-coverage
bash lab1/scripts/coverage.sh lab1/build-coverage project
```

**CI запускает тесты и проверяет покрытие.** Вкладка Actions, последний запуск: зелёные `Build and test (GCC)`, `Build and test (Clang)`, `ASan and UBSan`, `Coverage over 90 percent`.

**CI проверяет качество кода.** В том же запуске зелёная задача `Format and static analysis`.

**CI собирает артефакт и публикует его в Releases.** Тег версии запускает публикацию:

```bash
git tag v1.0.1
git push origin v1.0.1
```

**Артефакт из Releases запускается независимо от среды разработки.** Скачать архив с вкладки Releases и распаковать:

```bash
tar xzf lab1-cli-linux-x86_64.tar.gz
```

### 3. Консольный интерфейс

**Есть меню, которое показывает функциональность предметной области.**

```bash
./lab1/build/bin/lab1_cli
./lab1/build/bin/lab1_cli < lab1/docs/demo/S1.in
bash lab1/scripts/smoke_test.sh lab1/build/bin/lab1_cli
```

**Консольный интерфейс отделён от предметной области.**

```bash
bash lab1/scripts/check_independence.sh
```

### 4. Качество кода

**Нет магических чисел, вложенность не больше 3, функции не длиннее 20 строк.** Эти три пункта проверяет `clang-tidy` (пороги в `lab1/.clang-tidy`). Нужна папка `lab1/build-lint` с `compile_commands.json`:

```bash
cmake -S lab1 -B lab1/build-lint -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
$(brew --prefix llvm)/bin/clang-tidy -p lab1/build-lint -quiet lab1/src/tic_tac_toe/tic_tac_toe.cpp lab1/src/polynomial/polynomial.cpp lab1/cli/cli.cpp lab1/cli/main.cpp
```

**Строки не длиннее 150 символов, нет `TODO`, нет имён `temp`, `buffer`, `help`.**

```bash
bash lab1/scripts/check_style.sh
```

**Единый стиль форматирования.** Вывод должен быть пустым:

```bash
find lab1/include lab1/src lab1/cli lab1/tests -type f \( -name '*.h' -o -name '*.cpp' \) -print0 | xargs -0 clang-format --dry-run --Werror
```

**Нет закомментированного кода.** Вывод должен быть пустым:

```bash
grep -rnE "^[[:space:]]*//([^/].*)?;[[:space:]]*$" lab1/include lab1/src lab1/cli
```

**Нет лишних абстракций и длинных цепочек вызовов.** Проверяется просмотром кода.

### 5. Лабораторная №1

**Вариант реализован полностью.** Тесты из пункта 2 и методы:

- крестики-нолики (`lab1/include/tic_tac_toe/tic_tac_toe.h`): `operator[]` для чтения и записи, `can_place`, `place`, `winner`;
- многочлен (`lab1/include/polynomial/polynomial.h`): `operator[]`, `operator()`, `+`, `-`, `*`, `/`, `+=`, `-=`, `*=`, `/=`.

**Документация Doxygen.** Код возврата 0 и ни одного предупреждения:

```bash
doxygen lab1/Doxyfile; echo $?
open lab1/docs/html/index.html
```

**Консольная программа с меню для проверки класса.** См. пункт 3.

**Копирование, присваивание, освобождение ресурсов.** Конструктор копирования и `operator=` через временный объект и `swap`. Клетки поля лежат в `std::vector` с аллокатором `detail::NewArrayAllocator`, коэффициенты многочлена в `std::vector<double>`, ручного `delete` нет.

**Сравнение и ввод-вывод.** `operator==` и `operator!=`, `operator>>` и `operator<<` у обоих классов.
