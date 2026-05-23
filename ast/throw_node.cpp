#include <ast/throw_node.h>

namespace pi
{
    namespace ast
    {
        Json ThrowNode::json()
        {
            Json json;
            json["type"] = name();
            json["token"] = m_token.json();
            json["expression"] = m_expression ? m_expression->json() : Json();
            return json;
        }
    }
}