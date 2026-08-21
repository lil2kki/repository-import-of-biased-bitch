#pragma once

#define __ARGS0__(...)
#define __ARGS2__(a,b) a b
#define __ARGS4__(a,b,c,d) a b, c d
#define __ARGS6__(a,b,c,d,e,f) a b, c d, e f
#define __ARGS8__(a,b,c,d,e,f,g,h) a b, c d, f, g h
#define __ARGS10__(a,b,c,d,e,f,g,h,i,j) a b, c d, e f, g h, i j
#define __ARGS_N__(a,b,c,d,e,f,g,h,i,j,n,...) __ARGS##n##__
#define ARGS(...) __ARGS_N__(__VA_ARGS__,10,9,8,7,6,5,4,3,2,0,0)(__VA_ARGS__)

#define __CALL_ARGS0__(...)
#define __CALL_ARGS2__(a,b) std::move(b)
#define __CALL_ARGS4__(a,b,c,d) std::move(b), std::move(d)
#define __CALL_ARGS6__(a,b,c,d,e,f) std::move(b), std::move(d), std::move(f)
#define __CALL_ARGS8__(a,b,c,d,e,f,g,h) std::move(b), std::move(d), std::move(f), std::move(h)
#define __CALL_ARGS10__(a,b,c,d,e,f,g,h,i,j) std::move(b), std::move(d), std::move(f), std::move(h), std::move(j)
#define __CALL_ARGS_N__(a,b,c,d,e,f,g,h,i,j,n,...) __CALL_ARGS##n##__
#define CALL_ARGS(...) __CALL_ARGS_N__(__VA_ARGS__,10,9,8,7,6,5,4,3,2,0,0)(__VA_ARGS__)

#define __BUILDER__(name) \
    name& name::operator=(name&& other) noexcept = default; \
    name::name(name&& other) noexcept = default; \
    name::name(std::unique_ptr<Impl> impl): m_impl(std::move(impl)) { } \
    name::~name() = default; \
    name::Builder name::builder() { return {}; } \
    name::Builder::Builder(): m_impl(std::make_unique<Impl>()) { } \
    name::Builder::~Builder() = default; \

#define BUILDER(name) \
    __BUILDER__(name) \
    name name::Builder::build() && { return std::move(m_impl); }

#define PTR_BUILDER(name) \
    __BUILDER__(name) \
    std::unique_ptr<name> name::Builder::build() && { return std::make_unique<name>(name(std::move(m_impl))); }

#define __FIELD_SETTER__(name, type, field, ...) \
    name::Builder&& name::Builder::field(type field) && { \
        m_impl->field = __VA_ARGS__; \
        return std::move(*this); \
    }

#define __FIELD_GETTER__(name, type, field, prefix, upperField) \
    type name::prefix##upperField() const { return m_impl->field; }

#define __FIELD_RELEASE__(name, type, field, upperField, default) \
    type name::release##upperField() { \
        type field = std::move(m_impl->field); \
        m_impl->field = default; \
        return std::move(field); \
    }

#define __FIELD_PRESENT__(name, field, upperField, check) \
    bool name::has##upperField() const { \
        return m_impl->field check; \
    }

#define __CALLBACK_INVOKE__(name, field, callbackName, returnType, ...) \
    returnType name::callbackName(ARGS(__VA_ARGS__)) const { return m_impl->field(CALL_ARGS(__VA_ARGS__)); }

#define PRIMITIVE_FIELD(name, type, field, upperField) \
    __FIELD_SETTER__(name, type, field, field) \
    __FIELD_GETTER__(name, type, field, get, upperField)

#define FIELD(name, type, field, upperField) \
    __FIELD_SETTER__(name, type, field, std::move(field)) \
    __FIELD_GETTER__(name, const type&, field, get, upperField)

#define CALLBACK_FIELD(name, type, field, callbackName, upperField, returnType, ...) \
    FIELD(name, type, field, upperField) \
    __FIELD_PRESENT__(name, field, upperField, != nullptr) \
    __CALLBACK_INVOKE__(name, field, callbackName, returnType, __VA_ARGS__)

#define RELEASABLE_CALLBACK_FIELD(name, type, field, callbackName, upperField, returnType, ...) \
    FIELD(name, type, field, upperField) \
    __FIELD_PRESENT__(name, field, upperField, != nullptr) \
    __FIELD_RELEASE__(name, type, field, upperField, nullptr) \
    __CALLBACK_INVOKE__(name, field, callbackName, returnType, __VA_ARGS__)

#define VECTOR_FIELD(name, type, field, upperField) \
    name::Builder&& name::Builder::field(type field) && { \
        m_impl->field##s.emplace_back(std::move(field)); \
        return std::move(*this); \
    } \
    __FIELD_SETTER__(name, std::vector<type>, field##s, std::move(field##s)) \
    __FIELD_GETTER__(name, std::span<type>, field##s, get, upperField) \
    __FIELD_PRESENT__(name, field##s, upperField, .size()) \
    __FIELD_RELEASE__(name, std::vector<type>, field##s, upperField, std::vector<type>())

#define STRING_FIELD(name, viewType, field, upperField) \
    __FIELD_SETTER__(name, std::string, field, std::move(field)) \
    __FIELD_GETTER__(name, viewType, field, get, upperField)

#define BOOL_FIELD(name, field, upperField) \
    __FIELD_SETTER__(name, bool, field, field) \
    __FIELD_GETTER__(name, bool, field, is, upperField)

#define SAME_NAME_BOOL_FIELD(name, field) \
    __FIELD_SETTER__(name, bool, field, field) \
    __FIELD_GETTER__(name, bool, field, , field)