#include "../include/states.h"

blState genBlState(int n, size_t stepLimit) {
    return (blState){.i = (size_t)n - 1, .j = 0, .stepLimit = stepLimit, .n = n};
}

gnState genGnState(int n, size_t stepLimit) {
    return (gnState){.i = 0, .n = n, stepLimit};
}

fsState genFsState(int n, size_t stepLimit) {
    return (fsState){.i = 1, .n = n, .left = 0, .right = 1, .state = 0, .stepLimit = stepLimit};
}

qsState quick_sort_init(size_t n, size_t stepLimit) {
    qsState st = {};
    st.n = n;
    st.stepLimit = stepLimit;
    st.state = 0;
    st.stackTop = -1;
    st.pLow = st.pHigh = 0;
    st.pi = st.pj = 0;

    if (n > 1) {
        st.stackTop = 0;
        st.stack[0].low = 0;
        st.stack[0].high = n - 1;
    }
    return st;
}
