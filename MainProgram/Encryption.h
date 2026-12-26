#include <AES.h>
#include <Crypto.h>
#include <string.h>
#pragma once

#define AES_BLOCK_SIZE 16  // AES block size (128 bits = 16 bytes)

class Encryption {
public:
  Encryption() {
    aes128.setKey(key, sizeof(key));
  }
  ~Encryption() {}

  byte key[16] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F };
  AES128 aes128;

  /* 
  Encrypts given string in place using AES-256 in ECB mode.
  Arguments:
    const char* plaintext - String containing data to encrypt
    bytes key[] - Secret key
  */
  byte *aesEncrypt(String &plaintext, size_t *outLen) {
    // Pad data
    String paddedPlaintext = pad(plaintext);
    size_t paddedLen = paddedPlaintext.length();
    byte *ciphertext = new byte[paddedLen];

    // Cast plaintext string to byte array
    const byte *plaintextBytes = reinterpret_cast<const byte *>(paddedPlaintext.c_str());

    // Encrypt data block by block
    for (int i = 0; i < paddedPlaintext.length(); i += AES_BLOCK_SIZE) {
      aes128.encryptBlock(
        &ciphertext[i], &plaintextBytes[i]);
    }

    *outLen = paddedLen;
    return ciphertext;
  }

  byte *aesDecrypt(const byte *ciphertext, size_t length, size_t *outLen) {
    // 1. Validate input
    if (!ciphertext || length == 0 || length % AES_BLOCK_SIZE != 0) {
      Serial.println("Invalid ciphertext length");
      *outLen = 0;
      return nullptr;
    }

    // 2. Allocate buffer for decrypted data
    byte *decrypted = new byte[length];
    if (!decrypted) {
      *outLen = 0;
      return nullptr;
    }

    // 3. Decrypt each block
    for (size_t i = 0; i < length; i += AES_BLOCK_SIZE) {
      aes128.decryptBlock(decrypted + i, ciphertext + i);
    }

    // 4. Remove and validate PKCS#7 padding
    size_t padLen = decrypted[length - 1];

    // Validate padding
    if (padLen == 0 || padLen > AES_BLOCK_SIZE) {
      Serial.println("Invalid padding byte");
      delete[] decrypted;
      *outLen = 0;
      return nullptr;
    }

    // Check all padding bytes
    for (size_t i = length - padLen; i < length; i++) {
      if (decrypted[i] != padLen) {
        Serial.println("Padding mismatch");
        delete[] decrypted;
        *outLen = 0;
        return nullptr;
      }
    }

    *outLen = length - padLen;
    return decrypted;
  }

private:
  /*
  Pads input string to have size that is a multiple of 16 (AES_BLOCK_SIZE)
  */
  String pad(String &input) {
    int originalLen = input.length();
    int padLen = AES_BLOCK_SIZE - (originalLen % AES_BLOCK_SIZE);

    String padded = input;
    for (int i = 0; i < padLen; i++) {
      padded += (char)padLen;  // PKCS#7: pad with value = pad length
    }

    return padded;
  }
};