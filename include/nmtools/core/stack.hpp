#ifndef NMTOOLS_CORE_STACK_HPP
#define NMTOOLS_CORE_STACK_HPP

#include "nmtools/meta.hpp"

namespace nmtools::stack
{
    // Instruction dialect for emitted stack programs.
    //
    // A program is a pair of parallel index arrays (opcodes, operands) --
    // the runtime form of an instruction that is either a value-level step
    // or a pure stack shuffle ;
    enum class op_code : int
    {
        // apply node `operand` to its arity values on the stack ;
        // arity 0 nodes (params/constants) push their value
        OP = 0,

        // shuffles ; operand unused (0). SWAP is emitted by the stackifier
        // whenever physical order disagrees with argument order ; DUP/DROP/
        // OVER/ROT complete the Forth-family toolbox and are reserved for
        // future passes (DUP can replace a self-pair spill, DROP discards
        // dead pushes)
        SWAP = 1,
        DUP = 2,
        DROP = 3,
        OVER = 4,
        ROT = 5,

        // slot accesses ; operand = slot number. STORE pops and writes the
        // value into its slot, GET pushes a copy back, TEE is the fused
        // STORE-then-GET of the same slot : write-through, value stays
        GET = 6,
        STORE = 7,
        TEE = 8
    };

    // OP is the only instruction whose operand names a graph node
    constexpr bool takes_node(op_code o) noexcept
    {
        return o == op_code::OP;
    }

    // GET/STORE/TEE name a stack slot with their operand
    constexpr bool takes_slot(op_code o) noexcept
    {
        return o == op_code::GET || o == op_code::STORE || o == op_code::TEE;
    }

    // pure shuffles never touch slots or nodes
    constexpr bool is_shuffle(op_code o) noexcept
    {
        return o == op_code::SWAP || o == op_code::DUP || o == op_code::DROP
            || o == op_code::OVER || o == op_code::ROT;
    }
} // namespace nmtools::stack

#endif // NMTOOLS_CORE_STACK_HPP
