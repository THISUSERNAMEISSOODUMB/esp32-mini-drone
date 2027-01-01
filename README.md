# ESP32 Mini Drone

I'm building a small quadcopter I can fly from my phone over Wi-Fi. I'm still picking out parts, so I started with the controller.

![Phone controller with simulated motor outputs](docs/controller.png)

The controller runs in a browser and simulates all four motor outputs. [Download the ZIP](https://github.com/THISUSERNAMEISSOODUMB/esp32-mini-drone/archive/refs/heads/main.zip), unzip it and open `index.html` to try it.

The [ESP32 sketch](firmware/MiniDrone/MiniDrone.ino) compiles, but I haven't tested it on hardware yet. My first test will be getting live gyro readings from the MPU6050 on my phone.
