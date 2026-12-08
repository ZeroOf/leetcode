# leetcode

c++ leetcode workspace, work with leetcode plugin.

## leetcode plugin setting

1. directory setting: project root directory
2. filename setting:
    `${question.titleSlug}`
3. code template:
    ```
    \#include <all.h>

    namespace $!velocityTool.snakeCaseName(${question.titleSlug}) {
    ${question.code}
    }

    TEST($!velocityTool.smallCamelCaseName(${question.titleSlug}), demo) {
        $!velocityTool.snakeCaseName(${question.titleSlug})::Solution s;
    }
    ```