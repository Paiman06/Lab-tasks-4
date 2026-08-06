#include <iostream>
#include <stdexcept>
using namespace std;

double averageTemperature(const double* voltages, int size) {
    if (size <= 0)
        throw invalid_argument("Voltage readings array is empty.");

    double total = 0.0;
    for (int i = 0; i < size; ++i)
        total += (*(voltages + i) * 100.0) - 273.15;

    return total / size;
}

int filterNoisyReadings(double* readings, int& size,
                        double valid_min, double valid_max) {
    int write_idx = 0;
    for (int read_idx = 0; read_idx < size; ++read_idx) {
        if (readings[read_idx] >= valid_min && readings[read_idx] <= valid_max) {
            readings[write_idx] = readings[read_idx];
            ++write_idx;
        }
    }
    size = write_idx;   
    return write_idx;
}

int main() {
    
    double voltages[] = {3.73, 3.74, 3.72, 3.75, 3.71};
    int v_size = sizeof(voltages) / sizeof(voltages[0]);

    double avg_temp = averageTemperature(voltages, v_size);
    cout << "Average Temp     : " << avg_temp << " C" << endl;

    
    double sensor_data[] = {3.73, 0.01, 3.74, 5.50, 3.72, 3.75, -1.0, 3.71, 99.9, 3.70};
    int s_size = sizeof(sensor_data) / sizeof(sensor_data[0]);

    cout << "\nBefore Filtering : ";
    for (int i = 0; i < s_size; ++i) cout << sensor_data[i] << " ";
    cout << endl;

    int valid_count = filterNoisyReadings(sensor_data, s_size, 3.60, 3.80);

    cout << "After Filtering  : ";
    for (int i = 0; i < s_size; ++i) cout << sensor_data[i] << " ";
    cout << endl;
    cout << "Valid Readings   : " << valid_count << endl;

    return 0;
}
