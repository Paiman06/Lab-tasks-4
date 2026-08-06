#include <iostream>
#include <stdexcept>
using namespace std;

void findECGPeaks(const double* ecg, int size, double& max_peak, double& min_peak) {
    if (size <= 0)
        throw invalid_argument("ECG signal array is empty.");

    max_peak = ecg[0];
    min_peak = ecg[0];

    for (int i = 1; i < size; ++i) {
        if (*(ecg + i) > max_peak) max_peak = *(ecg + i);
        if (*(ecg + i) < min_peak) min_peak = *(ecg + i);
    }
}

int baselineCorrection(double* ecg, int size) {
    if (size <= 0) return 0;

    double sum = 0.0;
    for (int i = 0; i < size; ++i)
        sum += *(ecg + i);

    double avg = sum / size;

    for (int i = 0; i < size; ++i)
        *(ecg + i) -= avg;

    return size;
}

int main() {
    double ecg[] = {0.1, 0.4, 1.2, 0.9, -0.3, -0.5, 0.2, 1.5, -0.1, 0.3};
    int size = sizeof(ecg) / sizeof(ecg[0]);

    cout << "ECG Signal: ";
    for (int i = 0; i < size; ++i) cout << ecg[i] << " ";
    cout << endl;

    
    double max_p, min_p;
    findECGPeaks(ecg, size, max_p, min_p);
    cout << "Max Peak: " << max_p << " mV" << endl;
    cout << "Min Peak: " << min_p << " mV" << endl;

    
    int corrected = baselineCorrection(ecg, size);
    cout << "Corrected Signal (" << corrected << " samples): ";
    for (int i = 0; i < size; ++i) cout << ecg[i] << " ";
    cout << endl;

    return 0;
}
