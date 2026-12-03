//
// Created by xiyou on 12/2/2026.
//

#ifndef STORE_H
#define STORE_H

#include "Scene.h"

class Store : public Scene {
public:
    Store();
    Store(Vector2 origin, const char *bgHexCode);
    ~Store();

    void initialize() override;
    void update(float deltaTime) override;
    void render() override;
    void shutdown() override;

private:
    std::vector<Consumable*> mProducts;
    int mCurrentlySelectedIndex = -1;

};
#endif //STORE_H