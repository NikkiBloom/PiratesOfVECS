import pygame

class GamepadConnector:
    def __init__(self):
        pygame.init()
        pygame.joystick.init()
        
        if pygame.joystick.get_count() == 0:
            print("No controller detected. Connect a gamepad and restart.")
            exit()

        self.joystick = pygame.joystick.Joystick(0)
        self.joystick.init()
        print(f"Connected to {self.joystick.get_name()}")

    def get_input(self):
        pygame.event.pump()
        throttle = self.joystick.get_axis(1)  # Forward/Backward on joystick 1
        steering = self.joystick.get_axis(3)  # Left/Right on joystick 2
        offense = self.joystick.get_button(1) # Sample code for an additional function
        return throttle, steering
