#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"


void print_six_five(int);

int
main(int argc, char *argv[])
{
    if(argc > 1) {
        for(int i = 1; i < argc; i++) {
            int fd = open(argv[i], O_RDONLY);
            if(fd < 0) {
                fprintf(2, "sixfive: cannot open %s\n", argv[i]);
                goto FAIL;
            }

            print_six_five(fd);
            close(fd);
        }
    } else {
        print_six_five(0);
    }

    exit(1);

FAIL:
    exit(0);
}

void print_six_five(int fd) {
    int result = 0;
    char c = 0;
    int is_number = 0;
    while(read(fd, &c, 1) > 0) {
        if((c - '0' <= '9' - '0') && (c - '0' >= 0)) {
            result = result * 10 + (c - '0');
            is_number = 1;
        } else if(is_number) {
            if(result % 5 == 0 || result % 6 == 0) {
                fprintf(1, "%d\n", result);
            }

            result = 0;
            is_number = 0;
        }
    }

    // Deal with the final number with EOF
    if(is_number && (result % 5 == 0 || result % 6 == 0))
        fprintf(1, "%d\n", result);
}