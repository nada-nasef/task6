#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include <sstream>
#include <string>
#include <fstream>
#include <SFML/Audio.hpp>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;
using namespace sf;
void set_animation(Sprite& sprite, int framecount, int& i, float dt, float speed, float& timer, int framewidth, int frameheight, int yOffset) {
	timer += dt;
	if (timer >= 0.1f) {
		timer = 0;

		i = (i + 1) % framecount;
		sprite.setTextureRect(IntRect((i * framewidth), yOffset, framewidth, frameheight));
	}
}
int main()
{
	RectangleShape rectangle = RectangleShape(Vector2f(1050, 120));
	RectangleShape rectangle0= RectangleShape(Vector2f(140, 50));
	RectangleShape rectangle2 = RectangleShape(Vector2f(50, 40));
	RectangleShape rectangle3 = RectangleShape(Vector2f(50, 50));
	RectangleShape rectangle4 = RectangleShape(Vector2f(50, 70));
	RectangleShape rectangle5 = RectangleShape(Vector2f(80, 20));
	rectangle.setFillColor(Color::Transparent);
	rectangle0.setFillColor(Color::Transparent);
	rectangle2.setFillColor(Color::Transparent);
	rectangle3.setFillColor(Color::Transparent);
	rectangle4.setFillColor(Color::Transparent);
	rectangle5.setFillColor(Color::Transparent);
	rectangle.setPosition(0, 396);
	rectangle0.setPosition(1170, 396);
	rectangle2.setPosition(445, 365);
	rectangle3.setPosition(590, 348);
	rectangle4.setPosition(720, 330);
	rectangle5.setPosition(320, 330);
	RenderWindow window = { VideoMode(786, 466), "SFML works" };
	View view(FloatRect(0, 0, 786, 466));
	Event event;
	Texture PlayerTexture, backgroundTexture, stageElementsTexture;
	PlayerTexture.loadFromFile("mario walk animation.png");
	Sprite player;
	player.setTexture(PlayerTexture);
	player.setTextureRect(IntRect(0, 0, 120, 108));
	player.setPosition(80, 285);
	player.setOrigin(player.getLocalBounds().width / 2.0f, 0);
	backgroundTexture.loadFromFile("background.jpg");
	Sprite background;
	background.setTexture(backgroundTexture);
	stageElementsTexture.loadFromFile("stage_elemnts.png");
	Sprite stageElements;
	stageElements.setTexture(stageElementsTexture);
	stageElements.setPosition(0, 165);
	Texture deadTexture;
	deadTexture.loadFromFile("mario_death(i think).png");
	Sprite dead;
	dead.setTexture(deadTexture);

	int framecount = 3;
	int i = 0;
	Clock dtClock;
	float dt = 0;
	const float gravity = 100.0f;
	float velocity = 0.0f;
	float speed = 150.0f;
	float jumpSpeed = -150.0f;
	bool onGround = false;
	bool gameOver = false;
	bool isDead = false;
	while (window.isOpen())
	{
		dt = dtClock.restart().asSeconds();
		while (window.pollEvent(event))
		{
			if (event.type == Event::Closed)
				window.close();
		}
		if (!gameOver) {

			if (Keyboard::isKeyPressed(Keyboard::Right)) {
				player.setScale(1, 1);
				player.move(speed * dt, 0);
				i++;
				i %= framecount;

				player.setTextureRect(IntRect((i * 120), 0, 120, 108));
				if( player.getGlobalBounds().intersects(rectangle0.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle2.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle3.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle4.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle5.getGlobalBounds()))
				{
					player.move(-speed * dt, 0);
				}
			}

			if (Keyboard::isKeyPressed(Keyboard::Left))
			{
				player.setScale(-1, 1);
				player.move(-speed * dt, 0);
				i++;
				i %= framecount;

				player.setTextureRect(IntRect((i * 120), 0, 120, 108));
				if (player.getGlobalBounds().intersects(rectangle0.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle2.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle3.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle4.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle5.getGlobalBounds()))
				{
					player.move(speed * dt, 0);
				}
			}
		}
		if (Keyboard::isKeyPressed(Keyboard::Space) && onGround) {
			velocity = jumpSpeed;
			onGround = false;

		}
		velocity += gravity * dt;
		player.move(0, velocity * dt);
		onGround = false;

		if (player.getGlobalBounds().intersects(rectangle.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle0.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle2.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle3.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle4.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle5.getGlobalBounds())) {
			player.move(0, -velocity * dt);
			velocity = 0;
			onGround = true;

		}
		if (player.getPosition().x > 393 && player.getPosition().x < 1179) {
			view.setCenter(player.getPosition().x, 233);
		}
		if (player.getPosition().y > 466) {
			gameOver = true;
			isDead = true;
			velocity = -200.0f;
			player.setTexture(deadTexture);
		}
		if (player.getGlobalBounds().intersects(rectangle2.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle3.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle4.getGlobalBounds()) || player.getGlobalBounds().intersects(rectangle5.getGlobalBounds()))
		{
			if (velocity > 0) {
				player.move(0, -velocity * dt);
				velocity = 0;
				onGround = true;
			}
		}

		window.clear();
		window.setView(view);
		window.draw(background);
		window.draw(stageElements);
		window.draw(player);
		window.draw(rectangle);
		window.draw(rectangle0);
		window.draw(rectangle2);
		window.draw(rectangle3);
		window.draw(rectangle4);
		window.draw(rectangle5);
		window.display();
	}
	return 0;
}
