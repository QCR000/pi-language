#include <ast/try_node.h>

namespace pi
{
    namespace ast
    {
        TryNode::TryNode() : Statement(NODE_TRY)
        {
        }

        Json TryNode::json()
        {
            Json json;
            json["type"] = name();
            json["token"] = m_token.json();
            json["try_block"] = m_try_block ? m_try_block->json() : Json();
            json["finally_block"] = m_finally_block ? m_finally_block->json() : Json();
            return json;
        }
    }
}