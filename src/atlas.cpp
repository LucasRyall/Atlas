
#include <cstdlib>
#include <getopt.h>
#include <iostream>
#include "token.h"
#include "parser.h"
#include <unistd.h>

class Args {
public: 
    char* filename = NULL; //maybe not great but it'll do
    bool debug = false;
    Args(int argc, char** argv) {
        int opt;
        while ((opt = getopt(argc, argv, "f:d")) != -1) {
            switch (opt) {
                case 'f':
                    filename = optarg;
                    break;

                case 'd':
                    debug = true;
                    break;

            }
        }
        if (filename == NULL) {
            std::cerr << "No file given to compile\n" << std::flush;
            exit(1);
        }
    }

};

int main(int argc, char** argv) {
    Args args {argc, argv};
    TokenStream token_stream {args.filename};
    return 0;
}
