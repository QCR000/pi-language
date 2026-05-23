#pragma once

#include <object/object.h>

namespace pi
{
    namespace object
    {
        class Error : public Object
        {
        public:
            Error() : Object(OBJECT_ERROR) {}
            ~Error() {}

            virtual string str() const
            {
                return "error: " + m_message;
            }

        public:
            string m_message;
        };
    }
}