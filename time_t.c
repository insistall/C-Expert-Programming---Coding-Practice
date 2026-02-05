#include <stdio.h>
#include <time.h>
#include <limits.h>

int main() {
    time_t current_time;    // long int
    double diff;
    printf("Size of time_t: %zu bytes\n", sizeof(current_time));

    current_time = 0x7fffffffffffffL; // ctime不支持long int的最大值，经测试最大只支持这个值
    char *time_str = ctime(&current_time);
    printf("time_t max time: %s", time_str);

    current_time = time(NULL);
    time_str = ctime(&current_time);   // 本地时间
    printf("Current time: %s", time_str);

    time_str = asctime(gmtime(&current_time));  // UTC时间
    printf("Current UTC time: %s", time_str);

    diff = difftime(0x7fffffffffffffL, current_time);
    printf("Difference between max time and current time: %.0f seconds\n", diff);

    // 格式化输出
    long long seconds = (long long)diff;
    int years = seconds / (365 * 24 * 3600);
    seconds %= (365 * 24 * 3600);
    int months = seconds / (30 * 24 * 3600);
    seconds %= (30 * 24 * 3600);
    int weeks = seconds / (7 * 24 * 3600);
    seconds %= (7 * 24 * 3600);
    int days = seconds / (24 * 3600);
    seconds %= (24 * 3600);
    int hours = seconds / 3600;
    seconds %= 3600;
    int minutes = seconds / 60;
    seconds %= 60;

    printf("差值格式化为: %d年 %d月 %d周 %d天 %d小时 %d分钟 %lld秒\n",
           years, months, weeks, days, hours, minutes, seconds);
    return 0;
}