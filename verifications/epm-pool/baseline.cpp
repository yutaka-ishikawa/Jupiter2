#include <cstdio>
#include "host/keystone.h"

int
main(int argc, char **argv)
{
    Keystone::Enclave instance;
    Keystone::Params params;
    Keystone::Error result;

    if (argc != 4) {
	return 2;
    }
    params.setFreeMemSize(48UL << 20);
    params.setUntrustedSize(256UL << 10);
    result = instance.init(argv[1], argv[2], argv[3], params);
    printf("TLS init=%d\n", static_cast<int>(result));
    if (result != Keystone::Error::Success) {
	return 10;
    }
    result = instance.destroy();
    printf("TLS destroy=%d\n", static_cast<int>(result));
    return result == Keystone::Error::Success ? 0 : 1;
}
