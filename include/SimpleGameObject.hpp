#pragma once

#include <Geode/Geode.hpp>
#include "dll.hpp"

namespace object_collab {
    enum class ModState {
        Any,
        Loaded,
        Unloaded
    };

    class CustomObjectInterface;

    class OBJC_API_DLL SimpleGameObject {
        struct Impl;

        std::unique_ptr<Impl> m_impl;
    public:
        static geode::Result<SimpleGameObject> from(int objectID, std::unordered_map<uint16_t, std::string> properties, ModState loadedOn = ModState::Any);
        static geode::Result<SimpleGameObject> from(std::string_view objectString, ModState loadedOn = ModState::Any);
        static geode::Result<SimpleGameObject> from(GameObject* object, GJBaseGameLayer* gameLayer, ModState loadedOn = ModState::Any);

        SimpleGameObject& operator=(SimpleGameObject&& other) noexcept;
        SimpleGameObject& operator=(const SimpleGameObject& other) noexcept = delete;
        operator std::string() &&;
        operator std::string() const&;

        SimpleGameObject(SimpleGameObject&& other) noexcept;
        SimpleGameObject(const SimpleGameObject& other) noexcept = delete;
    private:
        SimpleGameObject(int objectID, ModState loadedOn);
    public:
        ~SimpleGameObject();
        [[nodiscard]] int getObjectID() const;
        void setObjectID(int objectID);
        [[nodiscard]] ModState getLoadCondition() const;
        void setLoadCondition(ModState loadedOn);
        [[nodiscard]] bool defaultLoadCondition() const;
        [[nodiscard]] std::optional<std::string_view> getProperty(uint16_t key) const;
        [[nodiscard]] geode::Result<bool> setProperty(uint16_t key, std::string value);
        [[nodiscard]] GameObject* makeObject(GJBaseGameLayer* gameLayer, bool lowDetail) &&;
        [[nodiscard]] GameObject* makeObject(GJBaseGameLayer* gameLayer, bool lowDetail) const&;
        [[nodiscard]] std::string str() &&;
        [[nodiscard]] std::string str() const&;
    };
}