#include "EnemyFactory.hpp"

using namespace std;


// 'P' = Patroller, 'F' = Flyer
unique_ptr<Enemy> EnemyFactory::create(char typeCode, float x, float y) {
    if (typeCode == 'P') {
        return make_unique<Patroller>(x, y);
    }
    if (typeCode == 'F') {
        return make_unique<Flyer>(x, y);
    }
    return nullptr;
}
