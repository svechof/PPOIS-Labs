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

После каждого push в `main` или `feature/lab1` (если менялись файлы в `lab1`, `README.md` или workflow) и успешных проверок workflow `.github/workflows/lab1.yml` автоматически публикует в **Releases** пре-релиз `latest`. Он пересоздаётся при каждом push и содержит готовые программы без установки чего-либо:

- `lab1_cli-macos-universal`: macOS, Apple Silicon и Intel;
- `lab1_cli-linux-x86_64`: статическая сборка для Linux;
- `SHA256SUMS`: контрольные суммы;
- `lab1-docs.zip`: HTML-документация Doxygen.

Тег версии (`git tag v1.0.2 && git push origin v1.0.2`) публикует отдельный релиз с этим номером. Использованный тег повторно ставить нельзя. «Source code (zip)» и «Source code (tar.gz)» GitHub добавляет к любому релизу сам, это исходники коммита.

Запуск на macOS из папки со скачанным файлом:

```bash
chmod +x lab1_cli-macos-universal
./lab1_cli-macos-universal
```

Если macOS блокирует скачанный файл: `xattr -d com.apple.quarantine lab1_cli-macos-universal`.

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

**Покрытие больше 90%.** Отдельная сборка с инструментацией. Скрипт выводит в консоль покрытие строк по файлам и сохраняет текстовый отчёт в `lab1/coverage/project.txt`:

```bash
cmake -S lab1 -B lab1/build-coverage -DCMAKE_BUILD_TYPE=Debug -DLAB1_COVERAGE=ON
cmake --build lab1/build-coverage --parallel
ctest --test-dir lab1/build-coverage
bash lab1/scripts/coverage.sh lab1/build-coverage project
```

**CI запускает тесты и проверяет покрытие.** Вкладка Actions, последний запуск: зелёные `Build and test (GCC)`, `Build and test (Clang)`, `ASan and UBSan`, `Coverage over 90 percent`.

**CI проверяет качество кода.** В том же запуске зелёная задача `Format and static analysis`.

**CI собирает артефакт и публикует его в Releases.** Каждый push в `main` или `feature/lab1` публикует релиз `latest`, тег версии публикует релиз с номером (команды в разделе «Релизы и артефакты»). Проверка: вкладка Actions, задачи `Publish GitHub Release` и `Download and verify published release`.

**Артефакт из Releases запускается независимо от среды разработки.** Скачать с вкладки Releases и запустить без Docker (macOS):

```bash
chmod +x lab1_cli-macos-universal
./lab1_cli-macos-universal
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

**Вариант реализован полностью (1.5.1 и 1.6.2).** Проверяют тесты из пункта 2. Методы:

- крестики-нолики (`lab1/include/tic_tac_toe/tic_tac_toe.h`): `can_place`, `operator[]` для чтения и записи, `place`, `winner`. Размер квадратного поля задаётся при создании, допустимы значения 3–10, остальные отклоняются исключением `InvalidBoardSizeError`;
- многочлен (`lab1/include/polynomial/polynomial.h`): создание по степени и массиву коэффициентов, `operator[]`, `operator()`, `+`, `-`, `*`, `/`, `+=`, `-=`, `*=`, `/=`.

**Документация штатным генератором (Doxygen).** Код возврата 0 и ни одного предупреждения:

```bash
doxygen lab1/Doxyfile; echo $?
open lab1/docs/html/index.html
```

**Консольная программа с меню для проверки класса.** Главное меню: 1 крестики-нолики, 2 многочлен, 0 выход. В подменю 10 и 13 пунктов, через них доступны все операции классов. Запуск и сценарии S1–S3 см. пункт 3.

**Класс инкапсулирован, UI отделён от реализации.** Данные лежат в `private` (`size_` и `cells_` у доски, `coefficients_` у многочлена), доступ идёт через методы, которые проверяют аргументы и бросают собственные исключения. Интерфейс целиком в `lab1/cli`, предметная область в `lab1/include` и `lab1/src`:

```bash
grep -n "private:" lab1/include/*/*.h
bash lab1/scripts/check_independence.sh
```

**Копирование, присваивание, освобождение ресурсов.** Конструктор копирования и `operator=` через временный объект и `swap`. Клетки поля лежат в `std::vector` с аллокатором `detail::NewArrayAllocator`, коэффициенты многочлена в `std::vector<double>`, ручного `delete` нет.

**Сравнение и ввод-вывод.** `operator==` и `operator!=`, `operator>>` и `operator<<` у обоих классов.

**Класс и UI независимы, объявление отделено от реализации.** Предметная область не включает заголовки интерфейса и не использует `std::cin` и `std::cout`: ввод-вывод идёт через `std::istream&` и `std::ostream&`. Интерфейс пользуется только публичными методами. Объявления лежат в `.h` (`lab1/include`, `lab1/cli/cli.h`), реализации в `.cpp` (`lab1/src`, `lab1/cli/cli.cpp`). CMake собирает каждый домен отдельной библиотекой (`tic_tac_toe`, `polynomial`).

**Перенос требований для языка, отличного от C++.** Не применимо: проект написан на C++17, используются `.h`/`.cpp` и перегрузка операторов.

