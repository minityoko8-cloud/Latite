#include "pch.h"
#include "PlayTimer.h"

PlayTimer::PlayTimer()
    : TextModule("PlayTimer", LocalizeString::get("client.textmodule.playTimer.name"),
                 LocalizeString::get("client.textmodule.playTimer.desc"), HUD) {
    addSetting("showSeconds", LocalizeString::get("client.textmodule.playTimer.showSeconds.name"),
               LocalizeString::get("client.textmodule.playTimer.showSeconds.desc"), showSeconds);
    addSetting("breakReminder", LocalizeString::get("client.textmodule.playTimer.breakReminder.name"),
               LocalizeString::get("client.textmodule.playTimer.breakReminder.desc"), breakReminder);
    addSliderSetting("reminderMinutes", LocalizeString::get("client.textmodule.playTimer.reminderMinutes.name"),
                     LocalizeString::get("client.textmodule.playTimer.reminderMinutes.desc"), reminderMinutes,
                     FloatValue(10.f), FloatValue(180.f), FloatValue(10.f), "breakReminder"_istrue);

    this->prefix = TextValue(L"Play: ");
}

std::wstringstream PlayTimer::text(bool isDefault, bool inEditor) {
    const auto elapsed = std::chrono::steady_clock::now() - startTime;
    const long long total = std::chrono::duration_cast<std::chrono::seconds>(elapsed).count();
    const long long hours = total / 3600;
    const long long minutes = (total / 60) % 60;

    std::wstringstream ss;
    if (std::get<BoolValue>(showSeconds)) {
        ss << std::format(L"{}:{:02}:{:02}", hours, minutes, total % 60);
    } else {
        ss << std::format(L"{}:{:02}", hours, minutes);
    }

    // Show the reminder for the first minute of every interval.
    const long long interval = static_cast<long long>(std::get<FloatValue>(reminderMinutes).value) * 60;
    if (std::get<BoolValue>(breakReminder) && interval > 0 && total >= interval && total % interval < 60) {
        ss << L" - Take a break!";
    }
    return ss;
}
