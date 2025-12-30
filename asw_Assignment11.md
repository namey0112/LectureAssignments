# Assignment 11

## **Exercise 1: Memory Management in a Playlist Class (Destructors & The Rule of Three)**

```cpp
class Playlist {
private:
	Song* song_list;
	int capacity;
	
public:
	Playlist (int size) {
		capacity = size;
		song_list = new Song[capacity];
	}
	
	~Playlist() {
		delete[] song_list;
	}
	
	Playlist(const Playlist& other) {
		capacity = other.capacity;
		song_list = new Song[capacity];
		for(int i = 0; i < capacity; ++i)
		song_list[i] = other.song_list[i];
	}
	
	Playlist& operator=(const Playlist& other) {
		if (this == &other) return *this;
		
		delete[] song_list;
		capacity = other.capacity;
		song_list = new Song[capacity];
		for (int i = 0; i < capacity; ++i)
			song_list[i] = other.song_list[i];
			
		return *this;
	}
}
```

## **Exercise 2: Designing a Song Class with const and static Members**

```cpp
class Song {
private:
	const int SongID;
	static int totalSongsCreated;
public:
	Song(int ID) : songID(ID) {
		totalSongsCreated++;
	}
	static int getTotalSongs() {
		return totalSongsCreated;
	}
};
int Song::totalSongsCreated = 0;
```

1. `const` **Data Member:** `const` value must be initialized in the **member initializer list** because the variable in **member initializer list** will be initialized as soon as the object’s memory location created. We have to use this way to `const` data member because `const` variable is read-only so we cannot assign `const` variable`{songID = ID}` in the constructor.
2. `int Song::totalSongsCreated = 0;` This is the way to define and initialize `static` member. `static` variable is not in any `Song` object (don’t exist in `Stack` or `Heap` ). It’s in `DataSegment` , it exist independently.
3. `static` method can only access to `static` variable because identical to `static` variable, it do not belong to any class object so it can not be use like `this.songID` .

**Issue:**

Constructor does not prevent you create 2 objects with the same ID.

- Solution: `Factory Method`
- Idea:
    1. Hide `Song` ’s constructor by using `private` to prevent create `Song` obj by constructor.
    2. Create `static Song* createSong() {...}` method.
    3. In `createSong` method, check the ID if it’s created or not.
        - If the ID do not exist, call `Song` constructor, save `userIDs` in `static vector`.
        - If the ID exist, return `nullptr`.

```cpp
class Song {
private:
  const int songID;
  static vector<int> userIDs;
  static int totalSongsCreated;

  Song(int ID) : songID(ID) {
    totalSongsCreated++;
    userIDs.push_back(ID);
  }
  bool isIdExisted(int ID) {
    for (int existedId : userIDs) {
      if (ID == existedId) return true;
    }
    return false;
  }

public:

  static Song* createSong(int id) {
    if (isIdExisted) return nullptr;
    return new Song(id);
  }

  static int getTotalSongs() {
    return totalSongsCreated;
  }
};

vector<int> Song::userIDs;
int Song::totalSongsCreated = 0;
```

## **Exercise 3: The Dangers of Shallow Copy with Raw Pointers**

1. **Analysis**: Shallow copy can make more than 1 pointer point to the same place. So, when those pointers freed, those freed the same buffer → CRASH
2. Implementing deep copy constructor:

```cpp
class AlbumArt {
private:
	char* image_buffer;
	size_t buffer_size;
public:
	AlbumArt (size_t size) {
		buffer_size = size;
		image_buffer = new char[buffer_size];
	}
	~AlbumArt () {
		delete [] image_buffer;
	}
	// Deep Copy
	AlbumArt (const AlbumArt& other) : buffer_size(other.buffer_size) {
		image_buffer = new char[buffer_size];
		std::copy(other.image_buffer, other.image_buffer+buffer_size, image_buffer);
	}
	AlbumArt& operator=(const AlbumArt& other) {
		if (this == &other) return *this;
		buffer_size = other.buffer_size;
		image_buffer = new char [buffer_size];
		std::copy(other.image_buffer, other.image_buffer+buffer_size, image_buffer);
	}
}
```

3. Challenge (Rule of Five):
To optimize performance, we need to implement `move constructor` and `move assignment constructor`. It's more efficient in this case because move sematic will change the variable hold the current data, not like copying will make another copy of the data (cost more memory and copying).

```cpp
AlbumArt(AlbumArt&& other) : buffer_size(std::exchange(other.buffer_size, 0)), image_buffer(std::exchange(other.image_buffer, nullptr)) {}

AlbumArt& operator=(AlbumArt&& other) {
	if(this == &other) return *this;
	delete[] image_buffer;
	image_buffer = std::exchange(other.image_buffer, nullptr);
	buffer_size =  std::exchange(other.buffer_size, 0);
	return *this;
}
```

## Exercise 4: Constructor Delegation and Member Initializer Lists

1. Design "Master" Constructor:

```cpp
Track(const string& path, const string& t, const int& d) : filePath(path), title(t), duration(d) {
	if (duration < 0) duration = 0;
	if (title.empty()) title = "Unknown Title";
}
```

2. Use Constructor Delegation:

```cpp
Track(const string& path) : Track(path, "", 0) {}
```

3. Use Member Initializer Lists: 
- **Initializing** in the list in more efficient than assigning value in constructor body because when using initializer list mean the object data is born with that value, the data have its value right before it created on memory. 
- But when **assigning** in constructor body, the data is created with `null` value and then assigned with the value, so the compiler have to create it with `null`value first and assign it later.