#include <QuickSortLib.h>

int values[] = {99, 5, 1, 3, -99};

void setup()
{
    Serial.begin(115200);
    // Sort only indices 1 through 3. Keep the two sentinel values unchanged.
    QuickSort<int>::SortAscending(values, 1, 3);
    for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
        Serial.println(values[i]);
}

void loop() {}
