# ESP-32 Car Wired Controller

An educational project based on ESP-32 (DEVKITV1) microcontroller and platform.io. 

This project is the part of a series of educational projects focused on building a small robotic car and it's remote control system.
It's main purpose is recive the data from another [ESP-32 microcontroller](https://github.com/MarkAb167/car_remote_controller/tree/main), that handles signals from two-axis joystick and send it, over ESP NOW wireless connection.  

The main aim is to recieve the data and capsulate it into custom protocol to send it through UART to our [RP2040-ZERO](https://github.com/MarkAb167/rp2040-car-controller/tree/main).(at this page see the protocol structure). 

Some nice features of ESP-32 system architechture are used here. Incoming data lies in the Queue and waits until the task handler takes it and proccess the task(write to uart).This way makes the ESP NOW reciever available most of the time.