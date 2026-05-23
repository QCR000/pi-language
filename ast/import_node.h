#pragma once

#include <ast/node.h>

namespace pi
{
    namespace ast
    {
        class ImportNode : public Expression
        {
        public:
            ImportNode() : Expression(NODE_IMPORT) {}
            ~ImportNode() = default;

            std::string m_module_name;
            std::vector<std::string> m_imports;
            std::string m_alias;
            std::string m_file_path;

            Json json() override {
                Json json;
                json["type"] = name();
                json["module_name"] = m_module_name;
                Json imports(Json::JSON_ARRAY);
                for (const auto& imp : m_imports) {
                    imports.append(imp);
                }
                json["imports"] = imports;
                json["alias"] = m_alias;
                json["file_path"] = m_file_path;
                return json;
            }
        };
    }
}
