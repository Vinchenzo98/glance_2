#!/usr/bin/env python3
"""
Download Whisper model for Glance AI Assistant
"""

import os
import sys
import hashlib
import urllib.request
from pathlib import Path

# Model configuration
MODEL_URL = "https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin"
MODEL_FILENAME = "ggml-base.en.bin"
EXPECTED_SIZE = 147964211  # bytes (~141 MB) - updated to match actual model size

def download_with_progress(url, destination):
    """Download file with progress bar"""
    print(f"Downloading {MODEL_FILENAME}...")
    print(f"URL: {url}")
    print(f"Destination: {destination}")

    def report_progress(block_num, block_size, total_size):
        downloaded = block_num * block_size
        percent = min(100, (downloaded * 100) // total_size)
        bar_length = 50
        filled_length = int(bar_length * downloaded // total_size)
        bar = '=' * filled_length + '-' * (bar_length - filled_length)

        mb_downloaded = downloaded / (1024 * 1024)
        mb_total = total_size / (1024 * 1024)

        print(f'\r[{bar}] {percent}% ({mb_downloaded:.1f}/{mb_total:.1f} MB)', end='')

    urllib.request.urlretrieve(url, destination, report_progress)
    print()  # New line after progress bar

def verify_file(filepath):
    """Verify downloaded file"""
    if not os.path.exists(filepath):
        print(f"Error: File not found: {filepath}")
        return False

    file_size = os.path.getsize(filepath)
    print(f"File size: {file_size} bytes ({file_size / (1024 * 1024):.2f} MB)")

    # Check size (with 1MB tolerance)
    tolerance = 1024 * 1024  # 1 MB
    if abs(file_size - EXPECTED_SIZE) > tolerance:
        print(f"Warning: File size mismatch. Expected ~{EXPECTED_SIZE} bytes")
        print(f"The file may be corrupted. Consider re-downloading.")
        return False

    print("File verification passed!")
    return True

def main():
    # Determine project root (parent of scripts directory)
    script_dir = Path(__file__).parent
    project_root = script_dir.parent
    models_dir = project_root / "models"

    # Create models directory if it doesn't exist
    models_dir.mkdir(exist_ok=True)

    destination = models_dir / MODEL_FILENAME

    # Check if model already exists
    if destination.exists():
        print(f"Model already exists: {destination}")
        response = input("Re-download? (y/n): ")
        if response.lower() != 'y':
            print("Skipping download.")
            return 0

    try:
        # Download model
        download_with_progress(MODEL_URL, str(destination))

        # Verify download
        if verify_file(str(destination)):
            print(f"\nSuccess! Model downloaded to: {destination}")
            print("You can now build and run Glance AI Assistant.")
            return 0
        else:
            print("\nDownload verification failed. Please try again.")
            return 1

    except Exception as e:
        print(f"\nError downloading model: {e}")
        print("Please download manually from:")
        print(MODEL_URL)
        return 1

if __name__ == "__main__":
    sys.exit(main())
