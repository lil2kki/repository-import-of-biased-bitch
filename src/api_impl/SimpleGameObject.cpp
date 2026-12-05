#include <SimpleGameObject.hpp>
#include "CustomObject.hpp"

using namespace object_collab;
using namespace geode::prelude;

struct SimpleGameObject::Impl {
    int objectID;
    ModState loadedOn;
    std::unordered_map<uint16_t, std::string> properties;
};

Result<SimpleGameObject> SimpleGameObject::from(int objectID, std::unordered_map<uint16_t, std::string> properties, ModState loadedOn) {
    SimpleGameObject object(objectID, loadedOn);

    for (auto& [key, value] : properties) {
        if (Result<bool> result = object.setProperty(key, std::move(value)); result.isErr()) return Err(std::move(result).unwrapErr());
    }

    return Ok(std::move(object));
}

Result<SimpleGameObject> SimpleGameObject::from(std::string_view objectString, ModState loadedOn) {
    if (objectString.empty()) {
        return Err("Empty string provided");
    } else if (objectString.contains(';') && !objectString.ends_with(';')) {
        return Err("Only 1 object allowed");
    } else if (std::count(objectString.begin(), objectString.end(), ',') % 2 == 0) {
        return Err("Uneven amount of properties");
    }

    SimpleGameObject object(0, loadedOn);
    size_t offset = 0;

    do {
        size_t nextOffset = objectString.find(',', offset);
        GEODE_UNWRAP_INTO(const uint16_t key, utils::numFromString<uint16_t>(objectString.substr(offset, nextOffset - offset)));
        nextOffset = objectString.find(',', offset = nextOffset + 1);

        if (Result<bool> result = object.setProperty(key, std::string(objectString.substr(offset, nextOffset - offset)))) {
            offset = nextOffset;
        } else {
            return Err(std::move(result).unwrapErr());
        }
    } while (offset++ != std::string_view::npos);

    return Ok(std::move(object));
}

Result<SimpleGameObject> SimpleGameObject::from(GameObject* object, GJBaseGameLayer* gameLayer, ModState loadedOn) {
    return SimpleGameObject::from(object->getSaveString(gameLayer), loadedOn);
}

SimpleGameObject& SimpleGameObject::operator=(SimpleGameObject&& other) noexcept = default;

SimpleGameObject::operator std::string() && {
    return std::move(*this).str();
}

SimpleGameObject::operator std::string() const& {
    return this->str();
}

SimpleGameObject::SimpleGameObject(SimpleGameObject&& other) noexcept = default;

SimpleGameObject::SimpleGameObject(int objectID, ModState loadedOn): m_impl(std::make_unique<Impl>()) {
    m_impl->objectID = objectID;
    m_impl->loadedOn = loadedOn;
}

SimpleGameObject::~SimpleGameObject() = default;

int SimpleGameObject::getObjectID() const {
    return m_impl->objectID;
}

void SimpleGameObject::setObjectID(int objectID) {
    m_impl->objectID = objectID;
}

ModState SimpleGameObject::getLoadCondition() const {
    return m_impl->loadedOn;
}

void SimpleGameObject::setLoadCondition(ModState loadedOn) {
    m_impl->loadedOn = loadedOn;
}

bool SimpleGameObject::defaultLoadCondition() const {
    return m_impl->loadedOn != ModState::Any;
}

std::optional<std::string_view> SimpleGameObject::getProperty(uint16_t key) const {
    if (const auto entry = m_impl->properties.find(key); entry == m_impl->properties.end()) {
        return std::nullopt;
    } else {
        return entry->second;
    }
}

geode::Result<bool> SimpleGameObject::setProperty(uint16_t key, std::string value) {
    if (key == 0) {
        this->setLoadCondition(GEODE_UNWRAP(utils::numFromString<ModState>(value)));

        return Ok(true);
    } else if (key == 1) {
        this->setObjectID(GEODE_UNWRAP(utils::numFromString<int>(value)));

        return Ok(true);
    } else if (key > 600) {
        return Err("{} is invalid. The max key GD supports is 600", key);
    } else {
        return Ok(m_impl->properties.emplace(key, std::move(value)).second);
    }
}

GameObject* SimpleGameObject::makeObject(GJBaseGameLayer* gameLayer, bool lowDetail) && {
    std::vector<std::string> props(606);
    std::vector<void*> presents(606);

    for (auto& [key, value] : m_impl->properties) {
        props[key] = std::move(value);
        presents[key] = gameLayer;
    }

    if (this->defaultLoadCondition()) {
        props[0] = utils::numToString(static_cast<uint8_t>(m_impl->loadedOn));
        presents[0] = gameLayer;
    }

    props[1] = utils::numToString(m_impl->objectID);
    presents[1] = gameLayer;

    return GameObject::objectFromVector(props, presents, gameLayer, lowDetail);
}

GameObject* SimpleGameObject::makeObject(GJBaseGameLayer* gameLayer, bool lowDetail) const& {
    std::vector<std::string> props(606);
    std::vector<void*> presents(606);

    for (const auto& [key, value] : m_impl->properties) {
        props[key] = value;
        presents[key] = gameLayer;
    }

    if (this->defaultLoadCondition()) {
        props[0] = utils::numToString(static_cast<uint8_t>(m_impl->loadedOn));
        presents[0] = gameLayer;
    }

    props[1] = utils::numToString(m_impl->objectID);
    presents[1] = gameLayer;

    return GameObject::objectFromVector(props, presents, gameLayer, lowDetail);
}

std::string SimpleGameObject::str() && {
    std::string result;

    if (this->defaultLoadCondition()) {
        result += fmt::format("0,{},", static_cast<uint8_t>(m_impl->loadedOn));
    }

    result += fmt::format("1,{}", m_impl->objectID);

    for (auto& [key, value] : m_impl->properties) {
        result += ',';
        result += utils::numToString(key);
        result += ',';
        result += std::move(value);
    }

    return result;
}

std::string SimpleGameObject::str() const& {
    StringBuffer buffer;

    if (this->defaultLoadCondition()) {
        buffer.append("0,{},", static_cast<uint8_t>(m_impl->loadedOn));
    }

    buffer.append("1,{}", m_impl->objectID);

    for (auto& [key, value] : m_impl->properties) {
        buffer.append(",{},{}", key, value);
    }

    std::string result = buffer.str();

    result.pop_back();

    return result;
}