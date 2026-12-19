#pragma once

#include "audio_collection/Equalizer.h"
#include "audio_collection/PlaybackQueue.h"

namespace audio_collection {

/// @brief Аудиоплеер с очередью и эквалайзером.
class Player {
public:
    /// @brief Создаёт плеер с проверкой громкости.
    /// @param volume Громкость от 0 до 100.
    /// @throws InvalidVolumeException Если громкость вне диапазона 0–100.
    explicit Player(int volume);

    /// @brief Добавляет трек в очередь воспроизведения.
    /// @param track Трек.
    void add_to_queue(const Track& track);

    /// @brief Запускает воспроизведение с первого трека.
    /// @return Трек, с которого началось воспроизведение.
    /// @throws EmptyQueueException Если очередь пуста.
    /// @throws TrackNotFoundException Если следующего трека нет.
    const Track& start_playback();

    /// @brief Переключает плеер на следующий трек.
    /// @return `true`, если переключение выполнено.
    bool skip_to_next();

    /// @brief Устанавливает громкость.
    /// @param volume Громкость от 0 до 100.
    /// @return `true`, если громкость изменилась.
    /// @throws InvalidVolumeException Если громкость вне диапазона 0–100.
    bool set_volume(int volume);

    /// @brief Включает эквалайзер с заданным пресетом.
    /// @param preset Пресет эквалайзера.
    void enable_equalizer(const EqualizerPreset& preset);

    /// @brief Выключает эквалайзер и сбрасывает пресет.
    void disable_equalizer();

private:
    int volume_;          ///< Текущая громкость (0–100).
    PlaybackQueue queue_; ///< Очередь воспроизведения.
    Equalizer equalizer_; ///< Эквалайзер плеера.
};

} // namespace audio_collection
