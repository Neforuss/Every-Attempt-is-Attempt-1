#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>

using namespace geode::prelude;

// How vanilla does it (GD 2.208x/2.209x):
//  - PlayLayer::startGame / resetLevelFromStart / fullReset set m_freezeStartCamera = true.
//  - GJBaseGameLayer::resetLevelVariables copies it: m_unk322a = m_freezeStartCamera.
//  - GJBaseGameLayer::updateCamera: if m_unk322a, the camera's left edge is clamped to x >= 15.
//    The player spawns at the level origin, which is left of that edge -> slides in from off-screen.
//  - On death, resetLevel runs with m_freezeStartCamera == false -> camera centers on the player (bumped start).
//
// This mod forces the clamp flag on every reset. m_freezeStartCamera itself is left alone,
// because resetLevel uses it to skip the audio reset (would break music on respawn).

class $modify(EveryAttemptLayer, GJBaseGameLayer) {
	void resetLevelVariables() {
		GJBaseGameLayer::resetLevelVariables();

		if (!typeinfo_cast<PlayLayer*>(this)) return; // skip editor playtest

		auto mod = Mod::get();
		if (!mod->getSettingValue<bool>("enabled")) return;
		if (m_isPracticeMode && !mod->getSettingValue<bool>("practice")) return;
		if (m_isPlatformer && !mod->getSettingValue<bool>("platformer")) return;

		m_unk322a = true;
	}
};
