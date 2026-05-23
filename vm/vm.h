#pragma once

#include <vector>
#include <memory>
#include <stdexcept>

#include <object/header.h>
using namespace pi::object;

#include <compiler/compiler.h>
using namespace pi::compiler;

#include <vm/frame.h>

namespace pi
{
    namespace vm
    {
        const int MAX_GLOBAL_SIZE = 65536;

        class VM
        {
        public:
            VM();
            ~VM() = default;

            void run();
            void show() const;

            // binary
            void run_binary_operation(Code::Opcode op);
            void run_binary_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_binary_float_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_binary_string_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_binary_string_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_binary_list_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_binary_list_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);

            // minus
            void run_minus_operation();

            // tilde
            void run_tilde_operation();

            // bit
            void run_bit_logic_operation(Code::Opcode op);
            void run_bit_shift_operation(Code::Opcode op);

            // compare
            void run_compare_operation(Code::Opcode op);
            void run_compare_bool_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_compare_integer_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_compare_float_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_compare_string_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_compare_null_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_compare_diff_type_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);

            // logic
            void run_logic_operation(Code::Opcode op);
            void run_logic_bool_operation(Code::Opcode op, const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_not_operation();

            // ++ or --
            void run_increase_operation();
            void run_decrease_operation();

            // list
            void run_list_operation(int num);

            // hash
            void run_hash_operation(int num);

            // index
            void run_index_operation();
            void run_list_index_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index);
            void run_hash_index_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index);
            void run_string_index_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index);

            void run_index_assign_operation();
            void run_list_index_assign_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index, const std::shared_ptr<Object> & value);
            void run_hash_index_assign_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & index, const std::shared_ptr<Object> & value);

            // property
            void run_property_operation();
            void run_hash_property_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & prop);

            // property assign
            void run_property_assign_operation();
            void run_hash_property_assign_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & prop, const std::shared_ptr<Object> & value);

            // in
            void run_in_operation();
            void run_in_string_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_in_list_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);
            void run_in_hash_operation(const std::shared_ptr<Object> & left, const std::shared_ptr<Object> & right);

            // call
            void run_call_operation(int num);
            void run_call_closure(const std::shared_ptr<Object> & fn, int num);
            void run_call_builtin(const std::shared_ptr<Object> & fn, int num);

            // closure
            void run_closure_operation(int idx);

            // method
            void run_method_operation(int num);
            void run_string_method_operation(const std::shared_ptr<Object> & obj, const std::shared_ptr<Object> & method, const std::vector<std::shared_ptr<Object>> & args);
            void run_list_method_operation(const std::shared_ptr<Object> & obj, const std::shared_ptr<Object> & method, const std::vector<std::shared_ptr<Object>> & args);
            void run_hash_method_operation(const std::shared_ptr<Object> & obj, const std::shared_ptr<Object> & method, const std::vector<std::shared_ptr<Object>> & args);

            // next
            void run_next_operation();

            // reset
            void run_reset_operation();

            void push(const std::shared_ptr<Object> & obj);
            void push_integer(int64_t value);
            void push_float(double value);
            void push_bool(bool value);
            void push_null();
            void push_string(const string & value);
            void push_error(const char * format, ...);
            std::shared_ptr<Object> top();
            std::shared_ptr<Object> pop();
            std::shared_ptr<Object> last_pop();

            bool is_error(const std::shared_ptr<Object> & obj);
            bool is_true(const std::shared_ptr<Object> & obj);
            bool is_null(const std::shared_ptr<Object> & obj);
            std::shared_ptr<Object> cast_from_integer_to_float(const std::shared_ptr<Object> & obj);

            void push_frame(const std::shared_ptr<Frame> & frame);
            std::shared_ptr<Frame> pop_frame();

        public:
            std::vector<std::shared_ptr<Object>> m_stack;
            std::vector<std::shared_ptr<Object>> m_globals;
            std::vector<std::shared_ptr<Object>> m_constants;
            std::shared_ptr<Object> m_last_pop;
            std::shared_ptr<Frame> m_frame;
        };
    }
}