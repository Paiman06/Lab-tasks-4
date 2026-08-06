#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>
#include <sstream>
using namespace std;

void applyFilter(const double* signal,   int n_signal,
                 const double* coeffs,   int n_coeff,
                 double*       filtered)
{
    for (int i = 0; i < n_signal; ++i) {
        double value = 0.0;
        for (int j = 0; j < n_coeff; ++j) {
            if (i - j >= 0)
                value += signal[i - j] * coeffs[j];
        }
        filtered[i] = value;
    }
}

int countAndFlagSymptom(string* log, const string& symptom) {
    
    string log_lower = *log;
    string sym_lower = symptom;
    transform(log_lower.begin(), log_lower.end(), log_lower.begin(), ::tolower);
    transform(sym_lower.begin(), sym_lower.end(), sym_lower.begin(), ::tolower);

    int count = 0;
    size_t pos = 0;
    while ((pos = log_lower.find(sym_lower, pos)) != string::npos) {
        ++count;
        pos += sym_lower.size();
    }

    string note;
    if (count > 0)
    {
        ostringstream message;
        message << " [FLAGGED: '" << symptom << "' found " << count << " time(s)]";
        note = message.str();
    }
    else
        note = " [INFO: '" + symptom + "' not found in log]";

    *log += note;   
    return count;
}

int main() {
    
    double eeg[]     = {1.0, 2.0, 3.0, 4.0, 3.0, 2.0, 1.0, 0.5};
    double coeffs[]  = {0.25, 0.5, 0.25};
    int    n_sig     = sizeof(eeg)    / sizeof(eeg[0]);
    int    n_coeff   = sizeof(coeffs) / sizeof(coeffs[0]);
    double filtered[8] = {};

    applyFilter(eeg, n_sig, coeffs, n_coeff, filtered);

    cout << "Original Signal : ";
    for (int i = 0; i < n_sig; ++i) cout << eeg[i] << " ";
    cout << endl;

    cout << "Filtered Signal : ";
    for (int i = 0; i < n_sig; ++i) cout << filtered[i] << " ";
    cout << endl;

    
    string log = "seizure detected; patient stable; mild tremor; seizure subsided";
    string target = "seizure";

    int count = countAndFlagSymptom(&log, target);
    cout << "\nSymptom Searched: '" << target << "'" << endl;
    cout << "Count           : " << count   << endl;
    cout << "Updated Log     : " << log     << endl;

    return 0;
}
