//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIO_JSONWRAPPER_H
#define SUPERMARIO_JSONWRAPPER_H

#include "cJSON.h"

#ifndef JSON_WRAPPER_H
#define JSON_WRAPPER_H

#include "cJSON.h"
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <initializer_list>

namespace Engine::Json {
    class JsonParser;
    class JsonValue;
    class JsonObject;
    class JsonArray;

// 基础值类型枚举
enum class JsonType {
    Null,
    Boolean,
    Number,
    String,
    Array,
    Object
};

// JSON 值基类
class JsonValue {
    friend JsonObject;
    friend JsonArray;
    friend JsonParser;
public:
    JsonValue() : json_value_(cJSON_CreateNull()) {}
    explicit JsonValue(bool value) : json_value_(cJSON_CreateBool(value)) {}
    explicit JsonValue(int value) : json_value_(cJSON_CreateNumber(static_cast<double>(value))) {}
    explicit JsonValue(double value) : json_value_(cJSON_CreateNumber(value)) {}
    explicit JsonValue(const std::string& value) : json_value_(cJSON_CreateString(value.c_str())) {}
    explicit JsonValue(const char* value) : json_value_(cJSON_CreateString(value)) {}
protected:
    explicit JsonValue(cJSON* value) : json_value_(value) {}

public:
    // 拷贝构造
    JsonValue(const JsonValue& other) {
        json_value_ = cJSON_Duplicate(other.json_value_, true);
    }

    // 移动构造
    JsonValue(JsonValue&& other) noexcept : json_value_(other.json_value_) {
        other.json_value_ = nullptr;
    }

    // 拷贝赋值
    JsonValue& operator=(const JsonValue& other) {
        if (this != &other) {
            cJSON_Delete(json_value_);
            json_value_ = cJSON_Duplicate(other.json_value_, true);
        }
        return *this;
    }

    // 移动赋值
    JsonValue& operator=(JsonValue&& other) noexcept {
        if (this != &other) {
            cJSON_Delete(json_value_);
            json_value_ = other.json_value_;
            other.json_value_ = nullptr;
        }
        return *this;
    }

    virtual ~JsonValue() {
        cJSON_Delete(json_value_);
    }

    // 获取类型
    JsonType getType() const {
        if (!json_value_) return JsonType::Null;
        switch (json_value_->type) {
            case cJSON_False:
            case cJSON_True:
                return JsonType::Boolean;
            case cJSON_Number:
                return JsonType::Number;
            case cJSON_String:
                return JsonType::String;
            case cJSON_Array:
                return JsonType::Array;
            case cJSON_Object:
                return JsonType::Object;
            default:
                return JsonType::Null;
        }
    }

    // 类型检查
    bool isNull() const { return getType() == JsonType::Null; }
    bool isBoolean() const { return getType() == JsonType::Boolean; }
    bool isNumber() const { return getType() == JsonType::Number; }
    bool isString() const { return getType() == JsonType::String; }
    bool isArray() const { return getType() == JsonType::Array; }
    bool isObject() const { return getType() == JsonType::Object; }

    // 获取值
    bool asBool() const {
        if (!isBoolean()) throw std::runtime_error("Not a boolean");
        return cJSON_IsTrue(json_value_) != 0;
    }

    double asDouble() const {
        if (!isNumber()) throw std::runtime_error("Not a number");
        return cJSON_GetNumberValue(json_value_);
    }

    int asInt() const {
        if (!isNumber()) throw std::runtime_error("Not a number");
        return static_cast<int>(cJSON_GetNumberValue(json_value_));
    }

    std::string asString() const {
        if (!isString()) throw std::runtime_error("Not a string");
        return json_value_->valuestring ? json_value_->valuestring : "";
    }

    // 转换为具体类型
    JsonObject toObject() const;
    JsonArray toArray() const;

    // 序列化
    std::string toString() const {
        char* str = cJSON_Print(json_value_);
        if (!str) return "";
        std::string result(str);
        cJSON_free(str);
        return result;
    }

    std::string toStringUnformatted() const {
        char* str = cJSON_PrintUnformatted(json_value_);
        if (!str) return "";
        std::string result(str);
        cJSON_free(str);
        return result;
    }

protected:
    cJSON* get() const { return json_value_; }

private:
    cJSON* json_value_;
};

// JSON 对象类
class JsonObject : public JsonValue {
public:
    JsonObject() : JsonValue(cJSON_CreateObject()) {}
    explicit JsonObject(cJSON* obj) : JsonValue(obj) {
        if (obj && obj->type != cJSON_Object) {
            throw std::runtime_error("Not an object");
        }
    }

    // 设置值
    void set(const std::string& key, const JsonValue& value) {
        if (getType() != JsonType::Object) {
            throw std::runtime_error("Not an object");
        }
        cJSON_AddItemToObject(JsonValue::get(), key.c_str(), cJSON_Duplicate(value.get(), true));
    }

    void set(const std::string& key, bool value) {
        set(key, JsonValue(value));
    }

    void set(const std::string& key, int value) {
        set(key, JsonValue(value));
    }

    void set(const std::string& key, double value) {
        set(key, JsonValue(value));
    }

    void set(const std::string& key, const std::string& value) {
        set(key, JsonValue(value));
    }

    // 获取值
    JsonValue get(const std::string& key) const {
        if (getType() != JsonType::Object) {
            throw std::runtime_error("Not an object");
        }
        cJSON* item = cJSON_GetObjectItem(JsonValue::get(), key.c_str());
        if (!item) {
            return JsonValue(); // 返回 null 值
        }
        return JsonValue(cJSON_Duplicate(item, true));
    }

    // 检查是否存在键
    bool has(const std::string& key) const {
        if (getType() != JsonType::Object) {
            throw std::runtime_error("Not an object");
        }
        return cJSON_HasObjectItem(JsonValue::get(), key.c_str()) != 0;
    }

    // 删除键
    void remove(const std::string& key) {
        if (getType() != JsonType::Object) {
            throw std::runtime_error("Not an object");
        }
        cJSON_DeleteItemFromObject(JsonValue::get(), key.c_str());
    }

    // 获取所有键
    std::vector<std::string> keys() const {
        std::vector<std::string> result;
        if (getType() != JsonType::Object) {
            return result;
        }

        cJSON* current = JsonValue::get()->child;
        while (current) {
            result.push_back(current->string);
            current = current->next;
        }
        return result;
    }

    size_t size() const {
        if (getType() != JsonType::Object) {
            return 0;
        }
        return cJSON_GetArraySize(JsonValue::get());
    }
};

// JSON 数组类
class JsonArray : public JsonValue {
public:
    JsonArray() : JsonValue(cJSON_CreateArray()) {}
    explicit JsonArray(cJSON* arr) : JsonValue(arr) {
        if (arr && arr->type != cJSON_Array) {
            throw std::runtime_error("Not an array");
        }
    }

    // 添加元素
    void add(const JsonValue& value) {
        if (getType() != JsonType::Array) {
            throw std::runtime_error("Not an array");
        }
        cJSON_AddItemToArray(JsonValue::get(), cJSON_Duplicate(value.get(), true));
    }

    void add(bool value) { add(JsonValue(value)); }
    void add(int value) { add(JsonValue(value)); }
    void add(double value) { add(JsonValue(value)); }
    void add(const std::string& value) { add(JsonValue(value)); }

    // 获取元素
    JsonValue get(size_t index) const {
        if (getType() != JsonType::Array) {
            throw std::runtime_error("Not an array");
        }
        cJSON* item = cJSON_GetArrayItem(JsonValue::get(), static_cast<int>(index));
        if (!item) {
            return JsonValue(); // 返回 null 值
        }
        return JsonValue(cJSON_Duplicate(item, true));
    }

    // 设置元素
    void set(size_t index, const JsonValue& value) {
        if (getType() != JsonType::Array) {
            throw std::runtime_error("Not an array");
        }
        cJSON_DeleteItemFromArray(JsonValue::get(), static_cast<int>(index));
        cJSON_InsertItemInArray(JsonValue::get(), static_cast<int>(index), cJSON_Duplicate(value.get(), true));
    }

    // 插入元素
    void insert(size_t index, const JsonValue& value) {
        if (getType() != JsonType::Array) {
            throw std::runtime_error("Not an array");
        }
        cJSON_InsertItemInArray(JsonValue::get(), static_cast<int>(index), cJSON_Duplicate(value.get(), true));
    }

    // 删除元素
    void remove(size_t index) {
        if (getType() != JsonType::Array) {
            throw std::runtime_error("Not an array");
        }
        cJSON_DeleteItemFromArray(JsonValue::get(), static_cast<int>(index));
    }

    size_t size() const {
        if (getType() != JsonType::Array) {
            return 0;
        }
        return cJSON_GetArraySize(JsonValue::get());
    }

    bool empty() const {
        return size() == 0;
    }
};

// JSON 解析器
class JsonParser {
public:
    static JsonValue parse(const std::string& jsonString) {
        cJSON* parsed = cJSON_Parse(jsonString.c_str());
        if (!parsed) {
            throw std::runtime_error("Failed to parse JSON: " + std::string(cJSON_GetErrorPtr()));
        }
        return JsonValue(parsed);
    }

    static JsonValue parseFile(const std::string& filename) {
        FILE* file = fopen(filename.c_str(), "r");
        if (!file) {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        fseek(file, 0, SEEK_END);
        long length = ftell(file);
        fseek(file, 0, SEEK_SET);

        std::vector<char> buffer(length + 1);
        fread(buffer.data(), 1, length, file);
        fclose(file);

        buffer[length] = '\0';
        return parse(std::string(buffer.data()));
    }
};

// JsonValue 转换函数实现
inline JsonObject JsonValue::toObject() const {
    if (!isObject()) {
        throw std::runtime_error("Not an object");
    }
    return JsonObject(cJSON_Duplicate(json_value_, true));
}

inline JsonArray JsonValue::toArray() const {
    if (!isArray()) {
        throw std::runtime_error("Not an array");
    }
    return JsonArray(cJSON_Duplicate(json_value_, true));
}

} // namespace Json

#endif // JSON_WRAPPER_H


#endif //SUPERMARIO_JSONWRAPPER_H