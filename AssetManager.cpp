#include "AssetManager.hpp"
#include <iostream>
#include <utility>

using namespace sf;
using namespace std;

//singleton wooo
AssetManager::AssetManager() : music(nullptr) {}

AssetManager& AssetManager::getInstance() {
    static AssetManager instance;
    return instance;
}

//only one font used, no need for name
Font& AssetManager::getFont() {
    if (!fontLoaded) {
        if (font.openFromFile("assets/fonts/PressStart2P-Regular.ttf")) {
            fontLoaded = true;
        } else {
            cerr << "Warning: Could not load font" << endl;
        }
    }
    return font;
}

void AssetManager::playSound(const string& name) {
    for (size_t i = 0; i < activeSounds.size(); ) {
        if (activeSounds[i].getStatus() == Sound::Status::Stopped) {
            activeSounds.erase(activeSounds.begin() + i);
        } else {
            i++;
        }
    }

    auto i = soundBuffers.find(name); // find all matching sounds
    if (i == soundBuffers.end()) {
        SoundBuffer buffer;
        bool loaded = false;
        if (buffer.loadFromFile(("assets/sounds/" + name + ".mp3"))) {
            loaded = true; //load required sound
            break;
        }
        
        if (!loaded) {
            cerr << "Warning: Could not load sound '" << name << "'" << endl;
            return;
        }

        soundBuffers[name] = move(buffer);
        i = soundBuffers.find(name); //add to map
    }

    activeSounds.emplace_back(i->second);
    activeSounds.back().play(); //play most recently added sound
}

void AssetManager::playMusic() {
    if (!musicLoaded) {
        if (music.openFromFile("assets/music/bg.mp3")) {
            musicLoaded = true; //load bg music
        } else {
            cerr << "Warning: Could not load music" << endl;
            return;
        }
    }

    music.setLooping(true); //loops same music again and again and again and again and aga
    music.play();
}

void AssetManager::stopMusic() {
    music.stop();
}
