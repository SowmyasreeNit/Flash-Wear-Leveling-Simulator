# [Flash wear leveling in C](flash/sim.c)

Run `make sim` and then `./sim mixed`. Each row shows erase counts by physical block and the maximum and total counts. Try `hot` and `uniform` to change the access pattern.

The baseline rewrites each logical block in place. The dynamic policy maps 16 logical blocks onto 20 physical blocks, choosing the least-erased free block (lowest index breaks ties), copying the new value, updating the mapping and erasing the previous block. Each write scans the physical array once.

### Reproduced host results

| Workload, 10,000 writes | Peak erases, fixed | Peak erases, dynamic |
| --- | ---: | ---: |
| One address only | 10,000 | 2,000 |
| 80% at address zero, rest rotated | 8,000 | 1,001 |
| Round-robin | 625 | 500 |

Each run checks all logical values, mapping uniqueness and free space after every write. Both policies perform 10,000 total erases. In the hot workload, 15 unchanged blocks stay occupied. Only the active block and four spares share the wear. Static wear leveling could move cold data too, at the cost of extra writes.

This simplified model uses whole-block updates and immediate erases. It omits page programming, power loss, bad blocks and device-specific endurance. These results describe the simulation only.

## Run the tests

Run `make test` with Make and a C11 compiler. Keep assertions enabled. Run `make clean` to remove the executable.
