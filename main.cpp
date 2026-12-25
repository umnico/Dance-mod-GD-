#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <cmath>

using namespace geode::prelude;

class $modify(DancePlayLayer, PlayLayer) {
    struct Fields {
        float time = 0.f;
    };

    // Mexe so no visual (m_mainLayer), sem alterar hitbox ou fisica
    void dance(PlayerObject* player, float side) {
        if (!player || !player->m_mainLayer) return;
        auto layer = player->m_mainLayer;

        bool on = Mod::get()->getSettingValue<bool>("enabled");
        float power = on ? static_cast<float>(Mod::get()->getSettingValue<double>("intensity")) : 0.f;
        float bpm = static_cast<float>(Mod::get()->getSettingValue<int64_t>("bpm"));
        float beat = m_fields->time * bpm / 60.f * 3.14159265f;

        auto style = Mod::get()->getSettingValue<std::string>("style");
        if (style == "Alternar") {
            // troca de danca a cada 8 batidas
            static char const* list[] = { "Balanco", "Pulo", "Giro", "Gelatina", "Moonwalk" };
            style = list[static_cast<int>(m_fields->time * bpm / 60.f / 8.f) % 5];
        }

        float swing = std::sin(beat);
        float bounce = std::abs(swing);
        float rot = 0.f, x = 0.f, y = 0.f, sx = 1.f, sy = 1.f;

        if (style == "Balanco") {
            rot = swing * 25.f * side;
            y = bounce * 3.f;
        } else if (style == "Pulo") {
            y = bounce * 10.f;
            sx = 1.f + (1.f - bounce) * 0.25f * power;
            sy = 1.f - (1.f - bounce) * 0.25f * power;
        } else if (style == "Giro") {
            // uma volta completa a cada 2 batidas
            rot = std::fmod(beat * 180.f / 3.14159265f, 360.f) * side;
        } else if (style == "Gelatina") {
            sx = 1.f + std::sin(beat * 2.f) * 0.25f * power;
            sy = 1.f - std::sin(beat * 2.f) * 0.25f * power;
        } else if (style == "Moonwalk") {
            x = swing * 8.f * side;
            rot = -12.f * side;
        }

        // o giro so desliga com intensidade 0, para sempre fechar 360 graus
        float rotPower = style == "Giro" ? (power > 0.f ? 1.f : 0.f) : power;
        layer->setRotation(rot * rotPower);
        layer->setPosition({ x * power, y * power });
        layer->setScaleX(sx);
        layer->setScaleY(sy);
    }

    void postUpdate(float dt) {
        PlayLayer::postUpdate(dt);
        if (!m_isPlatformer) return; // so no modo plataforma
        m_fields->time += dt;
        dance(m_player1, 1.f);
        dance(m_player2, -1.f);
    }

    void resetLevel() {
        PlayLayer::resetLevel();
        m_fields->time = 0.f;
    }
};
