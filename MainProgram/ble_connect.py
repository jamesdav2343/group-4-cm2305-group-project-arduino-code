import asyncio
from bleak import BleakClient
import signal
import sys
import binascii
from Crypto.Cipher import AES
from Crypto.Util.Padding import unpad, pad


# Graceful exit handler
def signal_handler(sig, frame):
    print("\nShutting down...")
    if asyncio.get_event_loop().is_running():
        for task in asyncio.all_tasks():
            task.cancel()
    print("Exited successfully")
    sys.exit(0)


aes_key = bytes([
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F
])


def aes128_decrypt(encrypted_message):
    """
    Decrypts AES-128 ECB message with PKCS#7 padding
    Args:
        encrypted_message: Encrypted bytes
    Returns:
        bytes: Decrypted message
    """
    cipher = AES.new(aes_key, AES.MODE_ECB)
    decrypted = cipher.decrypt(encrypted_message)
    return unpad(decrypted, AES.block_size)

async def run():
    address = "CB642B81-916C-7278-8513-B38A137D3CC1"
    char_uuid = "0000ffe1-0000-1000-8000-00805f9b34fb"

    print(f"Connecting to {address}...")
    buffer = bytearray()

    try:
        async with BleakClient(address, timeout=5.0) as client:
            print("Connected to BLE module!")

            def notification_handler(sender, data):
                nonlocal buffer
                try:
                    print(f"Received: {data}")
#                    print(len(data))
                    buffer += data

                    if len(buffer) % AES.block_size == 0:
                        decrypted = aes128_decrypt(buffer)
                        print(decrypted)
                        buffer.clear()



#                    if "\n" in buffer:
#                        messages, buffer = buffer.split("\n", 1)
#                        for message in messages.splitlines():
#                            if ":" in message:
#                                try:
#                                    length, hex_data = message.split(":") #Data is now iv and ciphertext
#                                    iv_hex = hex_data[:32] #get iv.
#                                    hex_ciphertext = hex_data[32:] #get ciphertext.
#                                    print("hex ciphertext here")
#                                    print(hex_ciphertext)
#                                    decrypted_data = decrypt_data(hex_ciphertext, iv_hex, key_hex) #pass iv_hex
#                                    if decrypted_data is not None:
#                                        print(f"Decrypted: {decrypted_data}")
#
#                                        parts = decrypted_data.split('|')
#                                        if len(parts) >= 3:
#                                            device_id = parts[0]
#                                            sensor_type = parts[1]
#                                            message = parts[2]
#
#                                            print(f"Device ID: {device_id}")
#                                            print(f"Sensor: {sensor_type}")
#                                            print(f"Message: {message}")
#
#                                            if sensor_type == "MOTION":
#                                                print("Motion detected! Taking action...")
#                                            elif sensor_type == "SOUND":
#                                                print("Sound detected! Taking action...")
#                                except ValueError as ve:
#                                    print(f"Error decrypting data: {ve}")
#                                except Exception as e:
#                                    print(f"General decryption error: {e}")
#
                except Exception as e:
                    print(f"Error processing message: {e}")

            await client.start_notify(char_uuid, notification_handler)

            print("Listening for sensor alerts. Press Ctrl+C to exit.")
            try:
                while True:
                    await asyncio.sleep(0.1)
            except asyncio.CancelledError:
                print("Connection loop cancelled")
            finally:
                await client.stop_notify(char_uuid)
                print("Notifications stopped")

    except Exception as e:
        print(f"Connection error: {e}")
        print("Make sure the BLE device is powered on and in range.")

# Set up signal handler for graceful exit
signal.signal(signal.SIGINT, signal_handler)

# Main function
if __name__ == "__main__":
    try:
        asyncio.run(run())
    except asyncio.CancelledError:
        print("Main task cancelled")
    except KeyboardInterrupt:
        print("\nExiting through KeyboardInterrupt handler")
    finally:
        print("Application shut down")
