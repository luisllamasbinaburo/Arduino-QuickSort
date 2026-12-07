#include <QuickSortLib.h>

float values[] = {1.5f, -0.2f, 3.1f, 0.8f, 1.5f};
const size_t valueCount = sizeof(values) / sizeof(values[0]);

void setup()
{
    Serial.begin(115200);
    QuickSort<float>::SortDescending(values, 0, valueCount - 1);
    for (size_t i = 0; i < valueCount; ++i) Serial.println(values[i], 2);
}

void loop() {}
