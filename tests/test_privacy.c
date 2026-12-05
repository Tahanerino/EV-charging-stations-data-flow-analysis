#include <assert.h>
#include <stdio.h>
#include "../src/privacy.h"

int main(void) {
    Edge g[V][V] = {0};
    init_graph(g);
    int location[] = {0,1,2};
    int billing[] = {0,1,2,5};
    int disclosure[] = {0,1,2,7};
    int no_edge[] = {0,7};
    int bad_vertex[] = {0,V};

    assert(check_path_privacy(g, location, 3, DATA_LOCATION) == AUTHORIZED_PATH);
    assert(check_path_privacy(g, billing, 4, DATA_ID) == AUTHORIZED_PATH);
    assert(check_path_privacy(g, billing, 4, DATA_PAYMENT) == INVALID_PATH);
    assert(check_path_privacy(g, no_edge, 2, DATA_LOCATION) == INVALID_PATH);
    assert(check_path_privacy(g, bad_vertex, 2, DATA_LOCATION) == INVALID_PATH);
    assert(check_path_privacy(g, location, 3, 0) == INVALID_PATH);
    assert(check_path_privacy(g, location, 0, DATA_LOCATION) == INVALID_PATH);
    assert(check_path_privacy(g, location, 3, DATA_LOCATION | DATA_TIME) == AUTHORIZED_PATH);

    simulate_attack(g);
    assert(check_path_privacy(g, disclosure, 4, DATA_LOCATION) == PRIVACY_VIOLATION);
    assert(check_path_privacy(g, disclosure, 4, DATA_LOCATION | DATA_TIME) == PRIVACY_VIOLATION);
    assert(check_path_privacy(g, disclosure, 4, DATA_PAYMENT) == INVALID_PATH);

    puts("PASS privacy: valid, invalid, mixed masks, unauthorized, malformed paths");
    return 0;
}
