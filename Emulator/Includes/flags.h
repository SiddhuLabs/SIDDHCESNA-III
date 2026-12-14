#ifndef FLAGS_H
#define FLAGS_H

class Flags {
public:
    const bool JMP = true;
    bool Zero = false;
    bool Greater = false;
    bool Smaller = false;
    bool Overflow = false;
    bool Carry = false;
    bool Vblank = false;
    bool KeyReady = false;

    void reset_flags() {
        Zero = false;
        Greater = false;
        Smaller = false;
        Overflow = false;
        Carry = false;
        Vblank = false;
        KeyReady = false;
    }

    void update_flags(bool zero, bool greater, bool smaller, bool overflow, bool carry, bool vblank, bool keyready) {
        Zero = zero;
        Greater = greater;
        Smaller = smaller;
        Overflow = overflow;
        Carry = carry;
        Vblank = vblank;
        KeyReady = keyready;
    }
};
#endif 