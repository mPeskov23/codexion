*This project has been created as part of the 42 curriculum by mpeskov.*

# Codexion

## Description

Codexion is a complex concurrency and multithreading simulation written in C. The project models a shared co-working hub where multiple coders must coordinate access to limited resources—specifically, Quantum Compiler USB dongles. To compile their code, each coder needs exclusive access to two dongles simultaneously. Through alternating phases of compiling, debugging, and refactoring, the simulation challenges the system to prevent resource starvation, avoid deadlocks, and ensure no coder "burns out" from missing their compilation deadline.

This project goes beyond basic multithreading by introducing custom arbitration scheduling (FIFO and Earliest Deadline First - EDF) and enforced hardware cooldowns.

## Instructions

### Compilation

The project includes a `Makefile` that compiles the source files using `cc` with the mandatory flags. To build the project, simply run:

```bash
make

```

This will compile the `codexion` executable.

### Execution

Run the program with the following mandatory arguments:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>

```

### Examples:
```bash
./codexion 5 800 200 150 100 7 65 fifo
```
```bash
./codexion 123 500 65 65 65 11 65 edf
```

* 
**number_of_coders**: The number of coders (and total dongles available).


* 
**time_to_burnout**: Milliseconds a coder can wait before burning out if they haven't started compiling.


* 
**time_to_compile**: Milliseconds spent compiling (requires two dongles).


* 
**time_to_debug**: Milliseconds spent debugging.


* 
**time_to_refactor**: Milliseconds spent refactoring.


* 
**number_of_compiles_required**: Simulation stops if all coders compile this many times.


* 
**dongle_cooldown**: Milliseconds a dongle remains unavailable after being released.


* 
**scheduler**: Arbitration policy for the dongles, must be either `fifo` or `edf`.



## Blocking Cases Handled

* **Deadlock Prevention (Coffman's Conditions):** To prevent circular waiting, the acquisition of dongles is managed strictly through priority queues (FIFO and EDF) rather than naive immediate grabbing. This ensures a safe order of resource allocation.
* **Starvation Prevention:** A pure "greedy" approach often leads to starvation. Here, arbitration policies guarantee fairness. The FIFO queue ensures requests are handled in arrival order, while the EDF (Earliest Deadline First) heap prioritizes coders closest to burnout.


* **Cooldown Handling:** Dongle cooldowns are enforced by tracking the timestamp of a dongle's release. Threads attempting to reacquire a dongle will be safely delayed or re-queued until the `dongle_cooldown` period has fully elapsed.


* **Precise Burnout Detection:** A dedicated monitor thread continuously checks the timestamp of each coder's last compile start against the current time. If the difference exceeds `time_to_burnout`, it triggers a shutdown and guarantees the burnout log prints within the strict 10 ms tolerance.


* **Log Serialization:** Console output is inherently shared. A dedicated mutex (`mutex_print`) acts as a gatekeeper to ensure that state change messages never interleave, guaranteeing a clean and readable timeline.



## Thread Synchronization Mechanisms

* 
**Mutexes (`pthread_mutex_t`):** * Each USB dongle is protected by its own `lock` to ensure only one coder holds it at a given time.


* Shared state variables within the `t_coder` structure (like `time_burnout` and `have_finished`) are protected by `mutex_burnout` and `mutex_finish`. This prevents race conditions where the monitor thread reads a timestamp at the exact moment a coder thread updates it.
* The priority queues (`t_heap` for EDF and `t_queue_manager` for FIFO) are strictly protected by their respective locks so concurrent insertions/removals don't corrupt the data structures.


* **Condition Variables (`pthread_cond_t`):** * Used heavily alongside queue mutexes. Coders that cannot immediately acquire both dongles use `pthread_cond_wait` to sleep efficiently. Once dongles are released or cooldowns expire, `pthread_cond_broadcast` or signal wakes the sleeping threads to re-evaluate the queue state.


* **Monitor-to-Coder Communication:** * A `simulation_active` flag inside the global `t_data` structure is protected by `mutex_sim`. When the monitor detects a burnout or completion of the required compiles, it updates this flag. All coder threads check this flag upon waking up or finishing tasks; if toggled, they gracefully unlock any held resources and exit their routines.

## Resources

* **Video Tutorials:** [Unix Threads in C (YouTube Playlist)](https://www.youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2) - An essential resource for understanding mutexes, condition variables, and multithreading fundamentals in C.
* **Project Tooling:** [Codexion Visualizer](https://codexion-visualizer.sacha-dev.me/) - Useful for graphically tracking thread states, debugging race conditions, and verifying the strict execution order of the schedulers.
* 
**AI Usage:** Artificial Intelligence tools were utilized to reduce repetitive boilerplate generation for Makefile rules, brainstorm approaches to solving Min-Heap tree logic for the EDF scheduler, and assist in structuring the explanations for this README document. All generated logic was peer-reviewed and manually integrated to ensure accurate understanding and norm compliance.
