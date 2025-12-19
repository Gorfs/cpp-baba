#ifndef UI_AUDIOMANAGER_HPP
#define UI_AUDIOMANAGER_HPP

#include <SFML/Audio.hpp>
#include <map>
#include <string>

namespace ui {

/**
 * @enum SoundEffect
 * @brief Liste des effets sonores disponibles dans le jeu
 */
enum class SoundEffect {
  MOVE,      // Son de déplacement
  PUSH,      // Son de poussée d'objet
  WIN,       // Son de victoire
  DEFEAT,    // Son de défaite
  MENU_SELECT // Son de sélection dans le menu
};

/**
 * @class AudioManager
 * @brief Gestionnaire centralisé pour la musique et les effets sonores
 *
 * AudioManager gère:
 * - Une musique de fond en boucle
 * - Des effets sonores joués lors d'événements spécifiques
 * - Le chargement et la gestion des ressources audio
 *
 * ## Utilisation:
 * @code
 * AudioManager audio("assets/audio");
 * audio.loadAssets();
 * audio.playMusic();
 * audio.playSoundEffect(SoundEffect::MOVE);
 * @endcode
 *
 * ## Design:
 * - Utilise des pointeurs bruts pour simplicité
 * - Gestion manuelle de la mémoire dans le destructeur
 * - Interface simple sans smart pointers
 */
class AudioManager {
 public:
  /**
   * @brief Constructeur
   * @param audioPath Chemin vers le dossier contenant les fichiers audio
   */
  explicit AudioManager(const std::string& audioPath);

  /**
   * @brief Destructeur - libère les ressources audio
   */
  ~AudioManager();

  /**
   * @brief Charge tous les fichiers audio nécessaires
   * @return true si tous les assets sont chargés, false sinon
   */
  bool loadAssets();

  /**
   * @brief Lance la musique de fond en boucle
   */
  void playMusic();

  /**
   * @brief Arrête la musique de fond
   */
  void stopMusic();

  /**
   * @brief Joue un effet sonore
   * @param effect Type d'effet sonore à jouer
   */
  void playSoundEffect(SoundEffect effect);

  /**
   * @brief Change le volume de la musique
   * @param volume Volume entre 0.0f (muet) et 100.0f (max)
   */
  void setMusicVolume(float volume);

  /**
   * @brief Change le volume des effets sonores
   * @param volume Volume entre 0.0f (muet) et 100.0f (max)
   */
  void setSoundVolume(float volume);

 private:
  std::string audioPath_;

  // Musique de fond
  sf::Music music_;

  // Buffers pour les effets sonores (doivent rester en mémoire)
  std::map<SoundEffect, sf::SoundBuffer*> soundBuffers_;

  // Sons jouables
  std::map<SoundEffect, sf::Sound*> sounds_;

  float musicVolume_;
  float soundVolume_;

  /**
   * @brief Charge un fichier audio dans un buffer
   * @param effect Type d'effet sonore
   * @param filename Nom du fichier (ex: "move.wav")
   * @return true si le chargement réussit
   */
  bool loadSound(SoundEffect effect, const std::string& filename);
};

}  // namespace ui

#endif  // UI_AUDIOMANAGER_HPP
