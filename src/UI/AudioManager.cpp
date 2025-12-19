#include "UI/AudioManager.hpp"
#include "Utils/Logger.hpp"

namespace ui {

AudioManager::AudioManager(const std::string& audioPath)
    : audioPath_(audioPath), musicVolume_(50.0f), soundVolume_(70.0f) {
}

AudioManager::~AudioManager() {
  // Libérer les buffers
  for (auto& pair : soundBuffers_) {
    delete pair.second;
  }
  soundBuffers_.clear();

  // Libérer les sons
  for (auto& pair : sounds_) {
    delete pair.second;
  }
  sounds_.clear();
}

bool AudioManager::loadAssets() {
  // Charger la musique de fond
  std::string musicPath = audioPath_ + "/background.ogg";
  if (!music_.openFromFile(musicPath)) {
    utils::log(utils::LogLevel::WARN, ("Failed to load background music: " + musicPath).c_str());
    // Ne pas bloquer si la musique n'est pas trouvée
  } else {
    music_.setLoop(true);
    music_.setVolume(musicVolume_);
  }

  // Charger les effets sonores
  loadSound(SoundEffect::MOVE, "move.wav");
  loadSound(SoundEffect::PUSH, "push.wav");
  loadSound(SoundEffect::WIN, "win.wav");
  loadSound(SoundEffect::DEFEAT, "defeat.wav");
  loadSound(SoundEffect::MENU_SELECT, "menu_select.wav");

  return true;
}

bool AudioManager::loadSound(SoundEffect effect, const std::string& filename) {
  std::string filepath = audioPath_ + "/" + filename;

  sf::SoundBuffer* buffer = new sf::SoundBuffer();
  if (!buffer->loadFromFile(filepath)) {
    utils::log(utils::LogLevel::WARN, ("Failed to load sound: " + filepath).c_str());
    delete buffer;
    return false;
  }

  soundBuffers_[effect] = buffer;

  sf::Sound* sound = new sf::Sound();
  sound->setBuffer(*buffer);
  sound->setVolume(soundVolume_);
  sounds_[effect] = sound;

  return true;
}

void AudioManager::playMusic() {
  if (music_.getStatus() != sf::Music::Playing) {
    music_.play();
  }
}

void AudioManager::stopMusic() {
  music_.stop();
}

void AudioManager::playSoundEffect(SoundEffect effect) {
  auto it = sounds_.find(effect);
  if (it != sounds_.end() && it->second != 0) {
    // Redémarrer le son depuis le début
    it->second->play();
  }
}

void AudioManager::setMusicVolume(float volume) {
  musicVolume_ = volume;
  music_.setVolume(volume);
}

void AudioManager::setSoundVolume(float volume) {
  soundVolume_ = volume;
  for (auto& pair : sounds_) {
    if (pair.second != 0) {
      pair.second->setVolume(volume);
    }
  }
}

}  // namespace ui
