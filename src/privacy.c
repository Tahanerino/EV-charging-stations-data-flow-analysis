// In the graph.h file, we defined the Edge as having a field specifying whether it has authorized data transfers
// Here, we want to analyze a specific path and determine whether it contains unauthorized data transfers

#include <stdio.h>
#include "privacy.h"

PrivacyResult check_path_privacy(
    Edge g[V][V],
    const int path[],
    int length,
    unsigned int data_type)
{
    bool violation = false;

    const unsigned int known_types = DATA_LOCATION | DATA_TIME |
                                     DATA_PAYMENT | DATA_ID |
                                     DATA_USAGE | DATA_MODEL;

    if (path == NULL || length < 2 || length > V ||
        data_type == 0 || (data_type & ~known_types) != 0)
    {
        printf("Invalid path parameters\n");
        return INVALID_PATH;
    }

    for (int i = 0; i < length - 1; i++)
    {
        int src = path[i];
        int dest = path[i + 1];

        if (src < 0 || src >= V ||
            dest < 0 || dest >= V)
        {
            printf("Invalid vertex in path\n");
            return INVALID_PATH;
        }

        if (!g[src][dest].exists)
        {
            printf("%d -> %d: Edge does not exist\n",
                   src, dest);
            return INVALID_PATH;
        }

        // Check whether all requested data bits are supported
        if ((g[src][dest].data_mask & data_type) != data_type)
        {
            printf("%d -> %d: Requested data type not supported\n",
                   src, dest);
            return INVALID_PATH;
        }

        printf("%d -> %d: %s\n",
               src, dest,
               g[src][dest].authorized
                   ? "Authorized"
                   : "UNAUTHORIZED");

        if (!g[src][dest].authorized)
        {
            violation = true;
        }

        unsigned int allowed = allowed_data_for_vertex(dest);

        if ((allowed & data_type) != data_type)
        {
            printf("%d -> %d: Recipient is not authorized "
                   "for this data category\n",
                   src, dest);

            violation = true;
        }
    }

    if (violation)
    {
        printf("Privacy policy violation detected!\n");
        return PRIVACY_VIOLATION;
    }

    printf("All transfers are authorized.\n");
    return AUTHORIZED_PATH;
}
