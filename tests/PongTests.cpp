#include "TestSupport.hpp"
#include "PongMatch.hpp"

int main()
{
    PongMatch match;
    for (int i = 0; i < 3; ++i) match.update(0.25f, -1, 1);
    check(near(match.left.getPosition().y, 0), "top paddle limit");
    check(near(match.right.getPosition().y + match.right.getSize().y, PongMatch::height), "bottom paddle limit");
    check(near(match.ball.getCentre().x, PongMatch::centre.x), "ball waits for serve");

    match.serve();
    match.ball.setPosition({120, 70});
    match.velocity = {-740, 0};
    match.update(0.2f, 0, 0);
    check(match.velocity.x > 0 && match.velocity.y > 0, "fast off-centre return");
    check(!match.ball.intersects(match.left), "ball leaves paddle");

    match.ball.setPosition({680, 550});
    match.velocity = {740, 0};
    match.update(0.2f, 0, 0);
    check(match.velocity.x < 0 && near(match.velocity.y, 0), "straight return on right");

    match.ball.setPosition({400, 12});
    match.velocity = {300, -200};
    match.update(0.05f, 0, 0);
    check(match.velocity.y > 0 && match.ball.getCentre().y >= PongMatch::radius, "wall rebound");

    match.ball.setPosition({75, 300});
    match.velocity = {-500, 0};
    match.update(0.25f, 0, 0);
    check(match.rightScore == 1 && match.state == PongMatch::State::Ready, "miss awards one point");
    match.leftScore = PongMatch::winningScore - 1;
    match.serve();
    match.ball.setPosition({760, 300});
    match.velocity = {500, 0};
    match.update(0.25f, 0, 0);
    check(match.state == PongMatch::State::Finished && match.leftScore == PongMatch::winningScore, "match won");
    match.serve();
    check(match.leftScore == 0 && match.rightScore == 0 && match.state == PongMatch::State::Playing, "rematch");
}
