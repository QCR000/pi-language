#include <ast/class_node.h>
#include <ast/header.h>

namespace pi
{
    namespace ast
    {
        ClassNode::ClassNode() : Expression(Node::NODE_CLASS)
        {
            m_body = std::make_shared<Block>();
        }

        Json ClassNode::json()
        {
            Json json;
            json["type"] = "ClassNode";
            json["token"] = m_token.json();
            json["name"] = m_name ? m_name->json() : Json();
            json["base_class"] = m_base_class ? m_base_class->json() : Json();

            Json methods_json;
            for (auto & method : m_methods)
            {
                methods_json[method.first] = method.second->json();
            }
            json["methods"] = methods_json;

            json["body"] = m_body ? m_body->json() : Json();
            return json;
        }
    }
}