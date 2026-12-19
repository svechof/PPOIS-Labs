#pragma once

#include <vector>

namespace audio_collection {

class Track;

/// @brief Очередь воспроизведения треков.
class PlaybackQueue {
public:
    /// @brief Создаёт пустую очередь воспроизведения.
    /// @param repeat_enabled Признак повтора очереди.
    explicit PlaybackQueue(bool repeat_enabled);

    /// @brief Добавляет трек в конец очереди.
    /// @param track Трек.
    void enqueue(const Track& track);

    /// @brief Переходит к следующему треку очереди.
    /// @return Следующий трек.
    /// @throws EmptyQueueException Если очередь пуста.
    /// @throws TrackNotFoundException Если следующего трека нет и повтор выключен.
    const Track& next();

    /// @brief Проверяет, можно ли перейти к следующему треку.
    /// @return `true`, если следующий трек доступен.
    [[nodiscard]] bool has_next() const;

private:
    std::vector<const Track*> tracks_; ///< Указатели на треки очереди.
    int current_index_ = -1;           ///< Индекс текущего трека (-1 до старта).
    bool repeat_enabled_;              ///< Признак повтора очереди.
};

} // namespace audio_collection
