
## Exercise 1: Organizing Code with Namespaces and Name Collisions

1. Organize with `namespace`:
```cpp
namespace Audio {
  struct Manager {
    void printAudio () {
      std::cout << "Audio Manager";
    }
  };
}
namespace UI {
  struct Manager {
    void printUI () {
      std::cout << "UI Manager";
    }
  };
}
namespace DB {
  struct Manager {
    void printDB () {
      std::cout << "DB Manager";
    }
  };
}
```
