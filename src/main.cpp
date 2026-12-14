#include <Geode/Geode.hpp>
#include <Geode/modify/CCKeyboardDispatcher.hpp>

using namespace geode::prelude;

static enumKeyCodes parseKey(std::string const& s) {
    if (s.size() == 1) {
        char c = s[0];
        if (c >= 'A' && c <= 'Z') return static_cast<enumKeyCodes>(c);
        if (c >= '0' && c <= '9') return static_cast<enumKeyCodes>(c);
    }
    if (s.size() >= 2 && s[0] == 'F') {
        int n = std::atoi(s.c_str() + 1);
        if (n >= 1 && n <= 12) return static_cast<enumKeyCodes>(111 + n);
    }
    return enumKeyCodes::KEY_Unknown;
}

static bool matches(char const* setting, enumKeyCodes key) {
    return parseKey(Mod::get()->getSettingValue<std::string>(setting)) == key;
}

class $modify(PKDispatcher, CCKeyboardDispatcher) {
    bool dispatchKeyboardMSG(enumKeyCodes key, bool down, bool repeat, double timestamp) {
        if (down && !repeat) {
            auto pl = PlayLayer::get();
            if (pl) {
                auto scene = CCDirector::get()->getRunningScene();
                auto pauseLayer = scene ? scene->getChildByType<PauseLayer>(0) : nullptr;

                if (matches("key-pause", key) && !pauseLayer) {
                    pl->pauseGame(true);
                    return true;
                }
                if (matches("key-resume", key) && pauseLayer) {
                    pauseLayer->onResume(nullptr);
                    return true;
                }
                if (!pauseLayer) {
                    if (matches("key-place", key) && pl->m_isPracticeMode) {
                        pl->createCheckpoint();
                        return true;
                    }
                    if (matches("key-remove", key) && pl->m_isPracticeMode) {
                        pl->m_uiLayer->onDeleteCheck(nullptr);
                        return true;
                    }
                    if (matches("key-restart", key)) {
                        pl->resetLevel();
                        return true;
                    }
                }
            }
        }
        return CCKeyboardDispatcher::dispatchKeyboardMSG(key, down, repeat, timestamp);
    }
};
