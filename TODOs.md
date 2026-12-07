# TODOs

- Search for `FIXME`s :^)

- Abstract Keyboard and Mouse away into PS2 controller device superclasses (see `src/kernel/devices/PS2Device.h`)

- Implement the EFER.NXE flag in Virtual Memory:

```
The page-table entries carry the permission bits. In Intel's manual, protection information is held in the read/write flag (bit 1) and the user/supervisor flag (bit 2), and the processor checks those flags in all paging structures on the path. PAE also adds an execute-disable bit (bit 63), which blocks instruction fetches when EFER.NXE is enabled.
```

- Until data structures are able to dynamically allocate and correctly handle ownership, everything is currently statically allocated (e.g. uses hardcoded values).  Implement the correct usages of ctors/dtors with copy/move ctors/assignments.

- The OS currently uses a flat memory model.  It could stand to benefit from having segments (code, data, etc) coordinate with the Virtual Memory system.
