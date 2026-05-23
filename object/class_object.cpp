#include <object/class_object.h>
using namespace pi::object;

Class::Class() : Object(OBJECT_CLASS)
{
}

Instance::Instance(std::shared_ptr<Class> cls) : Object(OBJECT_INSTANCE), m_class(cls)
{
}

std::shared_ptr<Object> Instance::get_property(const std::string & name)
{
    auto it = m_properties.find(name);
    if (it != m_properties.end())
    {
        return it->second;
    }
    return Object::new_null();
}

void Instance::set_property(const std::string & name, std::shared_ptr<Object> value)
{
    m_properties[name] = value;
}

std::shared_ptr<Object> Instance::call_method(const std::string & name, const std::vector<std::shared_ptr<Object>> & args, Environment * env)
{
    // 方法调用由 Evaluator::apply_class_method 处理
    return nullptr;
}