#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Arena Game");
    window.setFramerateLimit(60);

    // Font
    sf::Font font;
    font.loadFromFile("C:\\Windows\\Fonts\\arial.ttf");

    // Skor
    int score = 0;
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, 10);

    // Oyun sonu yazısı
    sf::Text gameOverText;
    gameOverText.setFont(font);
    gameOverText.setCharacterSize(48);
    gameOverText.setFillColor(sf::Color::Yellow);
    gameOverText.setString("TEBRİKLER! Kazandın!");
    gameOverText.setPosition(150, 250);

    // Oyuncu
    sf::RectangleShape player(sf::Vector2f(50, 50));
    player.setFillColor(sf::Color::Green);
    player.setPosition(375, 500);
    float playerSpeed = 5.0f;

    // Düşmanlar
    std::vector<sf::RectangleShape> enemies;
    for (int i = 0; i < 5; i++) {
        sf::RectangleShape enemy(sf::Vector2f(50, 50));
        enemy.setFillColor(sf::Color::Red);
        enemy.setPosition(100 + i * 130, 50);
        enemies.push_back(enemy);
    }

    // Düşman hareketi
    float enemySpeed = 1.5f;
    float enemyDir = 1.0f;

    // Mermiler
    std::vector<sf::RectangleShape> bullets;
    float bulletSpeed = 8.0f;
    bool gameOver = false;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (!gameOver && event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Space) {
                sf::RectangleShape bullet(sf::Vector2f(10, 20));
                bullet.setFillColor(sf::Color::Yellow);
                bullet.setPosition(player.getPosition().x + 20, player.getPosition().y);
                bullets.push_back(bullet);
            }

            // R ile yeniden başla
            if (gameOver && event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::R) {
                score = 0;
                bullets.clear();
                enemies.clear();
                for (int i = 0; i < 5; i++) {
                    sf::RectangleShape enemy(sf::Vector2f(50, 50));
                    enemy.setFillColor(sf::Color::Red);
                    enemy.setPosition(100 + i * 130, 50);
                    enemies.push_back(enemy);
                }
                player.setPosition(375, 500);
                gameOver = false;
            }
        }

        if (!gameOver) {
            // Oyuncu hareketi
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && player.getPosition().x > 0)
                player.move(-playerSpeed, 0);
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && player.getPosition().x < 750)
                player.move(playerSpeed, 0);

            // Düşman hareketi
            bool hitWall = false;
            for (auto& e : enemies) {
                e.move(enemySpeed * enemyDir, 0);
                if (e.getPosition().x > 750 || e.getPosition().x < 0)
                    hitWall = true;
            }
            if (hitWall) {
                enemyDir *= -1;
                for (auto& e : enemies)
                    e.move(0, 30);
            }

            // Mermi hareketi
            for (int i = bullets.size() - 1; i >= 0; i--) {
                bullets[i].move(0, -bulletSpeed);
                if (bullets[i].getPosition().y < 0) {
                    bullets.erase(bullets.begin() + i);
                    continue;
                }
                for (int j = enemies.size() - 1; j >= 0; j--) {
                    if (bullets[i].getGlobalBounds().intersects(enemies[j].getGlobalBounds())) {
                        enemies.erase(enemies.begin() + j);
                        bullets.erase(bullets.begin() + i);
                        score += 10;
                        break;
                    }
                }
            }

            // Düşman oyuncuya ulaştı mı
            for (auto& e : enemies) {
                if (e.getPosition().y > 500) {
                    gameOver = true;
                    gameOverText.setString("Kaybettin! R = Tekrar");
                    gameOverText.setFillColor(sf::Color::Red);
                    gameOverText.setPosition(200, 250);
                }
            }

            // Tüm düşmanlar öldü mü
            if (enemies.empty()) {
                gameOver = true;
                gameOverText.setString("Kazandin! R = Tekrar");
                gameOverText.setFillColor(sf::Color::Yellow);
                gameOverText.setPosition(220, 250);
            }
        }

        scoreText.setString("Skor: " + std::to_string(score));

        window.clear(sf::Color::Black);
        window.draw(player);
        for (auto& e : enemies) window.draw(e);
        for (auto& b : bullets) window.draw(b);
        window.draw(scoreText);
        if (gameOver) window.draw(gameOverText);
        window.display();
    }

    return 0;
}