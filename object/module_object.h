#ifndef MODULE_OBJECT_H
#define MODULE_OBJECT_H

#include <string>
#include <map>
#include <memory>
#include <object/object.h>

class ModuleObject : public Object {
public:
    ModuleObject() { m_type = ObjectType::MODULE; }
    ~ModuleObject() = default;

    std::string m_name;
    std::map<std::string, std::shared_ptr<Object>> m_members;

    std::string to_string() override {
        return "<module " + m_name + ">";
    }

    std::shared_ptr<Object> get_member(const std::string &name) {
        if (m_members.find(name) != m_members.end()) {
            return m_members[name];
        }
        return nullptr;
    }

    void set_member(const std::string &name, std::shared_ptr<Object> value) {
        m_members[name] = value;
    }
};

#endif // MODULE_OBJECT_H