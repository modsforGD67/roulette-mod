#include <Geode/Geode.hpp>
#include <Geode/modify/MainMenuLayer.hpp>
#include <cstdlib>
#include <ctime>

using namespace geode::prelude;

static int g_spins = 0;

static bool g_seeded = []() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
    return true;
}();

class $modify(RouletteLayer, MainMenuLayer) {
    bool init() {
        if (!MainMenuLayer::init()) return false;

        auto menu = this->getChildByID("main-menu");
        if (!menu) return true;

        auto label = CCLabelBMFont::create("ROULETTE", "bigFont.fnt");
        label->setScale(0.35f);

        auto btn = CCMenuItemSpriteExtra::create(
            label, this, menu_selector(RouletteLayer::onRoulette)
        );
        btn->setPosition({0.f, -140.f});
        menu->addChild(btn, 10);

        return true;
    }

    void onRoulette(CCObject*) {
        g_spins++;
        int n = std::rand() % 100 + 1;

        std::string prize;
        if (n >= 90) prize = "JACKPOT! Golden roulette for you!";
        else if (n >= 50) prize = "Not bad, medium prize!";
        else prize = "Nothing... try again!";

        FLAlertLayer::create(
            "Roulette",
            fmt::format("Spin #{}\n\nResult: {}\n\n{}", g_spins, n, prize),
            "OK", nullptr, 300.0f
        )->show();
    }
};
