# TreeLab — BST Visualizer

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue) ![Qt](https://img.shields.io/badge/GUI-Qt%20Widgets-41CD52) ![CMake](https://img.shields.io/badge/Build-CMake-064F8C) ![Status](https://img.shields.io/badge/Status-In%20Development-orange)

TreeLab is an interactive Binary Search Tree (BST) visualizer built with C++ and Qt Widgets. It is an educational project designed to make tree operations and traversal algorithms easier to understand through visual feedback and step-by-step animations.

## Preview

![TreeLab interface showing the maximum-value search path](treelab-preview.png)

*An earlier development screenshot showing tree statistics and maximum-value search highlighting.*

## Features

- Insert, search, delete and clear nodes.
- Find minimum and maximum values with highlighted search paths.
- Animated inorder, preorder, postorder and level-order traversals.
- Live statistics: total nodes, leaf nodes, height and balance status.
- Automatic node positioning and a pastel-themed graphical interface.
- Custom array-based queue for breadth-first traversal, without `std::queue`.

## Algorithms and Complexity

| Operation | Approach | Time complexity |
| --- | --- | --- |
| Insert / Search / Delete | BST ordering | O(h) |
| Find Min / Max | Follow left / right children | O(h) |
| Inorder / Preorder / Postorder | Recursive DFS | O(n) |
| Level Order | BFS with a custom queue | O(n) |
| Count nodes / leaves / height | Recursion | O(n) |
| Balance check | Recursive height comparison | O(n²) worst case |

Here, `n` is the number of nodes and `h` is the tree height. Height is measured in levels (an empty tree has height 0). The BST is not self-balancing; its height depends on insertion order. Complexity refers to the tree algorithms, not GUI rendering.

## Project Structure

```text
TreeLab-BST-Visualizer/
├── BST.h              # Binary search tree operations
├── Node.h             # Tree node structure
├── Queue.h            # Custom queue for BFS
├── main.cpp           # Application entry point
├── mainwindow.h       # Main window declarations
├── mainwindow.cpp     # GUI logic and animations
├── mainwindow.ui      # Qt Designer interface
├── CMakeLists.txt     # Build configuration
├── treelab-preview.png
└── README.md
```

## Getting Started

### Requirements

- Qt Creator with a compatible Qt Widgets desktop kit
- C++ compiler (such as MinGW or MSVC)
- CMake
- Git (optional, for cloning)

### Build and Run

1. Clone the repository:

   ```bash
   git clone https://github.com/Reyhankhakpour/TreeLab-BST-Visualizer.git
   ```

2. Open `CMakeLists.txt` in Qt Creator.
3. Select a compatible desktop kit and configure the project.
4. Build and run the application using the Run button.

## Example

Insert the values `50, 30, 70, 20, 40, 60, 80`.

```text
        50
       /  \
     30    70
    /  \  /  \
   20  40 60  80
```

| Traversal | Output |
| --- | --- |
| Inorder | 20 30 40 50 60 70 80 |
| Preorder | 50 30 20 40 70 60 80 |
| Postorder | 20 40 30 60 80 70 50 |
| Level Order | 50 30 70 20 40 60 80 |

## Roadmap

- [ ] Reverse level-order traversal
- [ ] Random tree generation
- [ ] Rebuild a balanced BST
- [ ] Zoom controls
- [ ] Save and load trees

## About the Project

I developed TreeLab as a computer engineering student to practice data structures, recursion, pointers, dynamic memory management, object-oriented programming and GUI development in C++.

The project is under active development as I continue learning and implementing new algorithms.

**Developer:** [Reyhankhakpour](https://github.com/Reyhankhakpour)
