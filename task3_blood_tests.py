import math

def hemoglobin_stats(hb_levels):
    n = len(hb_levels)
    if n == 0:
        raise ValueError("Hemoglobin levels list is empty.")

    avg = sum(hb_levels) / n
    variance = sum((x - avg) ** 2 for x in hb_levels) / n
    std_dev = math.sqrt(variance)

    return round(avg, 3), round(std_dev, 3)

def insert_test_result(results, new_value, index):
    if index < 0 or index > len(results):
        return False
    results.insert(index, new_value)
    return True

def risk_assessment(patient_id, hemoglobin, wbc_count, platelets):
    risks = []

    if hemoglobin < 8:
        risks.append("Severe Anaemia")
    elif hemoglobin < 12:
        risks.append("Mild Anaemia")

    if wbc_count < 4:
        risks.append("Leukopenia")
    elif wbc_count > 11:
        risks.append("Leukocytosis")

    if platelets < 150:
        risks.append("Thrombocytopenia")
    elif platelets > 400:
        risks.append("Thrombocytosis")

    if not risks:
        assessment = f"Patient {patient_id}: All values normal. Low Risk."
    else:
        assessment = f"Patient {patient_id}: Risk(s) detected - {', '.join(risks)}."

    return assessment

if __name__ == "__main__":
    hb_levels = [13.5, 14.0, 12.8, 11.5, 15.2]
    avg, std = hemoglobin_stats(hb_levels)
    print(f"Hb Levels   : {hb_levels}")
    print(f"Average     : {avg} g/dL")
    print(f"Std Dev     : {std} g/dL")

    success = insert_test_result(hb_levels, 10.3, 2)
    print(f"Insert OK   : {success}")
    print(f"Updated List: {hb_levels}")

    report = risk_assessment("P-1042", hemoglobin=7.5, wbc_count=12.5, platelets=140)
    print(f"Assessment  : {report}")
