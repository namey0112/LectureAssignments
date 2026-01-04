
## Exercise 1: Organizing Code with Namespaces and Name Collisions

1. Organize with `namespace`:
```cpp
// Audio.h
namespace Audio {
  struct Manager {
    void printAudio () {
      std::cout << "Audio Manager";
    }
  };
}
// UI.h
namespace UI {
  struct Manager {
    void printUI () {
      std::cout << "UI Manager";
    }
  };
}
// DB.h
namespace DB {
  struct Manager {
    void printDB () {
      std::cout << "DB Manager";
    }
  };
}
```

2. Use Fully Qualified Names:
```cpp
Audio::Manager audioManager;
UI::Manager uiManager;
DB::Manager dbManager;

audioManager.printAudio();
uiManager.printUI();
dbManager.printDB();
```

3. Use `using`:
```cpp
using DB::Manager

Manager dbManager;
dbManager.printDB();
```

## Exercise 2: Building a Generic Playlist Class with a Class Template

```cpp
template <typename T>

class Playlist {

  std::vector<T> items;

  int currentIndex = 0;

public:

  void addItem(const T& item) {

    items.push_back(item);

    std::cout << "Item added." << std::endl;

  }

  

  void removeCurrent() {

    if (items.empty()) return;

  

    items.erase(items.begin() + currentIndex);

  }

  

  T& getCurrentItem () {

    if (items.empty())

      throw std::out_of_range("Nothing in Playlist");

  

    return items[currentIndex];

  }

  

  bool hasNext () {

    return !items.empty() && !(currentIndex >= items.size());

  }

  

  void next() {

    currentIndex++;

    if(!hasNext()) currentIndex = 0;

  }

};

  

struct Song

{

  int index;

  

  friend std::ostream& operator<<(std::ostream& os, const Song& s) {

    return os << "Song: " << s.index << std::endl;

  }

};

  

struct PodcastEspisode

{

  int ep;

  

  friend std::ostream& operator<<(std::ostream& os, const PodcastEspisode& p) {

    return os << "Podcast espisode: " << p.ep << std::endl;

  }

};

  

int main () {

  Playlist<Song> musicPlaylist;

  Playlist<PodcastEspisode> podcastPlaylist;

  std::cout << "Adding Songs..." << std::endl;

  musicPlaylist.addItem({1});

  musicPlaylist.addItem({2});

  musicPlaylist.addItem({3});

  std::cout << "Current Song: " << musicPlaylist.getCurrentItem() << std::endl;

  

  std::cout << "Adding Podcasts..." << std::endl;

  podcastPlaylist.addItem({1});

  podcastPlaylist.addItem({2});

  podcastPlaylist.addItem({3});

  

  std::cout << "Current Podcast: " << podcastPlaylist.getCurrentItem() << std::endl;

  

  int choice;

  do {

    std::cout << "===== Choose 1 - 4 =====" << std::endl;

    std::cout << "1. Show current song: " << std:: endl;

    std::cout << "2. Show current podcast: " << std:: endl;

    std::cout << "3. Next song" << std::endl;

    std::cout << "4. Next podcast" << std::endl;

    std::cout << "0. Exit" << std::endl;

    std::cout << "========================" << std::endl;

    std::cin >> choice;

  

    switch (choice)

    {

    case 1:

      std::cout << "Current Song: " << musicPlaylist.getCurrentItem() << std::endl;

      break;

  

    case 2:

      std::cout << "Current Podcast: " << podcastPlaylist.getCurrentItem() << std::endl;

      break;

  

    case 3:

      musicPlaylist.next();

      std::cout << "Song next..." << std::endl;

      break;

  

    case 4:

      podcastPlaylist.next();

      std::cout << "Podcast next..." << std::endl;

      break;

    default:

      break;

    }

  } while(choice!=0);

  std::cout << "========================" << std::endl;

  return 0;

}
```

- Question:
`Template` basically is not real code, it's like a **blueprint**. When you write `Playlist<Song>`, the compiler build the code for Song objects base on that **blueprint**. Therefore if we declare `Playlist<Song>` in `.h` or `.hpp` file but put the template code implementation in the `.cpp` file, the linker will not know where the implementation code is.

## Exercise 3: Writing a Generic Search Function with a Function Template

```cpp
struct Song { int id; };

struct Albumn { long long id; };

struct Artist { std::string id; };

template<typename Container, typename IDType>

typename Container::iterator findIDByID(Container& container, const IDType& id) {

  for (auto it = container.begin(); it != container.end(); ++it) {

    if (it->id == id) return it;

  }

  return container.end();

}

  

int main () {

  std::vector<Song> songLs = {

    {1}, {2}, {3}

  };

  std::vector<Albumn> albumnLs = {

    {4}, {5}, {6}

  };

  std::vector<Artist> artistLs = {

    {"a"}, {"b"}, {"c"}

  };

  

  auto findID = "b";

  auto findResult = findIDByID(artistLs, findID);

  

  if (findResult != artistLs.end()) {

    std::cout << "Found artist with id: " << findID << std::endl;

  }

  else {

    std::cout << "Can not found artist with id: " << findID << std::endl;

  }

  return 0;

}
```

- **Advance challenge**:

with `concept` `(c++20)`:
```cpp
template <typename T>

concept HasID = requires(T t) { t.id; };

template<typename Container, typename IDType>

requires HasID<typename Container::value_type>

typename Container::iterator findIDByID(Container& container, const IDType& id) {

  for (auto it = container.begin(); it != container.end(); ++it) {

    if (it->id == id) return it;

  }

  return container.end();

}
```

## Exercise 4: Template Specialization for Data Serialization

1. Base Template:
```cpp
template<typename T>

void serialize(std::ostream& stream, const T& data) {

  const char* byteData = reinterpret_cast<const char*> (&data);

  std::streamsize size = sizeof(T);

  

  stream.write(byteData, size);

}

template <typename T>

void deserialize(std::istream& stream, T& data) {
    stream.read(reinterpret_cast<char*>(&data), sizeof(T));
}
  

int main () {

  std::stringstream buffer;

  int myData = 999;

  serialize(buffer, myData);

  std::cout << "My data: " << myData << "\nAfter serialized: " << buffer.str();
  
  int deserializeData;

  deserialize(buffer, deserializeData);

  std::cout << "My data: " << buffer.str() << "\nAfter deserialized: " << deserializeData;
  return 0;

}
```

2. Template Specialization:
```cpp
template<>

void serialize<std::string>(std::ostream& stream, const std::string& data) {

  size_t len = data.size();

  stream.write(reinterpret_cast<char*> (&len), sizeof(len));

  stream.write(data.data(), len);

}
```

3.  Specialization for `Song`:
```cpp
template<>

void serialize<Song>(std::ostream& stream, const Song& data) {

  serialize<int>(stream, data.id);

  serialize<std::string>(stream, data.title);

}
```

4. Verification:
```cpp
int main () {

  std::stringstream buffer;

  int myData = 999;

  serialize(buffer, myData);

  std::cout << "My data: " << myData << "\nAfter serialized: " << buffer.str() << std::endl;

  Song mySong { 101, "Hello World" };

  serialize(buffer, mySong);

  return 0;

}
```

When call serialize with `int` datatype, the compiler will look for `serialize<int>`, if it doesn't find it, it will use the Base Template.