#pragma once
#include "../../TextModule.h"

// Shows how long the client has been running, with an optional break reminder.
class PlayTimer : public TextModule {
public:
    PlayTimer();

    std::wstringstream text(bool isDefault, bool inEditor) override;

private:
    ValueType showSeconds = BoolValue(true);
    ValueType breakReminder = BoolValue(false);
    ValueType reminderMinutes = FloatValue(60.f);

    std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();
};
