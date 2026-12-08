import serial

ser = serial.Serial("/dev/ttyACM0")

try:
    with open("data.csv", "w") as file:
        file.write("time,distance" + "\n")
        file.flush()
        while True:
            line = ser.readline().decode("utf-8").strip()
            print(line)
            file.write(line + "\n")
            file.flush()

except KeyboardInterrupt:
    print("Recording Stopped")

finally:
    ser.close()
