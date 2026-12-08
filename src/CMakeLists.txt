# Sources shared by the game and editor.
target_include_directories(Box3dEngine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

target_sources(Box3dEngine PRIVATE
    engine/core/engine.cpp
    engine/core/box3d_world.cpp
    engine/world/world.cpp
    engine/world/entity_spawning.cpp
    engine/world/world_render.cpp
    engine/world/entityRegistry.cpp
    engine/world/quakeBsp.cpp
    engine/gameplay/systems/interaction.cpp
    engine/gameplay/systems/triggerManager.cpp
    engine/gameplay/characters/first_person_character.cpp
)

target_sources(Box3dGame PRIVATE
    game/main.cpp
    game/rendering/gameRenderer.cpp
    Debug/debugger.cpp
)

