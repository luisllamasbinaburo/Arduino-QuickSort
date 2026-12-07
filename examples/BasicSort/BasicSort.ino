#include <QuickSortLib.h>

int values[] = {5, 1, 4, 2, 3};
const size_t valueCount = sizeof(values) / sizeof(values[0]);

void setup()
{
    Serial.begin(115200);
    // Both endpoints are included. For an empty array, skip the call.
    QuickSort<int>::SortAscending(values, 0, valueCount - 1);
    for (size_t i = 0; i < valueCount; ++i) Serial.println(values[i]);
}

void loop() {}
