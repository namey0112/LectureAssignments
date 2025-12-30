
## Exercise 1: Designing an Audio Source Interface with an Abstract Class

1. Design an Abstract Base Class:

```cpp
class AudioSource { 
public:
	virtual ~AudioSource() {} 
	
	virtual bool open(const char* source_path) = 0; 
	virtual size_t read(char* buffer, size_t bytes_to_read) = 0; 
	virtual bool seek(long offset) = 0; 
	virtual void close() = 0; 
};
```

2. Explain the Design:
When you use `virtual ... = 0`functions, you telling the compiler that every class derive from that class must `override` all the `virtual ... = 0`functions or the compiler will show error. Therefore, all the derived class do not rely on each other, only rely on the `Base` class (`AudioSource`) -> much easier to maintain.

3. Implement a Concrete Class:
```cpp
class LocalFileSource : public AudioSource {
private:
    FILE* fileHandle;
public:
    LocalFileSource() : fileHandle(nullptr) {}
    ~LocalFileSource() {
        close();
    }
    bool open(const char* source_path) override {
        std::cout << "[File] Opening file: " << source_path << "\n";
        fileHandle = std::fopen(source_path, "rb");
        return (fileHandle != nullptr);
    }
    size_t read(char* buffer, size_t bytes_to_read) override {
        if (!fileHandle) return 0;
        size_t bytesRead = std::fread(buffer, 1, bytes_to_read, fileHandle);
        std::cout << "[File] Read " << bytesRead << " bytes from disk.\n";
        return bytesRead;
    }
    bool seek(long offset) override {
        if (!fileHandle) return false;
        std::cout << "[File] Seeking to offset " << offset << "\n";
        return (std::fseek(fileHandle, offset, SEEK_SET) == 0);
    }
    void close() override {
        if (fileHandle) {
            std::fclose(fileHandle);
            fileHandle = nullptr;
            std::cout << "[File] File closed.\n";
        }
    }
};
```

4. Use Polymorphism:
```cpp
void playMusic(AudioSource* source, const char* path) {
	if (!source->open(path)) {
        std::cout << "Error: Could not open source.\n";
        return;
    }
    char buffer[1024];
    source->read(buffer, 512);
    source->seek(100);
    source->close();
}

int main() {
	LocalFileSource fileSource;
	playMusic(&fileSource, "mysong.mp3");
	
	BluetoothAudioSource btSource;
	playMusic(&btSource, "Headphones_QC35"); 
	
	return 0; 
}
```

## Exercise 2: Encapsulation and the friend Keyword for Hardware Control

```cpp
class Equalizer; // Forward Declaration for CarAudioSystem know Equalizer exists.

// 1. Design the CarAudioSystem Class
class CarAudioSystem {
private:
    float hardware_volume;
    float hardware_balance;
public:
    CarAudioSystem() : hardware_volume(5.0f), hardware_balance(0.0f) {}
    void setVolume(float vol) {
        if (vol < 0.0f || vol > 10.0f) {
            std::cout << "[Warning] Volume must be 0-10. Request ignored.\n";
            return;
        }
        hardware_volume = vol;
        std::cout << "-> User set volume to: " << hardware_volume << "\n";
    }
    void setBalance(float bal) {
        if (bal < -100.0f || bal > 100.0f) {
            std::cout << "[Warning] Balance invalid. Request ignored.\n";
            return;
        }
        hardware_balance = bal;
        std::cout << "-> User set balance to: " << hardware_balance << "\n";
    }
    // 2. Use friend:
    // Tell CarAudioSystem that Equalizer is friend 
    friend class Equalizer;
    // Now Equalizer have special access to the private and protected members of CarAudioSystem
};

class Equalizer {
public:
    void applySuperBassMode(CarAudioSystem& system) {
        // Use CarAudioSystem private members directly
        if (system.hardware_volume < 8.0f) {
            system.hardware_volume += 2.0f;
        }
        system.hardware_balance = 0.0f;
    }
};
```

3. Analysis:
- Pros:
	- Sometimes, you need to modify the actual variable and do not want to check anything or some DSP runs thousand times per sec it do not want to go through any extend calculation. So `friend` in this situation help to do that.
- Cons:
	- Using `friend` will lose encapsulation. Abusing `friend` will make the code to be "Spaghetti", lose ability to control your code.
