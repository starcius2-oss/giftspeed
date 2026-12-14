#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/binding/FMODAudioEngine.hpp>
#include <algorithm>

using namespace geode::prelude;

static float g_speed = 1.f;

// true один раз на каждое нажатие клавиши
static bool pressed(int vk, bool& wasDown) {
    SHORT state = GetAsyncKeyState(vk);
    bool down = (state & 0x8000) != 0;
    bool tapped = !wasDown && (down || (state & 1));
    wasDown = down;
    return tapped;
}

class $modify(GiftSpeedScheduler, CCScheduler) {
    void update(float dt) {
        static bool slowDown = false, fastDown = false, resetDown = false;

        if (pressed(VK_F9, slowDown)) g_speed -= 0.5f;   // медленнее
        if (pressed(‘K’, fastDown)) g_speed += 0.5f;     // быстрее
        if (pressed(VK_F10, resetDown)) g_speed = 1.f;   // сброс
        g_speed = std::clamp(g_speed, 0.25f, 10.f);

        // звук
        auto engine = FMODAudioEngine::sharedEngine();
        if (engine && engine->m_system) {
            FMOD::ChannelGroup* master = nullptr;
            engine->m_system->getMasterChannelGroup(&master);
            if (master) master->setPitch(g_speed);
        }

        // игра
        CCScheduler::update(dt * g_speed);
    }
};
