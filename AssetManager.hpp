#ifndef ASSETMANAGER_HPP
#define ASSETMANAGER_HPP
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <map>
#include <vector>
#include <string>

using namespace sf;
using namespace std;

class AssetManager {
    private:
        map<string, SoundBuffer> soundBuffers;
        vector<Sound> activeSounds;
        Font font;
        bool fontLoaded = false;
        Music music;
        bool musicLoaded = false;
        AssetManager();

    public:
        static AssetManager& getInstance();
        Font& getFont();
        void playSound(const string& name);
        void playMusic();
        void stopMusic();
};

#endif