#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

double calculateBMI(double weight_kg, double height_m) {
    if (height_m <= 0)
        throw invalid_argument("Height must be greater than zero.");
    return weight_kg / (height_m * height_m);
}

void updateHeartRateHistory(int* hr_array, int& size, int new_reading, int position) {
    if (position < 0 || position > size)
        throw out_of_range("Position out of range.");
    for (int i = size; i > position; --i)
        hr_array[i] = hr_array[i - 1];
    hr_array[position] = new_reading;
    ++size;
}

void analyzeVitals(int systolic, int diastolic, int heart_rate,
                   string& bp_category, string& hr_status, double& map_value) {
    
    if (systolic < 120 && diastolic < 80)
        bp_category = "Normal";
    else if (systolic < 130 && diastolic < 80)
        bp_category = "Elevated";
    else if (systolic < 140 || diastolic < 90)
        bp_category = "High BP Stage 1";
    else
        bp_category = "High BP Stage 2";

    
    if (heart_rate < 60)
        hr_status = "Bradycardia";
    else if (heart_rate <= 100)
        hr_status = "Normal";
    else
        hr_status = "Tachycardia";

    
    map_value = diastolic + (1.0 / 3.0) * (systolic - diastolic);
}

int main() {
    
    double bmi = calculateBMI(70.0, 1.75);
    cout << "BMI: " << bmi << endl;

    
    const int CAPACITY = 10;
    int hr_array[CAPACITY] = {72, 75, 80, 78};
    int size = 4;

    cout << "HR History before: ";
    for (int i = 0; i < size; ++i) cout << hr_array[i] << " ";
    cout << endl;

    updateHeartRateHistory(hr_array, size, 85, 2);

    cout << "HR History after:  ";
    for (int i = 0; i < size; ++i) cout << hr_array[i] << " ";
    cout << endl;

    
    string bp_cat, hr_stat;
    double map_val;
    analyzeVitals(118, 76, 55, bp_cat, hr_stat, map_val);
    cout << "BP Category : " << bp_cat  << endl;
    cout << "HR Status   : " << hr_stat << endl;
    cout << "MAP         : " << map_val << " mmHg" << endl;

    return 0;
}
