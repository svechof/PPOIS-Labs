cmake_minimum_required(VERSION 3.20)
project(lab2 VERSION 1.0.0 LANGUAGES CXX)

option(LAB2_BUILD_TESTS "Build unit tests" ON)
option(LAB2_SANITIZE "Enable AddressSanitizer and UndefinedBehaviorSanitizer" OFF)
option(LAB2_COVERAGE "Enable coverage instrumentation" OFF)
option(LAB2_STATIC "Statically link lab2_cli on Linux" OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(FETCHCONTENT_BASE_DIR "${PROJECT_SOURCE_DIR}/.deps" CACHE PATH "FetchContent dependencies directory")

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()
if(LAB2_STATIC AND LAB2_SANITIZE)
    message(FATAL_ERROR "LAB2_STATIC and LAB2_SANITIZE cannot be enabled together")
endif()
if(LAB2_STATIC AND NOT CMAKE_SYSTEM_NAME STREQUAL "Linux")
    message(FATAL_ERROR "LAB2_STATIC is supported only on Linux")
endif()

add_library(lab2_options INTERFACE)
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(lab2_options INTERFACE -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror)
endif()
if(LAB2_SANITIZE)
    target_compile_options(lab2_options INTERFACE -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_link_options(lab2_options INTERFACE -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
endif()
if(LAB2_COVERAGE)
    target_compile_options(lab2_options INTERFACE --coverage -O0 -g)
    target_link_options(lab2_options INTERFACE --coverage)
endif()

add_library(audio_collection STATIC
    src/audio_collection/Album.cpp
    src/audio_collection/AppSettings.cpp
    src/audio_collection/Artist.cpp
    src/audio_collection/AudioFile.cpp
    src/audio_collection/AudioFormat.cpp
    src/audio_collection/Backup.cpp
    src/audio_collection/BackupPolicy.cpp
    src/audio_collection/Bookmark.cpp
    src/audio_collection/Collector.cpp
    src/audio_collection/CoverArt.cpp
    src/audio_collection/Credit.cpp
    src/audio_collection/DuplicateFinder.cpp
    src/audio_collection/Duration.cpp
    src/audio_collection/Equalizer.cpp
    src/audio_collection/EqualizerPreset.cpp
    src/audio_collection/ExportJob.cpp
    src/audio_collection/FileScanner.cpp
    src/audio_collection/FormatConverter.cpp
    src/audio_collection/Genre.cpp
    src/audio_collection/ImportJob.cpp
    src/audio_collection/Label.cpp
    src/audio_collection/Library.cpp
    src/audio_collection/ListeningStats.cpp
    src/audio_collection/Lyrics.cpp
    src/audio_collection/Notification.cpp
    src/audio_collection/PlayHistory.cpp
    src/audio_collection/PlaybackQueue.cpp
    src/audio_collection/PlaybackSession.cpp
    src/audio_collection/Player.cpp
    src/audio_collection/Playlist.cpp
    src/audio_collection/PlaylistEntry.cpp
    src/audio_collection/Purchase.cpp
    src/audio_collection/Rating.cpp
    src/audio_collection/Recommendation.cpp
    src/audio_collection/RecommendationEngine.cpp
    src/audio_collection/Review.cpp
    src/audio_collection/SearchEngine.cpp
    src/audio_collection/SearchQuery.cpp
    src/audio_collection/ShareLink.cpp
    src/audio_collection/SmartPlaylist.cpp
    src/audio_collection/StorageDevice.cpp
    src/audio_collection/StorageFolder.cpp
    src/audio_collection/Store.cpp
    src/audio_collection/Subscription.cpp
    src/audio_collection/Tag.cpp
    src/audio_collection/TagEditor.cpp
    src/audio_collection/Track.cpp
    src/audio_collection/VolumeNormalizer.cpp
    src/audio_collection/Wishlist.cpp
    src/audio_collection/WishlistItem.cpp
    src/audio_collection/exceptions/AudioCollectionException.cpp
    src/audio_collection/exceptions/DuplicateTrackException.cpp
    src/audio_collection/exceptions/EmptyQueueException.cpp
    src/audio_collection/exceptions/ImportFailedException.cpp
    src/audio_collection/exceptions/InsufficientStorageException.cpp
    src/audio_collection/exceptions/InvalidBitrateException.cpp
    src/audio_collection/exceptions/InvalidBookmarkException.cpp
    src/audio_collection/exceptions/InvalidDurationException.cpp
    src/audio_collection/exceptions/InvalidPlaylistEntryException.cpp
    src/audio_collection/exceptions/InvalidRatingException.cpp
    src/audio_collection/exceptions/InvalidVolumeException.cpp
    src/audio_collection/exceptions/PurchaseFailedException.cpp
    src/audio_collection/exceptions/SubscriptionExpiredException.cpp
    src/audio_collection/exceptions/TrackNotFoundException.cpp
    src/audio_collection/exceptions/UnsupportedFormatException.cpp
)
target_include_directories(audio_collection PUBLIC "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(audio_collection PRIVATE lab2_options)

add_library(lab2_cli_lib STATIC cli/cli.cpp)
target_include_directories(lab2_cli_lib PUBLIC "${PROJECT_SOURCE_DIR}/cli" "${PROJECT_SOURCE_DIR}/include")
target_link_libraries(lab2_cli_lib PUBLIC audio_collection PRIVATE lab2_options)

add_executable(lab2_cli cli/main.cpp)
target_link_libraries(lab2_cli PRIVATE lab2_cli_lib lab2_options)
if(LAB2_STATIC)
    target_link_options(lab2_cli PRIVATE -static -static-libgcc -static-libstdc++)
endif()

if(LAB2_BUILD_TESTS)
    enable_testing()
    include(FetchContent)
    include(GoogleTest)
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)

    foreach(module IN ITEMS catalog storage playback collector services)
        add_executable(${module}_tests tests/test_${module}.cpp)
        target_link_libraries(${module}_tests PRIVATE audio_collection GTest::gtest_main lab2_options)
        gtest_discover_tests(${module}_tests DISCOVERY_MODE PRE_TEST)
    endforeach()

    add_executable(cli_tests tests/test_cli.cpp)
    target_link_libraries(cli_tests PRIVATE lab2_cli_lib GTest::gtest_main lab2_options)
    gtest_discover_tests(cli_tests DISCOVERY_MODE PRE_TEST)
endif()
