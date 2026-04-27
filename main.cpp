#include <SFML/Graphics.hpp>
#include <vector>

int main()
{
    // projectile state
    float posX = 100.f;
    float posY = 300.f;
    float velX = 0.f;
    float velY = 0.f;
    float gravity = 500.f;
	bool launched = false;
	bool rolling = false;
	bool bounced = false;

	// initial conditions
    float launchSpeed = 400.f;
    float launchAngle = 45.f; 
	float scaleFactor = 2.f; // for scaling the trajectory path

	// convert angle to radians
	const float pi = 3.14159265f;
    const float angleRad = launchAngle * (pi / 180.f);

    


	// store the trajectory points for preview and trail
	std::vector<sf::Vector2f> trailPoints;

	// create the ball
    sf::CircleShape ball(10.f);
    ball.setFillColor(sf::Color::White);
    ball.setPosition({ posX, posY });
	ball.setOrigin({ 10.f, 10.f }); // set origin to center of the ball

	// create the trajectory dot
    sf::CircleShape dot(3.f);
    dot.setFillColor(sf::Color::Red);
	dot.setOrigin({ 3.f, 3.f }); // set origin to center of the dot

	// create the window and clock
	sf::Clock clock;
    sf::RenderWindow window(sf::VideoMode({ 1280, 900 }), "Projectile Sim");

    while (window.isOpen())
    {
		// calculate the time since the last frame
		const float deltaTime = clock.restart().asSeconds();

		// get the current window size and mouse position
        float windowWidth = static_cast<float>(window.getSize().x);
        float windowHeight = static_cast<float>(window.getSize().y);

		float mouseX = static_cast<float>(sf::Mouse::getPosition(window).x);
		float mouseY = static_cast<float>(sf::Mouse::getPosition(window).y);

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* resized = event->getIf<sf::Event::Resized>())
            {
                sf::FloatRect visibleArea({ 0.f, 0.f }, { static_cast<float>(resized->size.x), static_cast<float>(resized->size.y) });
                window.setView(sf::View(visibleArea));
            }

			// handle mouse click to launch the projectile
            if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePress->button == sf::Mouse::Button::Left)
                {
                    launched = true;
                    rolling = false;
                    gravity = 500.f; // restore gravity
    
                    velX = (mouseX - posX) * scaleFactor;
                    velY = (mouseY - posY) * scaleFactor;
                }
            }
        }

		
		// update ball position
        window.clear(sf::Color::Black);

        if (launched == false) {
			// calculate the initial velocity components based on the launch angle and speed
            float previewVelX = (mouseX - posX) * scaleFactor;
			float previewVelY = (mouseY - posY) * scaleFactor;

			// clear previous trajectory points
            trailPoints.clear();

            // calculate and draw the trajectory path
            for (float t = 0.f; t < 5.f; t += 0.1f) {
                // calculate position at time t
                float x = posX + previewVelX * t;
                float y = posY + previewVelY * t + 0.5f * gravity * t * t;

                // draw a small dot at the calculated position
                dot.setPosition({ x, y });
                window.draw(dot);

				// store the trajectory points for later use when the projectile is launched

				trailPoints.push_back({ x, y });
            }
        }

		// draw the ball if it has been launched
        if (launched) {

            if (rolling)
            {
                velX *= 0.9995f;
				velY = 0.f;
                posY = windowHeight - ball.getRadius(); // pin to floor
            }
            else
            {
                velY += gravity * deltaTime;
            }

            posY += velY * deltaTime;
            posX += velX * deltaTime;

			// handle collisions with window boundaries
            float radius = ball.getRadius();

            if (posX >= windowWidth - radius && velX > 0) {
                velX = -velX * 0.7f;
                posX = windowWidth - radius;
            }
            else if (posX <= radius && velX < 0) {
                velX = -velX * 0.7f;
                posX = radius;
            }

            if (posY <= radius && velY < 0) {
                velY = -velY * 0.7f;
                posY = radius;
            }

            if (posY >= windowHeight - radius && velY > 0) {
                posY = windowHeight - radius;
                if (std::abs(velY) < 100.f) {
                    velY = 0.f;
                    rolling = true;
                }
                else {
                    velY = -velY * 0.8f;
                    trailPoints.clear();
                }
            }

            // draw the trailpoints after ball is launched
			for (const auto& point : trailPoints)
			{
				dot.setPosition(point);
				window.draw(dot);
			}

            
        }

        ball.setPosition({ posX, posY });
        window.draw(ball);
        
        window.display();
    }

    return 0;
}

