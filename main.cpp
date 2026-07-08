#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cmath>
#include <vector>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int PADDLE_WIDTH = 15;
const int PADDLE_HEIGHT = 100;
const int BALL_SIZE = 15;
const float PADDLE_SPEED = 400.0f;
const float BALL_SPEED = 300.0f;
const float AI_SPEED = 280.0f;

// Sound generation function
sf::SoundBuffer generateSound(float frequency, float duration, int volume) {
    const int sampleRate = 44100;
    int numSamples = sampleRate * duration;
    std::vector<sf::Int16> samples(numSamples);
    
    for (int i = 0; i < numSamples; i++) {
        float t = static_cast<float>(i) / sampleRate;
        samples[i] = static_cast<sf::Int16>(volume * sin(2.0f * M_PI * frequency * t));
    }
    
    sf::SoundBuffer buffer;
    buffer.loadFromSamples(&samples[0], numSamples, 1, sampleRate);
    return buffer;
}

class Paddle {
public:
    Paddle(float x, float y, bool isLeft) : isLeft(isLeft) {
        paddle.setSize(sf::Vector2f(PADDLE_WIDTH, PADDLE_HEIGHT));
        paddle.setPosition(x, y);
        paddle.setFillColor(sf::Color::White);
    }

    void move(float deltaTime, bool moveUp, bool moveDown) {
        if (moveUp && paddle.getPosition().y > 0) {
            paddle.move(0, -PADDLE_SPEED * deltaTime);
        }
        if (moveDown && paddle.getPosition().y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
            paddle.move(0, PADDLE_SPEED * deltaTime);
        }
    }

    void moveAI(float deltaTime, float ballY) {
        float paddleCenter = paddle.getPosition().y + PADDLE_HEIGHT / 2;
        float diff = ballY - paddleCenter;
        
        // Add some reaction delay/imperfection
        if (diff > 10) {
            if (paddle.getPosition().y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
                paddle.move(0, AI_SPEED * deltaTime);
            }
        } else if (diff < -10) {
            if (paddle.getPosition().y > 0) {
                paddle.move(0, -AI_SPEED * deltaTime);
            }
        }
    }

    void draw(sf::RenderWindow& window) {
        window.draw(paddle);
    }

    sf::FloatRect getBounds() {
        return paddle.getGlobalBounds();
    }

    void resetPosition(float x, float y) {
        paddle.setPosition(x, y);
    }

private:
    sf::RectangleShape paddle;
    bool isLeft;
};

class Ball {
public:
    Ball() {
        ball.setSize(sf::Vector2f(BALL_SIZE, BALL_SIZE));
        ball.setPosition(WINDOW_WIDTH / 2 - BALL_SIZE / 2, WINDOW_HEIGHT / 2 - BALL_SIZE / 2);
        ball.setFillColor(sf::Color::White);
        reset();
    }

    void reset() {
        ball.setPosition(WINDOW_WIDTH / 2 - BALL_SIZE / 2, WINDOW_HEIGHT / 2 - BALL_SIZE / 2);
        
        // Randomize direction
        float angle = (rand() % 60 + 30) * M_PI / 180.0f; // 30-90 degrees
        if (rand() % 2 == 0) {
            angle = -angle;
        }
        if (rand() % 2 == 0) {
            velocity.x = BALL_SPEED * cos(angle);
        } else {
            velocity.x = -BALL_SPEED * cos(angle);
        }
        velocity.y = BALL_SPEED * sin(angle);
    }

    void move(float deltaTime, bool& wallHit) {
        ball.move(velocity.x * deltaTime, velocity.y * deltaTime);

        // Top and bottom collision
        if (ball.getPosition().y <= 0 || ball.getPosition().y >= WINDOW_HEIGHT - BALL_SIZE) {
            velocity.y = -velocity.y;
            wallHit = true;
        }
    }

    void draw(sf::RenderWindow& window) {
        window.draw(ball);
    }

    sf::FloatRect getBounds() {
        return ball.getGlobalBounds();
    }

    void reverseX() {
        velocity.x = -velocity.x;
    }

    void reverseY() {
        velocity.y = -velocity.y;
    }

private:
    sf::RectangleShape ball;
    sf::Vector2f velocity;
};

int main() {
    // Create window
    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Pong Game");
    window.setFramerateLimit(60);

    // Create game objects
    Paddle leftPaddle(30, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, true);
    Paddle rightPaddle(WINDOW_WIDTH - 30 - PADDLE_WIDTH, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, false);
    Ball ball;

    // Scores
    int leftScore = 0;
    int rightScore = 0;

    // Font for score display
    sf::Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
        std::cout << "Warning: Could not load default font. Score display may not work." << std::endl;
    }

    sf::Text leftScoreText;
    leftScoreText.setFont(font);
    leftScoreText.setString("0");
    leftScoreText.setCharacterSize(50);
    leftScoreText.setPosition(WINDOW_WIDTH / 4, 20);
    leftScoreText.setFillColor(sf::Color::White);

    sf::Text rightScoreText;
    rightScoreText.setFont(font);
    rightScoreText.setString("0");
    rightScoreText.setCharacterSize(50);
    rightScoreText.setPosition(3 * WINDOW_WIDTH / 4, 20);
    rightScoreText.setFillColor(sf::Color::White);

    // Clock for delta time
    sf::Clock clock;

    // Generate sounds
    sf::SoundBuffer wallHitBuffer = generateSound(440.0f, 0.1f, 5000);  // A4 note
    sf::SoundBuffer paddleHitBuffer = generateSound(880.0f, 0.1f, 5000); // A5 note
    sf::SoundBuffer scoreBuffer = generateSound(660.0f, 0.3f, 8000);    // E5 note, longer
    
    sf::Sound wallHitSound;
    wallHitSound.setBuffer(wallHitBuffer);
    
    sf::Sound paddleHitSound;
    paddleHitSound.setBuffer(paddleHitBuffer);
    
    sf::Sound scoreSound;
    scoreSound.setBuffer(scoreBuffer);

    // Game loop
    while (window.isOpen()) {
        float deltaTime = clock.restart().asSeconds();

        // Event handling
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        // Input handling (player controls left paddle)
        bool leftUp = sf::Keyboard::isKeyPressed(sf::Keyboard::W);
        bool leftDown = sf::Keyboard::isKeyPressed(sf::Keyboard::S);

        // Update paddles
        leftPaddle.move(deltaTime, leftUp, leftDown);
        
        // AI controls right paddle
        float ballY = ball.getBounds().top + BALL_SIZE / 2;
        rightPaddle.moveAI(deltaTime, ballY);

        // Update ball
        bool wallHit = false;
        ball.move(deltaTime, wallHit);
        
        // Play wall hit sound
        if (wallHit) {
            wallHitSound.play();
        }

        // Paddle collision
        if (ball.getBounds().intersects(leftPaddle.getBounds())) {
            ball.reverseX();
            paddleHitSound.play();
            // Add some angle variation based on where it hits the paddle
            float hitPos = ball.getBounds().top + BALL_SIZE / 2 - leftPaddle.getBounds().top;
            float normalizedHit = hitPos / PADDLE_HEIGHT - 0.5f;
            // This is a simple adjustment - in a more complex game you'd recalculate velocity
        }

        if (ball.getBounds().intersects(rightPaddle.getBounds())) {
            ball.reverseX();
            paddleHitSound.play();
        }

        // Scoring
        if (ball.getBounds().left < 0) {
            rightScore++;
            rightScoreText.setString(std::to_string(rightScore));
            scoreSound.play();
            ball.reset();
        }

        if (ball.getBounds().left > WINDOW_WIDTH) {
            leftScore++;
            leftScoreText.setString(std::to_string(leftScore));
            scoreSound.play();
            ball.reset();
        }

        // Draw everything
        window.clear(sf::Color::Black);

        // Draw center line
        sf::Vertex line[] = {
            sf::Vertex(sf::Vector2f(WINDOW_WIDTH / 2, 0)),
            sf::Vertex(sf::Vector2f(WINDOW_WIDTH / 2, WINDOW_HEIGHT))
        };
        window.draw(line, 2, sf::Lines);

        leftPaddle.draw(window);
        rightPaddle.draw(window);
        ball.draw(window);
        window.draw(leftScoreText);
        window.draw(rightScoreText);

        window.display();
    }

    return 0;
}
