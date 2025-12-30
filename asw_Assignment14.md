
## Exercise 1: Using dynamic_cast to Access Derived Class-Specific Functionality

1. Class Design:
```cpp
class AudioSource {
public:
    virtual ~AudioSource() {}
    virtual std::string getSourceType() const = 0;
};
// 2. Derived Classes
class LocalFileSource : public AudioSource {
public:
    std::string getSourceType() const override {
        return "Local File";
    }
};
class InternetRadioSource : public AudioSource {
public:
    std::string getSourceType() const override {
        return "Internet Radio";
    }
    void displayMetadata() {
	    //...
    }
};
```

2. Using dynamic_cast:
```cpp
std::vector<AudioSource*> playlist;
playlist.push_back(new LocalFileSource());
playlist.push_back(new InternetRadioSource());
playlist.push_back(new LocalFileSource());
playlist.push_back(new InternetRadioSource());

for (AudioSource* source : playlist) {

    std::cout << "Checking source: " << source->getSourceType() << "...\n";
	InternetRadioSource* radio = dynamic_cast<InternetRadioSource*>(source);

    if (radio) {
		radio->displayMetadata();
    } 
}
```

3. Analysis:
- If you do not have any `virtual` method in the `Base` class, the compiler see the class like a **Plain Old Data** (POD) is a static data structure.
- if you do have at least 1 `virtual` method, the compiler will put a hidden `vptr` on your object. That `vptr` point to a table called `vtable`. In `vtable`, it store what the actual data type of that object holds. So when you call `dynamic_cast` compiler will use `vptr` to track down what is the data type of that object in the `vtable`. If it's the right datatype it will return its address, and `nullptr` if not.