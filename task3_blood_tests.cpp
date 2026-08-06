#include <iostream>
#include <cmath>
#include <string>
#include <stdexcept>
using namespace std;

void hemoglobinStats(const double* hb, int size, double& avg, double& std_dev) {
    if (size <= 0) throw invalid_argument("Array is empty.");

    double sum = 0.0;
    for (int i = 0; i < size; ++i) sum += hb[i];
    avg = sum / size;

    double variance = 0.0;
    for (int i = 0; i < size; ++i)
        variance += (hb[i] - avg) * (hb[i] - avg);
    std_dev = sqrt(variance / size);
}

bool insertTestResult(double* arr, int& size, int capacity,
                      double new_value, int index) {
    if (index < 0 || index > size || size >= capacity)
        return false;
    for (int i = size; i > index; --i)
        arr[i] = arr[i - 1];
    arr[index] = new_value;
    ++size;
    return true;
}

string riskAssessment(const string& patient_id,
                      double hemoglobin, double wbc_count, double platelets) {
    string risks = "";

    if (hemoglobin < 8)        risks += "Severe Anaemia, ";
    else if (hemoglobin < 12)  risks += "Mild Anaemia, ";

    if (wbc_count < 4)         risks += "Leukopenia, ";
    else if (wbc_count > 11)   risks += "Leukocytosis, ";

    if (platelets < 150)       risks += "Thrombocytopenia, ";
    else if (platelets > 400)  risks += "Thrombocytosis, ";

    
    if (risks.size() >= 2) risks = risks.substr(0, risks.size() - 2);

    if (risks.empty())
        return "Patient " + patient_id + ": All values normal. Low Risk.";
    else
        return "Patient " + patient_id + ": Risk(s) detected - " + risks + ".";
}

int main() {
    const int CAP = 20;
    double hb[CAP] = {13.5, 14.0, 12.8, 11.5, 15.2};
    int size = 5;

    double avg, std_dev;
    hemoglobinStats(hb, size, avg, std_dev);
    cout << "Average : " << avg     << " g/dL" << endl;
    cout << "Std Dev : " << std_dev << " g/dL" << endl;

    bool ok = insertTestResult(hb, size, CAP, 10.3, 2);
    cout << "Insert OK: " << (ok ? "true" : "false") << endl;
    cout << "Updated : ";
    for (int i = 0; i < size; ++i) cout << hb[i] << " ";
    cout << endl;

    string report = riskAssessment("P-1042", 7.5, 12.5, 140);
    cout << "Assessment: " << report << endl;

    return 0;
}
