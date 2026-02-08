try:
    from bleak.backends.winrt.util import allow_sta
    allow_sta()
except ImportError:
    # Handle the case where allow_sta is not available
    pass

import asyncio
import GamepadConnector
import BluetoothConnector
import time
import pygame

class Main:
    def __init__(self):
        self.controller = GamepadConnector.GamepadConnector()
        self.connection = BluetoothConnector.BluetoothConnector()
        asyncio.run(self.connection.connect())  # Connect via Bluetooth

    def compute_motor_speeds(self, throttle, steering):
        left_motor = throttle - steering
        right_motor = throttle + steering

        # Convert to range 0-255 (PWM values for Arduino)
        left_motor = int(max(0, min(255, (left_motor + 1) * 127.5)))  
        right_motor = int(max(0, min(255, (right_motor + 1) * 127.5)))  

        return left_motor, right_motor

    async def run(self):
        try:
            while True:
                for event in pygame.event.get():
                    if event.type == pygame.KEYDOWN:
                        if event.key == pygame.K_SPACE:
                            print("Emergency Stop! Shutting down motors...")
                            await self.connection.send_command("L0 R0")  # Stop motors
                            await self.connection.close()
                            return

                throttle, steering, _ = self.controller.get_input()
                left_motor, right_motor = self.compute_motor_speeds(throttle, steering)

                command = f"L{left_motor} R{right_motor}"
                await self.connection.send_command(command)

                time.sleep(0.1)

        except KeyboardInterrupt:
            print("Closing connection...")
            await self.connection.close()

# Start main program
main = Main()
asyncio.run(main.run())