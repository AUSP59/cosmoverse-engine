#include "cosmoverse/c_api.h"
#include <assert.h>
#include <string.h>
int main(){
    const char* v = cosmoverse_version_c();
    assert(v && v[0] != '\0');
    unsigned long long h = cosmoverse_fnv1a64_c("abc", 3);
    assert(h == 0xe71fa2190541574bULL); /* FNV-1a64("abc") */
    return 0;
}
