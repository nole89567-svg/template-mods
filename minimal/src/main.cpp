#include <Geode/Geode.hpp>
#include <Geode/modify/LevelEditorLayer.hpp>
#include <random>
#include <vector>

using namespace geode::prelude;

struct DecoPreset {
    int id;
    float scale;
    float chance;
    float rotRange;
};

static const std::vector<DecoPreset> PRESETS = {
    { 211, 0.5f, 0.35f, 360.f },
    { 8,   0.6f, 0.25f, 0.f   },
    { 176, 0.4f, 0.30f, 360.f },
    { 725, 0.35f,0.20f, 360.f },
    { 111, 0.5f, 0.15f, 45.f  },
};

static bool g_enabled = true;
static bool g_spacing = true;
static float g_stepX = 30.f;
static float g_jitterY = 15.f;
static int g_maxObjects = 200;
static int g_placed = 0;
static std::mt19937 g_rng{ std::random_device{}() };

class $modify(MyEditorLayer, LevelEditorLayer) {
    void updateAutoDeco(float dt) {
        if (!g_enabled || g_placed >= g_maxObjects) return;
        auto* objs = this->m_objects;
        if (!objs || objs->count() == 0) return;

        float maxX = -INFINITY;
        for (auto* obj : CCArrayExt<GameObject*>(objs)) {
            if (obj->getPositionX() > maxX) maxX = obj->getPositionX();
        }

        std::uniform_real_distribution<float> chance(0.f, 1.f);
        std::uniform_real_distribution<float> jitter(-g_jitterY, g_jitterY);
        std::uniform_real_distribution<float> rot(0.f, 360.f);

        for (const auto& p : PRESETS) {
            if (chance(g_rng) > p.chance) continue;
            if (g_placed >= g_maxObjects) break;

            float x = maxX + g_stepX;
            float y = 150.f + jitter(g_rng);

            auto* obj = this->createObject(p.id, { x, y }, false);
            if (!obj) continue;

            obj->setScale(p.scale);
            if (p.rotRange > 0.f) obj->setRotation(rot(g_rng));
            this->addObject(obj);

            g_placed++;
            if (g_spacing) maxX = x;
        }
    }

    bool init(GJGameLevel* level, bool p1) {
        if (!LevelEditorLayer::init(level, p1)) return false;
        this->schedule(schedule_selector(MyEditorLayer::updateAutoDeco), 0.05f);
        return true;
    }
};

$on_mod(Loaded) {
    log::info("Auto Deco loaded");
}