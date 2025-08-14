#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>

auto const AUDIO_SOURCE = "retro-gaming-271301.mp3";

struct CloseHandler {
  sf::RenderWindow &window;
  void operator()(const sf::Event &event) {
    if (event.is<sf::Event::Closed>()) {
      window.close();
    }
  }
};

double biased_height(double v, double x, double gamma = 1) {
  if (v == 0.0)
    return 0.0;
  auto sign = (v > 0) ? 1.0 : -1.0;
  double normalised = std::fabs(v) / x;
  double biased = 1.0 - std::pow(1.0 - normalised, gamma);
  return sign * biased * x;
}

int main() {
  sf::RenderWindow window(sf::VideoMode({800, 600}), "Audio Visualiser");

  auto start_time = std::chrono::high_resolution_clock::now();

  sf::SoundBuffer buf;
  if (!buf.loadFromFile(AUDIO_SOURCE)) {
    return -1;
  }

  // One sample is the amplitude of the wave form in one point of time
  const std::int16_t *samples = buf.getSamples();
  std::size_t sampleCount =
      buf.getSampleCount(); // how many samples are in the buffer total (0.5
                            // this, due to stereo)
  unsigned int sampleRate = buf.getSampleRate();     // 48_000
  unsigned int channelCount = buf.getChannelCount(); // 2 (Stereo)

  sf::Sound sound(buf);
  sound.play();
  sound.setLooping(true);

  auto buf_idx = 0;
  sf::RectangleShape rect_left;
  rect_left.setOutlineColor(sf::Color::Blue);
  rect_left.setOutlineThickness(5);
  rect_left.setFillColor(sf::Color::Magenta);
  rect_left.setPosition(sf::Vector2f(0, 100));

  sf::RectangleShape rect_right;
  rect_right.setOutlineColor(sf::Color::Green);
  rect_right.setOutlineThickness(5);
  rect_right.setFillColor(sf::Color::Yellow);
  rect_right.setPosition(sf::Vector2f(0, 200));

  constexpr auto sample_scalar = 32768.0f;
  constexpr auto h = 800.0;
  CloseHandler closeHandler{window};
  while (window.isOpen()) {
    window.handleEvents(closeHandler);

    sf::Time offset = sound.getPlayingOffset();

    std::size_t buf_idx = static_cast<std::size_t>(offset.asSeconds() *
                                                   sampleRate * channelCount);
    if (buf_idx + 1 < sampleCount) {
      std::int16_t left_sample = samples[buf_idx]; // left channel (0)
      auto left_height =
          (static_cast<float>(left_sample) + 32768.0f) * (h / 65535.0f);
      left_height = biased_height(left_height, h);
      rect_left.setSize(sf::Vector2f(left_height, 60));

      std::int16_t right_sample = samples[buf_idx + 1]; // right channel (1)
      auto right_height =
          (static_cast<float>(right_sample) + 32768.0f) * (h / 65535.0f);
      right_height = biased_height(right_height, h);
      rect_right.setSize(sf::Vector2f(right_height, 60));
    }

    window.clear();
    window.draw(rect_left);
    window.draw(rect_right);
    window.display();
  }
}
