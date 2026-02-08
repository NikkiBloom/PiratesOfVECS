from bleak import BleakClient
import bleak
# pip install bleak

class BluetoothConnector:
    def __init__(self, device_name="The GOATBOAT"): # Add the name of your boat here
        self.device_name = device_name
        self.device_address = None
        self.client = None

    async def connect(self):
        # Discover devices and find the one matching the broadcast name
        devices = await bleak.BleakScanner.discover()
        for device in devices:
            if self.device_name in device.name:
                self.device_address = device.address
                break

        if self.device_address:
            self.client = BleakClient(self.device_address)
            await self.client.connect()
            print(f"Connected to {self.device_name}")
        else:
            print(f"Device {self.device_name} not found!")
            return

    async def send_command(self, command):
        if self.client and self.client.is_connected:
            # Write the command as bytes
            await self.client.write_gatt_char(0x2A00, command.encode())
            print(f"Sent: {command}")
        else:
            print("Not connected to Bluetooth device!")

    async def close(self):
        if self.client and self.client.is_connected:
            await self.client.disconnect()
            print("Bluetooth connection closed.")
