#include <stdio.h>
#include <stdlib.h>
#include "fwlib32.h"

#define BUFSIZE 1024  // buffer for reading lines

// Function to read and print a program by number

short download_program(short h, long prgnum) {
    char buf[BUFSIZE + 1];
    short ret;
    long len;

    ret = cnc_upstart3(h, 0, prgnum, prgnum);
    if (ret != EW_OK) {
        printf("Failed to start upload for O%ld: %d\n", prgnum, ret);
        return ret;
    }

    do {
        len = BUFSIZE;
        ret = cnc_upload3(h, &len, buf);
        if (ret == EW_OK || ret == EW_BUFFER) {
            buf[len] = '\0';
            printf("%s", buf);
        } else {
            printf("Error uploading O%ld: %d\n", prgnum, ret);
            break;
        }
    } while (ret == EW_OK || ret == EW_BUFFER);

    ret = cnc_upend3(h);
    if (ret != EW_OK) {
        printf("Error ending upload for O%ld: %d\n", prgnum, ret);
    }

    return ret;
}

void example( short h )
{
        struct odbpro buf ;
        cnc_rdprgnum( h, &buf ) ;
        printf( "CURRENT(O%d)  MAIN(O%d)\n", buf.data, buf.mdata ) ;
}
int main() {
    short ret, h;
    ODBPROGINFO prog_info;

    ret = cnc_startupprocess(3, "./wip.log");
    if (ret != EW_OK) {
        printf("Startup error: %d (may already be initialized)\n", ret);
    }

    // Connect to CNC
    ret = cnc_allclibhndl3("192.168.0.56", 8193, 10, &h);
    if (ret != EW_OK) {
        printf("Connection failed: %d\n", ret);
        return ret;
    }

    // Get currently running program info
    // ret = cnc_rdproginfo(h, &prog_info);
    // if (ret != EW_OK) {
    //     printf("Failed to read program info: %d\n", ret);
    //     cnc_freelibhndl(h);
    //     return ret;
    // }

    // printf("Current program number: O%ld\n", prog_info.prog_number);
    // printf("Sequence number: %ld\n", prog_info.seq_number);
    // printf("Status: %s\n", (prog_info.status == 0) ? "Stopped" : "Running");

    // Download and print the program line by line
    download_program(h, 345 );

    example(h);

    cnc_freelibhndl(h);
    return 0;
}
