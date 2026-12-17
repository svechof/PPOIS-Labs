#include "audio_collection/TagEditor.h"

#include "audio_collection/Genre.h"
#include "audio_collection/Track.h"

#include <string>

namespace audio_collection {

TagEditor::TagEditor(Track& track) : track_(track) {
}

bool TagEditor::rename_track(const std::string& title) {
    if (!track_.rename(title)) {
        return false;
    }
    ++edited_count_;
    return true;
}

bool TagEditor::assign_genre(const Genre& genre) {
    if (!track_.change_genre(genre)) {
        return false;
    }
    ++edited_count_;
    return true;
}

int TagEditor::edits_done() const {
    return edited_count_;
}

} // namespace audio_collection
