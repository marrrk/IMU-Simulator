import json
import matplotlib.pyplot as plt

def load_json(file_path):
    data = []

    """Load JSON data from a file."""
    with open(file_path, 'r') as file:
        for line in file:
            data.append(json.loads(line))
    return data

def extract_sensor_data(data):
    times =  []
    accel_x, accel_y, accel_z = [], [], []
    gyro_x, gyro_y, gyro_z = [], [], []

    for entry in data:
        if entry['accel']['x'] == 9999 or entry['accel']['y'] == 9999 or entry['accel']['z'] == 9999 or entry['gyro']['x'] == 9999 or entry['gyro']['y'] == 9999 or entry['gyro']['z'] == 9999:
            continue  # Skip invalid data entries

        times.append(entry['time'])
        accel_x.append(entry['accel']['x'])
        accel_y.append(entry['accel']['y'])
        accel_z.append(entry['accel']['z'])
        gyro_x.append(entry['gyro']['x'])
        gyro_y.append(entry['gyro']['y'])
        gyro_z.append(entry['gyro']['z'])


    return times, (accel_x, accel_y, accel_z), (gyro_x, gyro_y, gyro_z)

def extract_upsampled_data(data):
    times =  []
    accel_x, accel_y, accel_z = [], [], []
    gyro_x, gyro_y, gyro_z = [], [], []

    for packet in data:
        
        for entry in packet['imu']:
            times.append(entry['time'])
            accel_x.append(entry['accel']['x'])
            accel_y.append(entry['accel']['y'])
            accel_z.append(entry['accel']['z'])
            gyro_x.append(entry['gyro']['x'])
            gyro_y.append(entry['gyro']['y'])
            gyro_z.append(entry['gyro']['z'])


    return times, (accel_x, accel_y, accel_z), (gyro_x, gyro_y, gyro_z)

def plot_graphs(sensor_times, upsampled_times,sensor_data, upsampled_data, title_prefix):

    plt.figure(figsize=(12, 6))
    plt.subplot(2, 1, 1)
    plt.plot(sensor_times, sensor_data[0], label='Sensor Data X')
    plt.plot(sensor_times, sensor_data[1], label='Sensor Data Y')
    plt.plot(sensor_times, sensor_data[2], label='Sensor Data Z')
    plt.title(title_prefix + ' Data')
    plt.xlabel('Time')
    plt.ylabel(title_prefix)
    plt.grid()  
    plt.legend()

    plt.subplot(2, 1, 2)
    plt.plot(upsampled_times, upsampled_data[0], label='Upsampled Data X', linestyle='--')
    plt.plot(upsampled_times, upsampled_data[1], label='Upsampled Data Y', linestyle='--')
    plt.plot(upsampled_times, upsampled_data[2], label='Upsampled Data Z', linestyle='--')

    plt.xlabel('Time')
    plt.ylabel(title_prefix)
    plt.legend()
    plt.grid()  
    plt.savefig(title_prefix + ".png")

if __name__ == "__main__":
    sensor_data = load_json('../simulation/Sensors_52Hz.json')
    sensor_times, sensor_accel, sensor_gyro = extract_sensor_data(sensor_data)

    upsampled_data = load_json('../simulation/Upsampled_60Hz.json')
    upsampled_times, upsampled_accel, upsampled_gyro = extract_upsampled_data(upsampled_data)

    plot_graphs(sensor_times, upsampled_times, sensor_accel, upsampled_accel, "Accelerometer")
    plot_graphs(sensor_times, upsampled_times, sensor_gyro, upsampled_gyro, "Gyroscope")
    
    #print(json.dumps(sensor_data, indent=4))