#pragma once

#include <stddef.h>
#include <stdint.h>

#define HAM_STUDY_ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
    const char* title;
    const char* body;
} HamStudyTopic;

typedef struct {
    const char* name;
    const HamStudyTopic* topics;
    size_t topic_count;
} HamStudyCategory;

extern const HamStudyCategory ham_study_categories[];
extern const size_t ham_study_category_count;
