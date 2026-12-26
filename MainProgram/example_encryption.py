from Crypto.Cipher import AES
from Crypto.Util.Padding import unpad, pad
from Crypto.Random import get_random_bytes


def aes_encrypt(plaintext, key):
    cipher = AES.new(key, AES.MODE_CBC)
    print("iv:")
    print(cipher.iv)
    ct_bytes = cipher.encrypt(pad(plaintext.encode(), AES.block_size))
    return cipher.iv + ct_bytes  # Append IV to ciphertext for decryption


def aes_decrypt(ciphertext, key):
    iv = ciphertext[:AES.block_size]
    ct = ciphertext[AES.block_size:]
    cipher = AES.new(key, AES.MODE_CBC, iv)
    decrypted = unpad(cipher.decrypt(ct), AES.block_size)
    return decrypted.decode()


key = get_random_bytes(32)

message = "Hello there"

ciphertext = aes_encrypt(message, key)

print("ciphertext:", ciphertext)
decrypted_message = aes_decrypt(ciphertext, key)

print("decrypted:", decrypted_message)
