#ifndef PRIVACY_H
#define PRIVACY_H

#include "graph.h"

typedef enum {
    INVALID_PATH,
    AUTHORIZED_PATH,
    PRIVACY_VIOLATION
} PrivacyResult;

PrivacyResult check_path_privacy(
    Edge g[V][V],
    const int path[],
    int length,
    unsigned int data_type
);

#endif