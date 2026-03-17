#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

struct CalcConfig {
    int limit;
    long long *sequence;
};

struct SearchConfig {
    long long *sequence;
    int limit;
    int total_queries;
    int *indices;
    long long *out;
};

void *execute_gen(void *ptr) {
    struct CalcConfig *cfg = (struct CalcConfig *)ptr;
    cfg->sequence = malloc((cfg->limit + 1) * sizeof(long long));
    
    if (cfg->sequence == NULL) pthread_exit(NULL);

    if (cfg->limit >= 0) cfg->sequence[0] = 0;
    if (cfg->limit >= 1) cfg->sequence[1] = 1;

    for (int j = 2; j <= cfg->limit; j++) {
        cfg->sequence[j] = cfg->sequence[j - 1] + cfg->sequence[j - 2];
    }
    return NULL;
}

void *execute_lookup(void *ptr) {
    struct SearchConfig *cfg = (struct SearchConfig *)ptr;
    for (int j = 0; j < cfg->total_queries; j++) {
        int idx = cfg->indices[j];
        cfg->out[j] = (idx >= 0 && idx <= cfg->limit) ? cfg->sequence[idx] : -1;
    }
    return NULL;
}

int main() {
    int n_val, s_val;
    pthread_t thread_a, thread_b;

    printf("Enter the term of fibonacci sequence:\n");
    if (scanf("%d", &n_val) != 1 || n_val < 0 || n_val > 40) return 1;

    printf("How many numbers you are willing to search?:\n");
    if (scanf("%d", &s_val) != 1 || s_val <= 0) return 1;

    int *query_arr = malloc(s_val * sizeof(int));
    long long *result_arr = malloc(s_val * sizeof(long long));

    for (int i = 0; i < s_val; i++) {
        printf("Enter search %d:\n", i + 1);
        scanf("%d", &query_arr[i]);
    }

    struct CalcConfig c_data = { .limit = n_val, .sequence = NULL };
    pthread_create(&thread_a, NULL, execute_gen, &c_data);
    pthread_join(thread_a, NULL);

    for (int i = 0; i <= n_val; i++) {
        printf("a[%d] = %lld\n", i, c_data.sequence[i]);
    }

    struct SearchConfig s_data = {
        .sequence = c_data.sequence,
        .limit = n_val,
        .total_queries = s_val,
        .indices = query_arr,
        .out = result_arr
    };

    pthread_create(&thread_b, NULL, execute_lookup, &s_data);
    pthread_join(thread_b, NULL);

    for (int i = 0; i < s_val; i++) {
        printf("result of search #%d = %lld\n", i + 1, result_arr[i]);
    }

    free(c_data.sequence);
    free(query_arr);
    free(result_arr);

    return 0;
}
