# Лабораторная работа №2 — крупный ООП-проект

Консольное приложение на C++17 с предметной областью «Аудио коллекция».
Доменная библиотека `audio_collection` (пространство имён `audio_collection`) содержит 50 классов и 15 классов
исключений. Классы объединены в модули:

- **Catalog**: исполнители, жанры, форматы, треки, альбомы, оценки, тексты, обложки, теги, лейблы, участники записи;
- **Storage**: аудиофайлы, папки, устройства хранения, библиотека, импорт, экспорт, поиск дубликатов, сканер файлов;
- **Playback**: плейлисты, очередь воспроизведения, плеер, сеансы, история, эквалайзер, закладки;
- **Collector**: коллекционер, список желаний, магазин, покупки, подписка, отзывы, статистика, рекомендации;
- **Services**: поиск, редактор тегов, конвертер форматов, нормализатор громкости, ссылки обмена, резервные копии,
  уведомления, настройки.

Классы связаны напрямую: поле-указатель или ссылка на другой класс, либо параметр метода (например, `Album` хранит
`Artist` и `Track`, `Player` хранит `PlaybackQueue` и `Equalizer`, `Purchase` связывает `Store` и `Album`).
Доменная логика не зависит от консольного интерфейса (`lab2_cli`): в ней нет `std::cin` и `std::cout`, ввод-вывод идёт
только через потоки. Правило «1 класс = 1 файл»: у каждого класса свой `.h` в `lab2/include/audio_collection/` и
свой `.cpp` в `lab2/src/audio_collection/` (исключения лежат в подпапке `exceptions`).

## Требования

- CMake 3.20 или новее;
- компилятор с поддержкой C++17 (g++ 11+ или clang++ 14+);
- Git и доступ к интернету для первоначальной загрузки GoogleTest;
- для документации Doxygen и Graphviz, для покрытия gcovr.

## Сборка и запуск

Команды выполнять из корня репозитория.

```bash
cmake -S lab2 -B lab2/build
cmake --build lab2/build --parallel
./lab2/build/bin/lab2_cli
```

В меню шесть сценариев: каталог, библиотека и хранение, плейлисты и воспроизведение, покупки и рекомендации,
поиск и настройки, сервисы. Опции CMake: `LAB2_BUILD_TESTS`, `LAB2_SANITIZE`, `LAB2_COVERAGE`, `LAB2_STATIC`.

## Тесты

```bash
ctest --test-dir lab2/build --output-on-failure
```

Тесты находятся в `lab2/tests/` и сгруппированы по модулям: `test_catalog.cpp`, `test_storage.cpp`,
`test_playback.cpp`, `test_collector.cpp`, `test_services.cpp` и `test_cli.cpp`. Всего 57 тестов.

## Документация API

Сгенерировать документацию Doxygen и открыть её на macOS:

```bash
doxygen lab2/Doxyfile
open lab2/docs/html/index.html
```

На Linux вместо `open` можно использовать `xdg-open lab2/docs/html/index.html`. В Doxyfile включён `WARN_AS_ERROR`.

## Релизы и артефакты

После каждого push в `main` или `feature/lab2` (если менялись файлы в `lab2`, `README.md` или workflow) и успешных
проверок workflow `.github/workflows/lab2.yml` автоматически публикует в **Releases** пре-релиз `lab2-latest`. Он
пересоздаётся при каждом push и содержит готовые программы без установки чего-либо:

- `lab2_cli-macos-universal`: macOS, Apple Silicon и Intel;
- `lab2_cli-linux-x86_64`: статическая сборка для Linux;
- `SHA256SUMS`: контрольные суммы;
- `lab2-docs.zip`: HTML-документация Doxygen.

Тег `lab2-v*` (`git tag lab2-v1.0.0 && git push origin lab2-v1.0.0`) публикует отдельный релиз с этим номером.
Использованный тег повторно ставить нельзя. Теги лабы 1 (`latest`, `v*`) не пересекаются с тегами лабы 2.
«Source code (zip)» и «Source code (tar.gz)» GitHub добавляет к любому релизу сам.

Запуск на macOS из папки со скачанным файлом:

```bash
chmod +x lab2_cli-macos-universal
./lab2_cli-macos-universal
```

Если macOS блокирует скачанный файл: `xattr -d com.apple.quarantine lab2_cli-macos-universal`.

## Классы, поля, методы и ассоциации

В таблице учтены 50 доменных классов и 15 классов исключений. Поля — приватные поля класса. Методы — публичные
методы без конструкторов. Ассоциация — другой класс проекта, указанный в типе поля, параметра метода или конструктора
(у исключений — базовый класс `AudioCollectionException`). Пути указаны относительно `lab2/`.

| Класс | Файл (путь) | Поля | Методы | Ассоциации |
|---|---|---|---|---|
| Album | `include/audio_collection/Album.h` | 4 | 7 | Artist, SearchQuery, Track |
| AppSettings | `include/audio_collection/AppSettings.h` | 3 | 4 | — |
| Artist | `include/audio_collection/Artist.h` | 3 | 3 | — |
| AudioCollectionException | `include/audio_collection/exceptions/AudioCollectionException.h` | 0 | 0 | — |
| AudioFile | `include/audio_collection/AudioFile.h` | 4 | 6 | AudioFormat, Track |
| AudioFormat | `include/audio_collection/AudioFormat.h` | 3 | 3 | Duration |
| Backup | `include/audio_collection/Backup.h` | 4 | 3 | AudioFile, StorageDevice |
| BackupPolicy | `include/audio_collection/BackupPolicy.h` | 3 | 5 | — |
| Bookmark | `include/audio_collection/Bookmark.h` | 3 | 3 | — |
| Collector | `include/audio_collection/Collector.h` | 3 | 3 | Library |
| CoverArt | `include/audio_collection/CoverArt.h` | 3 | 3 | — |
| Credit | `include/audio_collection/Credit.h` | 3 | 3 | — |
| DuplicateFinder | `include/audio_collection/DuplicateFinder.h` | 3 | 3 | — |
| DuplicateTrackException | `include/audio_collection/exceptions/DuplicateTrackException.h` | 0 | 0 | AudioCollectionException |
| Duration | `include/audio_collection/Duration.h` | 2 | 2 | — |
| EmptyQueueException | `include/audio_collection/exceptions/EmptyQueueException.h` | 0 | 0 | AudioCollectionException |
| Equalizer | `include/audio_collection/Equalizer.h` | 2 | 2 | EqualizerPreset |
| EqualizerPreset | `include/audio_collection/EqualizerPreset.h` | 3 | 3 | — |
| ExportJob | `include/audio_collection/ExportJob.h` | 3 | 3 | — |
| FileScanner | `include/audio_collection/FileScanner.h` | 3 | 3 | — |
| FormatConverter | `include/audio_collection/FormatConverter.h` | 3 | 3 | Duration |
| Genre | `include/audio_collection/Genre.h` | 3 | 2 | — |
| ImportFailedException | `include/audio_collection/exceptions/ImportFailedException.h` | 0 | 0 | AudioCollectionException |
| ImportJob | `include/audio_collection/ImportJob.h` | 3 | 3 | — |
| InsufficientStorageException | `include/audio_collection/exceptions/InsufficientStorageException.h` | 0 | 0 | AudioCollectionException |
| InvalidBitrateException | `include/audio_collection/exceptions/InvalidBitrateException.h` | 0 | 0 | AudioCollectionException |
| InvalidBookmarkException | `include/audio_collection/exceptions/InvalidBookmarkException.h` | 0 | 0 | AudioCollectionException |
| InvalidDurationException | `include/audio_collection/exceptions/InvalidDurationException.h` | 0 | 0 | AudioCollectionException |
| InvalidPlaylistEntryException | `include/audio_collection/exceptions/InvalidPlaylistEntryException.h` | 0 | 0 | AudioCollectionException |
| InvalidRatingException | `include/audio_collection/exceptions/InvalidRatingException.h` | 0 | 0 | AudioCollectionException |
| InvalidVolumeException | `include/audio_collection/exceptions/InvalidVolumeException.h` | 0 | 0 | AudioCollectionException |
| Label | `include/audio_collection/Label.h` | 3 | 2 | — |
| Library | `include/audio_collection/Library.h` | 3 | 6 | Album, SearchQuery |
| ListeningStats | `include/audio_collection/ListeningStats.h` | 3 | 3 | — |
| Lyrics | `include/audio_collection/Lyrics.h` | 3 | 4 | Track |
| Notification | `include/audio_collection/Notification.h` | 3 | 3 | — |
| PlayHistory | `include/audio_collection/PlayHistory.h` | 3 | 3 | Duration |
| PlaybackQueue | `include/audio_collection/PlaybackQueue.h` | 3 | 3 | Track |
| PlaybackSession | `include/audio_collection/PlaybackSession.h` | 3 | 3 | Duration |
| Player | `include/audio_collection/Player.h` | 3 | 6 | Equalizer, EqualizerPreset, PlaybackQueue, Track |
| Playlist | `include/audio_collection/Playlist.h` | 3 | 3 | PlaylistEntry |
| PlaylistEntry | `include/audio_collection/PlaylistEntry.h` | 3 | 6 | Track |
| Purchase | `include/audio_collection/Purchase.h` | 3 | 3 | Album, Store |
| PurchaseFailedException | `include/audio_collection/exceptions/PurchaseFailedException.h` | 0 | 0 | AudioCollectionException |
| Rating | `include/audio_collection/Rating.h` | 3 | 4 | Track |
| Recommendation | `include/audio_collection/Recommendation.h` | 3 | 3 | — |
| RecommendationEngine | `include/audio_collection/RecommendationEngine.h` | 3 | 5 | — |
| Review | `include/audio_collection/Review.h` | 3 | 3 | Album |
| SearchEngine | `include/audio_collection/SearchEngine.h` | 3 | 3 | Library, SearchQuery, Track |
| SearchQuery | `include/audio_collection/SearchQuery.h` | 3 | 4 | Genre |
| ShareLink | `include/audio_collection/ShareLink.h` | 3 | 4 | — |
| SmartPlaylist | `include/audio_collection/SmartPlaylist.h` | 3 | 2 | — |
| StorageDevice | `include/audio_collection/StorageDevice.h` | 3 | 3 | StorageFolder |
| StorageFolder | `include/audio_collection/StorageFolder.h` | 3 | 5 | AudioFile |
| Store | `include/audio_collection/Store.h` | 4 | 4 | Album |
| Subscription | `include/audio_collection/Subscription.h` | 3 | 3 | — |
| SubscriptionExpiredException | `include/audio_collection/exceptions/SubscriptionExpiredException.h` | 0 | 0 | AudioCollectionException |
| Tag | `include/audio_collection/Tag.h` | 3 | 2 | — |
| TagEditor | `include/audio_collection/TagEditor.h` | 2 | 3 | Genre, Track |
| Track | `include/audio_collection/Track.h` | 4 | 6 | AudioFormat, Duration, Genre, SearchQuery |
| TrackNotFoundException | `include/audio_collection/exceptions/TrackNotFoundException.h` | 0 | 0 | AudioCollectionException |
| UnsupportedFormatException | `include/audio_collection/exceptions/UnsupportedFormatException.h` | 0 | 0 | AudioCollectionException |
| VolumeNormalizer | `include/audio_collection/VolumeNormalizer.h` | 2 | 3 | — |
| Wishlist | `include/audio_collection/Wishlist.h` | 3 | 3 | WishlistItem |
| WishlistItem | `include/audio_collection/WishlistItem.h` | 3 | 5 | — |

## Описание доменных классов

Для каждого класса указаны назначение, поля и связанные классы (так же, как в таблице выше).

**Album** — Альбом исполнителя: хранит треки, считает общую длительность, не даёт добавить дубликат. Поля: `title_`, `release_year_`, `artist_`, `tracks_`. Связи: Artist, SearchQuery, Track.

**AppSettings** — Настройки приложения: язык, тема, громкость по умолчанию, сброс к исходным значениям. Поля: `language_`, `theme_`, `default_volume_`. Связи: —.

**Artist** — Исполнитель: вычисляет длительность карьеры и принадлежность к стране. Поля: `name_`, `country_`, `debut_year_`. Связи: —.

**AudioFile** — Файл трека на носителе: сравнивает размер, проверяет формат, расширение и помещение в папку. Поля: `path_`, `size_bytes_`, `track_`, `format_`. Связи: AudioFormat, Track.

**AudioFormat** — Формат (MP3, FLAC и т. д.) с битрейтом; оценивает размер файла для заданной длительности. Поля: `name_`, `bitrate_kbps_`, `lossless_`. Связи: Duration.

**Backup** — Резервная копия на устройстве: принимает файлы, учитывает уже занятое место и бросает исключение при нехватке места. Поля: `name_`, `device_`, `file_count_`, `used_mb_`. Связи: AudioFile, StorageDevice.

**BackupPolicy** — Политика копирования: пора ли делать копию, можно ли хранить ещё одну, нужно ли сжатие. Поля: `interval_days_`, `max_copies_`, `compress_`. Связи: —.

**Bookmark** — Закладка в треке: проверка близости позиции, обновление позиции. Поля: `label_`, `position_seconds_`, `note_`. Связи: —.

**Collector** — Коллекционер: связан с библиотекой, меняет почту, считает альбомы. Поля: `name_`, `email_`, `library_`. Связи: Library.

**CoverArt** — Обложка: проверяет квадратность, разрешение и поддерживаемый формат файла. Поля: `file_path_`, `width_px_`, `height_px_`. Связи: —.

**Credit** — Участник записи трека: роль и расчёт роялти. Поля: `person_name_`, `role_`, `royalty_percent_`. Связи: —.

**DuplicateFinder** — Поиск дубликатов: сравнивает тексты двух песен и считает долю совпадений. Поля: `matches_found_`, `compared_pairs_`, `similarity_threshold_`. Связи: —.

**Duration** — Длительность в минутах и секундах: перевод в секунды и сложение. Поля: `minutes_`, `seconds_`. Связи: —.

**Equalizer** — Эквалайзер плеера: применяет пресет и сбрасывается к исходному состоянию. Поля: `preset_`, `enabled_`. Связи: EqualizerPreset.

**EqualizerPreset** — Пресет эквалайзера: усиление баса и высоких частот, проверка «плоского» звучания. Поля: `name_`, `bass_gain_`, `treble_gain_`. Связи: —.

**ExportJob** — Экспорт файлов: считает прогресс и завершённость. Поля: `target_path_`, `exported_count_`, `total_count_`. Связи: —.

**FileScanner** — Сканер папки: проверяет поддерживаемые расширения и учитывает найденные файлы. Поля: `root_path_`, `scanned_count_`, `supported_extensions_`. Связи: —.

**FormatConverter** — Конвертер форматов: оценивает размер результата и учитывает число конвертаций. Поля: `target_format_name_`, `converted_count_`, `target_bitrate_kbps_`. Связи: Duration.

**Genre** — Жанр: сравнение по названию и описание. Поля: `name_`, `description_`, `popularity_`. Связи: —.

**ImportJob** — Импорт файлов: учитывает успешные и неудачные, считает долю успеха, бросает ImportFailedException. Поля: `source_path_`, `imported_count_`, `failed_count_`. Связи: —.

**Label** — Лейбл: возраст и страна. Поля: `name_`, `country_`, `founded_year_`. Связи: —.

**Library** — Библиотека: набор альбомов, подсчёт треков и поиск по запросу. Поля: `name_`, `albums_`, `created_year_`. Связи: Album, SearchQuery.

**ListeningStats** — Статистика прослушиваний: минуты, число прослушиваний, любимый жанр. Поля: `total_minutes_`, `total_plays_`, `favorite_genre_name_`. Связи: —.

**Lyrics** — Текст песни: число слов, поиск слова, соответствие длительности трека. Поля: `track_`, `text_`, `language_`. Связи: Track.

**Notification** — Уведомление: прочтение, важность, краткий просмотр. Поля: `title_`, `message_`, `is_read_`. Связи: —.

**PlayHistory** — История прослушиваний с ограничением размера. Поля: `max_entries_`, `play_count_`, `total_seconds_`. Связи: Duration.

**PlaybackQueue** — Очередь воспроизведения: добавление треков и переход к следующему. Поля: `tracks_`, `current_index_`, `repeat_enabled_`. Связи: Track.

**PlaybackSession** — Сеанс прослушивания: учёт треков и времени, среднее время трека. Поля: `started_at_minute_`, `tracks_played_`, `total_seconds_`. Связи: Duration.

**Player** — Плеер: объединяет очередь и эквалайзер, запускает воспроизведение, меняет громкость. Поля: `volume_`, `queue_`, `equalizer_`. Связи: Equalizer, EqualizerPreset, PlaybackQueue, Track.

**Playlist** — Плейлист: набор записей, суммарная длительность. Поля: `name_`, `entries_`, `created_year_`. Связи: PlaylistEntry.

**PlaylistEntry** — Запись плейлиста: позиция, избранное, перемещение. Поля: `track_`, `position_`, `is_favorite_`. Связи: Track.

**Purchase** — Покупка альбома в магазине: стоимость, признак дорогой покупки, возврат. Поля: `store_`, `album_`, `price_paid_`. Связи: Album, Store.

**Rating** — Оценка трека 1–5 звёзд: сравнение и изменение оценки. Поля: `track_`, `stars_`, `comment_`. Связи: Track.

**Recommendation** — Рекомендация с оценкой: признак сильной и повышение оценки. Поля: `title_`, `reason_`, `score_`. Связи: —.

**RecommendationEngine** — Отбор рекомендаций по порогу и лимиту результатов. Поля: `min_score_`, `max_results_`, `uses_history_`. Связи: —.

**Review** — Отзыв на альбом: число слов, признак длинного отзыва. Поля: `author_`, `album_`, `text_`. Связи: Album.

**SearchEngine** — Поиск по библиотеке: ищет треки по запросу, ведёт счётчик поисков. Поля: `library_`, `last_query_`, `search_count_`. Связи: Library, SearchQuery, Track.

**SearchQuery** — Запрос: текст, жанр, минимальная длительность; проверяет название, жанр, длительность. Поля: `text_`, `genre_name_`, `min_duration_seconds_`. Связи: Genre.

**ShareLink** — Ссылка для обмена: срок действия, продление, учёт открытий. Поля: `url_`, `expires_in_days_`, `access_count_`. Связи: —.

**SmartPlaylist** — Умный плейлист: правило отбора по оценке и жанру. Поля: `name_`, `min_stars_`, `genre_name_`. Связи: —.

**StorageDevice** — Устройство хранения: папки и общий свободный объём. Поля: `name_`, `capacity_mb_`, `folders_`. Связи: StorageFolder.

**StorageFolder** — Папка: свободное место, проверка помещения файла, резервирование. Поля: `path_`, `capacity_mb_`, `used_mb_`. Связи: AudioFile.

**Store** — Магазин: каталог альбомов, поиск альбома, надёжность по оценке. Поля: `name_`, `country_`, `catalog_`, `review_score_`. Связи: Album.

**Subscription** — Подписка: оплаченные месяцы, продление, расчёт расходов, бросает SubscriptionExpiredException. Поля: `plan_name_`, `monthly_price_`, `paid_months_`. Связи: —.

**Tag** — Тег: распознавание по имени и краткое описание. Поля: `name_`, `description_`, `usage_count_`. Связи: —.

**TagEditor** — Редактор тегов: переименовывает трек и меняет жанр, ведёт счётчик правок. Поля: `track_`, `edited_count_`. Связи: Genre, Track.

**Track** — Трек: длительность, формат, жанр; оценка размера, сопоставление с запросом. Поля: `title_`, `duration_`, `format_`, `genre_`. Связи: AudioFormat, Duration, Genre, SearchQuery.

**VolumeNormalizer** — Нормализатор громкости: нужна ли коррекция и на сколько. Поля: `target_level_`, `processed_count_`. Связи: —.

**Wishlist** — Список желаний: элементы и итоговая цена. Поля: `owner_name_`, `items_`, `created_year_`. Связи: WishlistItem.

**WishlistItem** — Желаемый альбом: срочность, скидка, сравнение с альбомом. Поля: `album_title_`, `price_`, `priority_`. Связи: —.

## Исключения

Все собственные исключения наследуются от `AudioCollectionException` (наследник `std::runtime_error`). Каждое лежит
в своём файле `lab2/include/audio_collection/exceptions/<Имя>.h` и `lab2/src/audio_collection/exceptions/<Имя>.cpp`.
Сообщение `what()` содержит понятное описание ошибки и некорректное значение.

- `AudioCollectionException` — базовое исключение домена, наследник `std::runtime_error`;
- `InvalidDurationException` — конструктор `Duration`: отрицательные или некорректные минуты и секунды;
- `InvalidRatingException` — `Rating`: оценка вне диапазона 1–5;
- `InvalidBitrateException` — конструктор `AudioFormat`: неположительный битрейт;
- `UnsupportedFormatException` — конструктор `FormatConverter`: неподдерживаемый целевой формат;
- `DuplicateTrackException` — `Album::add_track`: трек уже есть в альбоме;
- `TrackNotFoundException` — `PlaybackQueue::next`: достигнут конец очереди, следующего трека нет;
- `EmptyQueueException` — `PlaybackQueue::next`: очередь пуста (так же срабатывает при `Player::start_playback`);
- `InsufficientStorageException` — `Backup::register_file`: на устройстве не хватает места;
- `ImportFailedException` — `ImportJob::success_rate`: ничего не импортировано;
- `PurchaseFailedException` — конструктор `Purchase`: цена меньше нуля;
- `SubscriptionExpiredException` — `Subscription::total_paid`: нет оплаченных месяцев;
- `InvalidVolumeException` — `Player` и `AppSettings`: громкость вне диапазона 0–100;
- `InvalidBookmarkException` — `Bookmark`: отрицательная позиция закладки;
- `InvalidPlaylistEntryException` — `PlaylistEntry`: некорректная позиция записи;

## Итоговая статистика

| Показатель | Значение |
|---|---|
| Классов всего | 65 |
| Из них доменных | 50 |
| Полей | 151 |
| Публичных методов | 177 |
| Содержательных поведений (без простых доступов) | не менее 160 |
| Ассоциаций | 41 (наследование исключений не считается) |
| Классов исключений | 15 (14 производных и базовое) |

Из 177 публичных методов лишь около 15 — простые доступы (`capacity_mb`, `album_count`, `searches_done` и т. п.),
остальные содержат логику домена: расчёты, проверки, изменение состояния, бросание исключений. Это больше 100
уникальных поведений.

## Проверка по чеклисту

Команды выполнять из корня репозитория.

### 1. Репозиторий и процесс

**Один репозиторий на GitHub, доступный преподавателю.** Settings, Collaborators (для приватного репозитория).

**Папки `lab1`, `lab2`, `lab3`, `lab4`.**

```bash
ls -d lab1 lab2 lab3 lab4
```

**Нет лишних файлов, есть `.gitignore`.** Оба вывода должны быть пустыми (папки `build`, `.deps`, `coverage`,
`docs/html` исключены через `.gitignore`):

```bash
git ls-files | grep -E "DS_Store|build|\.deps|docs/html|coverage"
git status --short
```

**Работа в feature-ветке, в `main` через одобренный Pull Request.**

```bash
git branch -a
```

**Содержательные сообщения коммитов.**

```bash
git log --oneline origin/main..HEAD
```

### 2. Тестирование и сборка

**Проект собирается из консоли.**

```bash
cmake -S lab2 -B lab2/build
cmake --build lab2/build --parallel
```

**Тесты запускаются из консоли.** Нужно ожидать 57 успешных тестов из 57:

```bash
ctest --test-dir lab2/build --output-on-failure
```

**Покрытие больше 90%.** Отдельная сборка с инструментацией. Скрипт выводит в консоль покрытие строк по файлам и сохраняет текстовый отчёт в `lab2/coverage/project.txt`:

```bash
cmake -S lab2 -B lab2/build-coverage -DCMAKE_BUILD_TYPE=Debug -DLAB2_COVERAGE=ON
cmake --build lab2/build-coverage --parallel
ctest --test-dir lab2/build-coverage
bash lab2/scripts/coverage.sh lab2/build-coverage project
```

**CI запускает тесты и проверяет покрытие.** Вкладка Actions, последний запуск workflow `lab2`: зелёные задачи сборки
и тестов (GCC и Clang), `ASan and UBSan`, `Coverage`.

**CI проверяет качество кода.** В том же запуске зелёная задача `Format and static analysis`.

**CI собирает артефакт и публикует его в Releases.** Каждый push в `main` или `feature/lab2` публикует релиз
`lab2-latest`, тег `lab2-v*` публикует релиз с номером. Проверка: вкладка Actions, задачи публикации релиза и
проверки опубликованного релиза.

**Артефакт из Releases запускается независимо от среды разработки.** Скачать с вкладки Releases и запустить без
Docker (macOS):

```bash
chmod +x lab2_cli-macos-universal
./lab2_cli-macos-universal
```

### 3. Консольный интерфейс

**Есть меню, которое показывает функциональность предметной области.**

```bash
./lab2/build/bin/lab2_cli
./lab2/build/bin/lab2_cli < lab2/docs/demo/S1.in
bash lab2/scripts/smoke_test.sh lab2/build/bin/lab2_cli
```

Сценарии `docs/demo/S1.in`–`S3.in` с ожидаемыми строками `S1.expected`–`S3.expected` проверяет `smoke_test.sh`.

**Консольный интерфейс отделён от предметной области.**

```bash
bash lab2/scripts/check_independence.sh
```

### 4. Качество кода

**Нет магических чисел, вложенность не больше 3, функции не длиннее 20 строк.** Эти пункты проверяет `clang-tidy`
(пороги в `lab2/.clang-tidy`). Нужна папка `lab2/build-lint` с `compile_commands.json`:

```bash
cmake -S lab2 -B lab2/build-lint -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
find lab2/src lab2/cli -name '*.cpp' -print0 | xargs -0 $(brew --prefix llvm)/bin/clang-tidy -p lab2/build-lint -quiet
```

**Строки не длиннее 150 символов, нет `TODO`, нет имён `temp`, `buffer`, `help`.**

```bash
bash lab2/scripts/check_style.sh
```

**Единый стиль форматирования.** Вывод должен быть пустым:

```bash
find lab2/include lab2/src lab2/cli lab2/tests -type f \( -name '*.h' -o -name '*.cpp' \) -print0 | xargs -0 clang-format --dry-run --Werror
```

**Нет закомментированного кода.** Вывод должен быть пустым:

```bash
grep -rnE "^[[:space:]]*//([^/].*)?;[[:space:]]*$" lab2/include lab2/src lab2/cli
```

**Нет лишних абстракций и длинных цепочек вызовов.** Проверяется просмотром кода.

### 5. Лабораторная №2

**Домены лабораторных №2 и №3 разные.** Лаба №2 — «Аудио коллекция».

**Не менее 50 классов.** 50 доменных классов плюс 15 классов исключений.

```bash
ls lab2/include/audio_collection/*.h | wc -l
```

**Не менее 150 полей суммарно.** 151 приватное поле доменных классов (см. таблицу).

**Не менее 100 уникальных содержательных поведений.** Геттеры и сеттеры не засчитываются (см. «Итоговую статистику»).

**Не менее 30 ассоциаций.** 41 связь между классами (наследование не считается); связи прямые (поле или параметр
метода), а не через строковые идентификаторы.

**Не менее 12 собственных классов исключений.** 15 классов, у каждого свой файл:

```bash
ls lab2/include/audio_collection/exceptions/
```

**В репозитории есть README с описанием классов, полей, методов, ассоциаций и исключений.** Это файл
`lab2/README.md`.
