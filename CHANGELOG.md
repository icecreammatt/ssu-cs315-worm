# Changelog

## [2026-06-13] - Bug Fixes
### Fixed: Mid-gameplay crash when eating munchies near/inside snake tail
- **Discovery**: Users reported a segmentation fault occurring during gameplay, specifically triggered by consuming "munchie" items that were positioned within the worm's body or tail as it grew longer.

- **Cause**: A data collision occurred in the `screen[row][col]` array which served two distinct purposes:
    1. Storing indices for a `freePool` (valid values $0$ to $\approx 2000$).
    2. Storing munchie values ($1$ to $9$).
    Because these value ranges overlapped, the game logic would occasionally interpret a small munchie value as a pool index. When moving into such a cell, `makeWormCell` would attempt to manipulate an incorrect entry in the `freePool`, leading to memory corruption or out-of-bounds access (segmentation fault).

- **Solution**:
    1. **Value Offsetting**: Munchies are now assigned values with an offset of $2000$ (range $2001$-$2009$). This separates them from the pool index range ($< 2000$).
    2. **Collision Logic Update**: Modified `makeWormCell` to check if a cell's value is within the valid pool range before attempting to update or remove it from the free pool.
    3. **Size Correction**: Updated `getMunchieSize()` to correctly subtract the $2000$ offset, ensuring that game scoring and length logic remain unaffected by the underlying data change.