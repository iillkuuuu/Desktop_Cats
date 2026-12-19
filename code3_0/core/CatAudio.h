#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <mmsystem.h>
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <vector>
#include <cmath>
#include <atomic>
#include <thread>
#include <algorithm>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "ole32.lib")

class CatAudioEngine
{
private:
    std::vector<uint8_t> meowWav;
    std::vector<uint8_t> jumpWav;
    std::vector<uint8_t> purrWav;

    std::atomic<bool> running{false};
    std::atomic<bool> listenEnabled{false};
    std::atomic<float> currentBeat{0.0f};
    std::thread captureThread;

    // Генерация 16-bit PCM WAV в памяти без внешних файлов
    static std::vector<uint8_t> buildSynthWav(int durationMs, float startFreq, float endFreq, float vibratoHz, float volume)
    {
        const int sampleRate = 22050;
        int numSamples = (sampleRate * durationMs) / 1000;
        int dataSize = numSamples * 2;
        std::vector<uint8_t> buf(44 + dataSize);

        auto writeU32 = [&](size_t off, uint32_t v)
        {
            buf[off] = v & 0xFF;
            buf[off + 1] = (v >> 8) & 0xFF;
            buf[off + 2] = (v >> 16) & 0xFF;
            buf[off + 3] = (v >> 24) & 0xFF;
        };
        auto writeU16 = [&](size_t off, uint16_t v)
        {
            buf[off] = v & 0xFF;
            buf[off + 1] = (v >> 8) & 0xFF;
        };

        memcpy(&buf[0], "RIFF", 4);
        writeU32(4, 36 + dataSize);
        memcpy(&buf[8], "WAVEfmt ", 8);
        writeU32(16, 16);
        writeU16(20, 1); // PCM
        writeU16(22, 1); // Mono
        writeU32(24, sampleRate);
        writeU32(28, sampleRate * 2);
        writeU16(32, 2);
        writeU16(34, 16);
        memcpy(&buf[36], "data", 4);
        writeU32(40, dataSize);

        float phase = 0.0f;
        for (int i = 0; i < numSamples; ++i)
        {
            float t = (float)i / numSamples;
            // Огибающая плавного нарастания и затухания
            float env = std::sin(t * 3.1415926f);
            env = std::pow(env, 0.6f);

            // Плавный переход тона ("мя-а-у")
            float freq = startFreq + (endFreq - startFreq) * std::sin(t * 3.1415926f * 0.85f);
            if (vibratoHz > 0.0f)
                freq += std::sin(t * 6.283185f * vibratoHz) * 18.0f;

            phase += (6.283185f * freq) / sampleRate;
            // Мягкий тембр (основной тон + 2-я гармоника)
            float wave = std::sin(phase) * 0.75f + std::sin(phase * 2.0f) * 0.25f;
            int16_t sample = (int16_t)(wave * env * volume * 32767.0f);

            buf[44 + i * 2] = sample & 0xFF;
            buf[44 + i * 2 + 1] = (sample >> 8) & 0xFF;
        }
        return buf;
    }

    void audioLoop()
    {
        CoInitializeEx(NULL, COINIT_MULTITHREADED);

        IMMDeviceEnumerator *pEnum = nullptr;
        IMMDevice *pDevice = nullptr;
        IAudioClient *pClient = nullptr;
        IAudioCaptureClient *pCapture = nullptr;

        const CLSID CLSID_MMDeviceEnumerator = __uuidof(MMDeviceEnumerator);
        const IID IID_IMMDeviceEnumerator = __uuidof(IMMDeviceEnumerator);
        const IID IID_IAudioClient = __uuidof(IAudioClient);
        const IID IID_IAudioCaptureClient = __uuidof(IAudioCaptureClient);

        if (SUCCEEDED(CoCreateInstance(CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, IID_IMMDeviceEnumerator, (void **)&pEnum)) && pEnum)
        {
            if (SUCCEEDED(pEnum->GetDefaultAudioEndpoint(eRender, eConsole, &pDevice)) && pDevice)
            {
                if (SUCCEEDED(pDevice->Activate(IID_IAudioClient, CLSCTX_ALL, NULL, (void **)&pClient)) && pClient)
                {
                    WAVEFORMATEX *pwfx = nullptr;
                    if (SUCCEEDED(pClient->GetMixFormat(&pwfx)) && pwfx)
                    {
                        if (SUCCEEDED(pClient->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK, 200000, 0, pwfx, NULL)))
                        {
                            if (SUCCEEDED(pClient->GetService(IID_IAudioCaptureClient, (void **)&pCapture)) && pCapture)
                            {
                                pClient->Start();
                                while (running.load())
                                {
                                    Sleep(16);
                                    if (!listenEnabled.load())
                                    {
                                        currentBeat.store(0.0f);
                                        UINT32 pktLen = 0;
                                        while (SUCCEEDED(pCapture->GetNextPacketSize(&pktLen)) && pktLen > 0)
                                        {
                                            BYTE *pData = nullptr;
                                            UINT32 numFrames = 0;
                                            DWORD flags = 0;
                                            if (SUCCEEDED(pCapture->GetBuffer(&pData, &numFrames, &flags, NULL, NULL)))
                                                pCapture->ReleaseBuffer(numFrames);
                                        }
                                        continue;
                                    }

                                    UINT32 pktLen = 0;
                                    float maxAmp = 0.0f;
                                    while (SUCCEEDED(pCapture->GetNextPacketSize(&pktLen)) && pktLen > 0)
                                    {
                                        BYTE *pData = nullptr;
                                        UINT32 numFrames = 0;
                                        DWORD flags = 0;
                                        if (SUCCEEDED(pCapture->GetBuffer(&pData, &numFrames, &flags, NULL, NULL)))
                                        {
                                            if (!(flags & AUDCLNT_BUFFERFLAGS_SILENT) && pData && pwfx->wBitsPerSample == 32)
                                            {
                                                const float *samples = reinterpret_cast<const float *>(pData);
                                                UINT32 total = numFrames * pwfx->nChannels;
                                                for (UINT32 i = 0; i < total; i += pwfx->nChannels)
                                                {
                                                    float v = std::abs(samples[i]);
                                                    if (v > maxAmp)
                                                        maxAmp = v;
                                                }
                                            }
                                            pCapture->ReleaseBuffer(numFrames);
                                        }
                                    }

                                    static float avgEnergy = 0.01f;
                                    float boosted = std::min(1.0f, maxAmp * 14.0f);
                                    avgEnergy = avgEnergy * 0.90f + boosted * 0.10f;

                                    float prev = currentBeat.load();
                                    float target = (boosted > avgEnergy * 1.18f && boosted > 0.025f) ? boosted : (boosted * 0.65f);
                                    float smoothed = (target > prev) ? target : (prev * 0.84f);
                                    currentBeat.store(std::min(1.0f, smoothed));
                                }
                                pClient->Stop();
                                pCapture->Release();
                            }
                        }
                        CoTaskMemFree(pwfx);
                    }
                    pClient->Release();
                }
                pDevice->Release();
            }
            pEnum->Release();
        }

        CoUninitialize();
    }

public:
    bool soundEnabled = true;

    CatAudioEngine()
    {
        meowWav = buildSynthWav(260, 520.0f, 780.0f, 6.0f, 0.12f);
        jumpWav = buildSynthWav(140, 380.0f, 720.0f, 0.0f, 0.10f);
        purrWav = buildSynthWav(320, 140.0f, 120.0f, 26.0f, 0.09f);

        running.store(true);
        captureThread = std::thread(&CatAudioEngine::audioLoop, this);
    }

    ~CatAudioEngine()
    {
        running.store(false);
        if (captureThread.joinable())
            captureThread.join();
    }

    void setMusicReaction(bool enabled)
    {
        listenEnabled.store(enabled);
    }

    float getBeatLevel() const
    {
        return listenEnabled.load() ? currentBeat.load() : 0.0f;
    }

    void playMeow()
    {
        if (soundEnabled && !meowWav.empty())
            PlaySoundA(reinterpret_cast<LPCSTR>(meowWav.data()), NULL, SND_MEMORY | SND_ASYNC | SND_NOSTOP);
    }

    void playJump()
    {
        if (soundEnabled && !jumpWav.empty())
            PlaySoundA(reinterpret_cast<LPCSTR>(jumpWav.data()), NULL, SND_MEMORY | SND_ASYNC | SND_NOSTOP);
    }

    void playPurr()
    {
        if (soundEnabled && !purrWav.empty())
            PlaySoundA(reinterpret_cast<LPCSTR>(purrWav.data()), NULL, SND_MEMORY | SND_ASYNC | SND_NOSTOP);
    }
};
