## Exercise 1: Multiple Inheritance and "The Diamond Problem"

1. Analysis:

```plaintext
	 DigitalAccess
	/             \
AudioContent    Playable
	\             /
	  PlayableSong
```

When inheritance like that, `AudioContent`have a copy of `DigitalAccess` and also `Playable`. So when create `PlayableSong` inherit those 2, `PlayableSong`have 2 `DigitalAccess` and become ambiguous (do not know to get `licenseID` from `AudioContent` or `Playable`).

2. Fix the **Bug**:

```cpp
class DigitalAccess { public: long licenseID; };
class AudioContent : virtual public DigitalAccess { public: int bitrate; };
class Playable : virtual public DigitalAccess { public: int duration; };

class PlayableSong : public AudioContent, public Playable {};
```

3. Explanation:
When use `virtual inheritance`the compiler do not embed all the data of the base class only tell derived class hold a `vbptr` to a `DigitalAccess`memory for all classes inherit it to use.

## Exercise 2: Method Overriding and Changing Access Levels

1. Design:

```cpp
class GenericAudioSource {
public:
	virtual void connect() {};
};
class BluetoothSource : public GenericAudioSource {
private:
	void connect () override {};
public: 
	void pairAndConnect() {
		this->connect();
	}
};
```

2. Explanation:
So when you create a `BluetoothSource`object and call its `connect()`function. The compiler will look for the `connect()` function of the object data type first and it find that function in the private area, the compiler will show error immediately.

## Exercise 3: Constructor/Destructor Order and Virtual Destructors

1. Predict the output:

```bash
MediaObject constructor
AudioTrack constructor
LosslessAudioTrack constructor
FLACFile constructor
MediaObject destructor
AudioTrack destructor
LosslessAudioTrack destructor
FLACFile destructor
```

2. Analyze the Rule:
- Because the `Derived` class need its `Base` class to be created so the `Base` class always need to be created first. So the constructor call order should be 
	`MediaObject->AudioTrack->LosslessAudioTrack->FLACFile`.
- And `Derived` class is pointing to the `Base` class so if the `Base` class is deleted first the `Derived` class will free the freed memory -> CRASH. Therefore, the order of **destructor** should be 
	`FLACFile->LosslessAudioTrack->AudioTrack->MediaObject`

3. Virtual Destructor:
- If you do not declare `virtual` for `Base` class **destructor**, the compiler will use `Static Binding`. It find that the function is going to delete have the `Base` class data type, so it only call `~Base()` even the variable is assigned to `Derived` object. It will make `Memory leak` and `Resource leak` because `~Derived()` was never called.
- But if `~Base()` declare as `virtual`, the compiler will know that it must use `Dynamic Binding` using V-table. It check the object and find that it actually assigned to a `Derived` object, and it will follow the call order of **destructor** (`~Derived()->~Base()`).

## Exercise 4: The "Object Slicing" Problem

1. Analysis:
When you create `std::vector<MediaItem>` the compiler will think that this container will only store exact `MediaItem` object. So when you call `push_back(s)`, vector will call copy constructor of `MediaItem` and it do not know what is variable `artist` so the `artist`is completely **sliced off**. Also when you call `play()` function it will call `MediaItem` not `Song`.

2. Fix the Bug:

```cpp
class MediaItem {
public:
    virtual void play() const { /* ... play generic ... */ }
};
class Song : public MediaItem {
public:
    std::string artist;
    void play() const override { /* ... play song with lyrics ... */ }
};

int main() {

    std::vector<MediaItem*> playlist; 
    Song s;
    s.artist = "Queen";
    playlist.push_back(s);
    playlist[0].play();
    return 0;
}
```

3. Rewrite the Code:

```cpp
class MediaItem {
public:
  virtual void play() const { /* ... play generic ... */ }
};
class Song : public MediaItem {
public:
  std::string artist;
  void play() const override { /* ... play song with lyrics ... */ }
};
int main() {
  std::vector<std::unique_ptr<MediaItem>> playlist;
  Song s;
  s.artist = "Queen";
  playlist.push_back(std::make_unique<Song>(s));
  playlist[0]->play();
  return 0;
}
```