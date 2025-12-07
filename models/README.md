# Whisper Model Files

This directory contains Whisper model files for speech transcription.

## Required Model

**ggml-base.en.bin** (74MB)
- English-only base model
- Good balance of speed and accuracy
- Download URL: https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin

## Automatic Download

The application will attempt to download the model automatically on first run if it's not found.

## Manual Download

If automatic download fails, manually download and place the file here:

```bash
# Windows PowerShell
Invoke-WebRequest -Uri "https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin" -OutFile "ggml-base.en.bin"

# Linux/Mac
wget https://huggingface.co/ggerganov/whisper.cpp/resolve/main/ggml-base.en.bin
```

## Verification

After download, verify the file:
- File name: `ggml-base.en.bin`
- File size: ~74 MB (77,704,715 bytes)
- Location: `models/ggml-base.en.bin`

## Alternative Models

For testing or different requirements, you can use:

- **ggml-tiny.en.bin** (75MB) - Faster but less accurate
- **ggml-small.en.bin** (244MB) - Better accuracy, slower
- **ggml-medium.en.bin** (769MB) - High accuracy, much slower

Download from: https://huggingface.co/ggerganov/whisper.cpp/tree/main

Note: Update the model path in Settings if using a different model.
