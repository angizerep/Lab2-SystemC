#include <systemc.h>
#include "nand_gate.cpp"
#include "nor_gate.cpp"

int sc_main(int, char*[]) {
    sc_signal<bool> A, B, C;
    sc_signal<bool> Y1_nand;   // salida de la NAND
    sc_signal<bool> Z;         // salida final de la NOR

    NandGate nand1("nand1");
    NorGate  nor1("nor1");

    // Cableado de la cascada
    nand1.a(A);  nand1.b(B);  nand1.y(Y1_nand);
    nor1.a(Y1_nand); nor1.b(C); nor1.y(Z);

    std::cout << "A B C | Z = NOR( NAND(A,B), C ) = !( !(A&B) + C )\n";

    for (int i = 0; i < 8; ++i) {
        A = (i >> 2) & 1;
        B = (i >> 1) & 1;
        C =  i       & 1;

        sc_start(1, SC_NS);

        std::cout << A.read() << " " << B.read() << " " << C.read()
                << " | " << Z.read() << "\n";
    }

    return 0;
}