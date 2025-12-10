#ifndef MODEL_IGAMEOBSERVER_HPP
#define MODEL_IGAMEOBSERVER_HPP

namespace model {

/**
 * @interface IGameObserver
 * @brief Observer interface for game state changes
 * 
 * Classes implementing this interface will be notified
 * when the game state changes (Observer pattern).
 */
class IGameObserver {
 public:
  virtual ~IGameObserver() = default;

  /**
   * @brief Called when the game state has changed
   * The observer should update itself based on the new state
   */
  virtual void onGameStateChanged() = 0;
};

}  // namespace model

#endif  // MODEL_IGAMEOBSERVER_HPP
