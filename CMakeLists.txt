cmake_minimum_required(VERSION 4.0)
project(finalProject)

set(CMAKE_CXX_STANDARD 23)

add_executable(finalProject
    main.cpp
        game/game.h
        game/Game.cpp
        game/Scene.h
        game/Scene.cpp
        entities/Entity.h
        entities/Entity.cpp
        game/Map.h
        entities/Player.h
        entities/Player.cpp
        items/weapons/Weapon.h
        items/weapons/Weapon.cpp
        items/item.h
        items/Item.cpp
        entities/CodingGoblin.h
        entities/CodingGoblin.cpp
        entities/Enemy.h
        entities/Enemy.cpp
        items/weapons/FireSword.h
        items/weapons/FireSword.cpp
        game/Map.cpp
        game/LevelA.h
        game/LevelA.cpp
        items/weapons/FrostScythe.h
        items/weapons/FrostScythe.cpp
        items/weapons/LightningFlail.cpp
        items/weapons/LightningFlail.h
        game/ChooseWeapon.h
        game/ChooseWeapon.cpp
        items/consumables/Consumable.h
        items/consumables/Consumable.cpp
        items/consumables/Moonshine.h
        items/consumables/Moonshine.cpp
        items/consumables/Hourglass.h
        items/consumables/Hourglass.cpp
        game/Store.h
        game/Store.cpp
        entities/GymTroll.h
        entities/GymTroll.cpp
        entities/MagicLich.h
        entities/MagicLich.cpp
        game/TitleScreen.h
        game/TitleScreen.cpp
        game/Intro.h
        game/Intro.cpp
        game/Tutorial.h
        game/Tutorial.cpp
        game/LevelB.h
        game/LevelB.cpp
        game/LevelBoss.h
        entities/ChaosCrystal.h
        entities/ChaosCrystal.cpp
        game/LevelBoss.cpp
        entities/Missile.h
        entities/Missile.cpp
        game/VillainSpeech.h
        game/VillainSpeech.cpp
        game/Win.h
        game/Win.cpp
        game/Lose.h
        game/Lose.cpp
        game/CharacterIntro.h
        game/CharacterIntro.cpp
        shaders/ShaderProgram.h
        shaders/ShaderProgram.cpp
)

target_include_directories(finalProject PRIVATE
        C:/raylib/include
)

target_link_directories(finalProject PRIVATE
        C:/raylib/lib
)

target_link_libraries(finalProject PRIVATE
        raylib
        opengl32
        gdi32
        winmm
)