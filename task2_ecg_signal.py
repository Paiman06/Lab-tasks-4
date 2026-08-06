def find_ecg_peaks(ecg_signal):
    if not ecg_signal:
        raise ValueError("ECG signal array is empty.")

    max_peak = ecg_signal[0]
    min_peak = ecg_signal[0]

    for i in range(1, len(ecg_signal)):
        if ecg_signal[i] > max_peak:
            max_peak = ecg_signal[i]
        if ecg_signal[i] < min_peak:
            min_peak = ecg_signal[i]

    return max_peak, min_peak

def baseline_correction(ecg_signal):
    if not ecg_signal:
        return 0

    n = len(ecg_signal)
    avg = sum(ecg_signal) / n

    for i in range(n):
        ecg_signal[i] = round(ecg_signal[i] - avg, 4)

    return n

if __name__ == "__main__":
    ecg = [0.1, 0.4, 1.2, 0.9, -0.3, -0.5, 0.2, 1.5, -0.1, 0.3]

    max_p, min_p = find_ecg_peaks(ecg)
    print(f"ECG Signal   : {ecg}")
    print(f"Max Peak     : {max_p} mV")
    print(f"Min Peak     : {min_p} mV")

    count = baseline_correction(ecg)
    print(f"Corrected Signal ({count} samples): {ecg}")
