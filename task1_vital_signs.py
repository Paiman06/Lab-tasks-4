def calculate_bmi(weight_kg, height_m):
    if height_m <= 0:
        raise ValueError("Height must be greater than zero.")
    bmi = weight_kg / (height_m ** 2)
    return round(bmi, 2)

def update_heart_rate_history(hr_history, new_reading, position):
    if position < 0 or position > len(hr_history):
        raise IndexError("Position out of range.")
    hr_history.insert(position, new_reading)

def analyze_vitals(systolic, diastolic, heart_rate):
    if systolic < 120 and diastolic < 80:
        bp_category = "Normal"
    elif systolic < 130 and diastolic < 80:
        bp_category = "Elevated"
    elif systolic < 140 or diastolic < 90:
        bp_category = "High BP Stage 1"
    else:
        bp_category = "High BP Stage 2"

    if heart_rate < 60:
        hr_status = "Bradycardia"
    elif heart_rate <= 100:
        hr_status = "Normal"
    else:
        hr_status = "Tachycardia"

    map_value = round(diastolic + (1/3) * (systolic - diastolic), 2)

    return bp_category, hr_status, map_value

if __name__ == "__main__":
    bmi = calculate_bmi(70, 1.75)
    print(f"BMI: {bmi}")

    hr_history = [72, 75, 80, 78]
    print(f"HR History before: {hr_history}")
    update_heart_rate_history(hr_history, 85, 2)
    print(f"HR History after:  {hr_history}")

    bp_cat, hr_stat, map_val = analyze_vitals(118, 76, 55)
    print(f"BP Category : {bp_cat}")
    print(f"HR Status   : {hr_stat}")
    print(f"MAP         : {map_val} mmHg")
