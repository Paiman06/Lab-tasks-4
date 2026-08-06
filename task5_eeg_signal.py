def apply_filter(signal, coefficients):
    n_signal = len(signal)
    n_coeff  = len(coefficients)

    if n_signal == 0 or n_coeff == 0:
        raise ValueError("Signal or coefficients list is empty.")

    filtered = []
    for i in range(n_signal):
        value = 0.0
        for j in range(n_coeff):
            if i - j >= 0:
                value += signal[i - j] * coefficients[j]
        filtered.append(round(value, 4))

    return filtered

def count_and_flag_symptom(log_ref, symptom):
    log = log_ref[0]
    count = log.lower().count(symptom.lower())

    if count > 0:
        note = f" [FLAGGED: '{symptom}' found {count} time(s)]"
    else:
        note = f" [INFO: '{symptom}' not found in log]"

    log_ref[0] = log + note
    return count, log_ref[0]

if __name__ == "__main__":
    eeg_signal = [1.0, 2.0, 3.0, 4.0, 3.0, 2.0, 1.0, 0.5]
    coeffs     = [0.25, 0.5, 0.25]

    filtered = apply_filter(eeg_signal, coeffs)
    print(f"Original Signal : {eeg_signal}")
    print(f"Filter Coeffs   : {coeffs}")
    print(f"Filtered Signal : {filtered}")

    symptom_log = ["seizure detected; patient stable; mild tremor; seizure subsided"]
    target = "seizure"
    count, updated_log = count_and_flag_symptom(symptom_log, target)
    print(f"\nSymptom Searched: '{target}'")
    print(f"Count           : {count}")
    print(f"Updated Log     : {updated_log}")
