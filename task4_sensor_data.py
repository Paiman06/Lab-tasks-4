def average_temperature(voltage_readings):
    if not voltage_readings:
        raise ValueError("Voltage readings list is empty.")

    n = len(voltage_readings)
    total_temp = 0.0
    for i in range(n):
        temp = (voltage_readings[i] * 100) - 273.15
        total_temp += temp

    return round(total_temp / n, 3)

def filter_noisy_readings(readings, valid_min, valid_max):
    write_idx = 0
    for read_idx in range(len(readings)):
        if valid_min <= readings[read_idx] <= valid_max:
            readings[write_idx] = readings[read_idx]
            write_idx += 1

    del readings[write_idx:]

    return write_idx

if __name__ == "__main__":
    voltages = [3.73, 3.74, 3.72, 3.75, 3.71]
    avg_temp = average_temperature(voltages)
    print(f"Voltage Readings : {voltages}")
    print(f"Average Temp     : {avg_temp} °C")

    sensor_data = [3.73, 0.01, 3.74, 5.50, 3.72, 3.75, -1.0, 3.71, 99.9, 3.70]
    print(f"\nBefore Filtering : {sensor_data}")
    valid_count = filter_noisy_readings(sensor_data, 3.60, 3.80)
    print(f"After Filtering  : {sensor_data}")
    print(f"Valid Readings   : {valid_count}")
