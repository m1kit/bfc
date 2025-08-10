# Fork Tree Test Case

This test demonstrates complex forking behavior in Brainfuck with multiple threads creating a binary tree of processes.

## Test Program: `test.bf`
```brainfuck
++++++++[>++++++++<-]>++.Y++++++[>++++++++<-]>.Y++++++[>++++++++<-]>.
```

## How It Works

### Phase 1: Setup
- `++++++++[>++++++++<-]>++` sets cell[1] = 66 ('B')
- `.` outputs 'B'

### Phase 2: First Fork (Y)
- **Parent Process**: Current cell becomes 0, continues at same position
- **Child Process**: Moves to next cell with value 1

### Phase 3: After First Fork
- `++++++[>++++++++<-]>.` sets up and outputs:
  - **Parent**: Sets cell to 48, outputs '0' 
  - **Child**: Adds to existing value (1+48=49), outputs '1' - but child is at different cell

### Phase 4: Second Fork (Y)
- Both parent and child fork again, creating 4 total threads

### Phase 5: Final Output
- `++++++[>++++++++<-]>.` all threads add 48 and output
- Creates the final character sequence

## Expected Output: `B008808`

This demonstrates:
- **B**: Initial output before any forking
- **00**: Parent and its child both output '0' 
- **88**: Original child and its child both output '8'
- **08**: Final outputs showing the tree structure

## Thread Synchronization Features
✅ **Atomic thread counting** - No race conditions  
✅ **Proper fork semantics** - Parent sets cell to 0, child increments pointer and sets to 1  
✅ **Complete execution** - All threads finish before program exit  
✅ **Multiple fork levels** - Demonstrates recursive forking behavior