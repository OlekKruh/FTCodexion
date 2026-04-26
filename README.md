***This project has been created as part of the 42 curriculum by okruhlia.*

# ⚡ CODEXION: Multithreaded Breach Protocol

```text
> VOLGON_INTRA NEURAL INTERFACE v42-WAW.L-03
> INITIALIZING SECURE BOOT: [KERNEL: POSIX/LINUX]... [OK]
> LOADING DAEMON MODULES: [PTHREAD_LIBRARY]... [DONE]
> CHECKING NEURAL LINK INTEGRITY: 99.9% STABILITY
> PROBING LOCAL CLUSTER: 1 NETRUNNER DETECTED
> BYPASSING CIRCLE-03 ICE GATES: [GCC_COMPILER]... AUTHENTICATED.
> LOADING TACTICAL OVERLAY: [PYCHARM_STALKER & GIT_UPLINK]
> ACTIVATING REACTION TUNING: [EDF/FIFO]
> STATUS: ALL COGNITIVE SYSTEMS NOMINAL.
> WELCOME, NETRUNNER. THE CLOCK IS TICKING.
```

* [01] BREACH MISSION BRIEFING
* [02] DEPLOYMENT PROCEDURES
* [03] LOGIC_CORE: PROTOCOL_STABILITY
* [04] SYSTEM_STRUCTURE
* [05] INFORMATION_ASSETS

## [01] BREACH MISSION BRIEFING
**Codexion** is a high-load multithreaded system which allows Netrunners (coders) to attempt a breach of a secured database using limited hardware resources (**Dongles**).

* **Objective:** Synchronize resource access and prevent system shutdown (**Burnout**).
* **Tech Stack:** Pure C, Pthreads, Mutexes, Condition Variables.
* **Complexity:** ICE Level 03.

## [02] DEPLOYMENT PROCEDURES: COMPILATION RITES
To initialize the exploit and prepare the neural breach, execute the following commands in your terminal:

| Routine | Action | System Feedback |
| :--- | :--- | :--- |
| `make` | Compile binary | `Creating codexion...` |
| `make clean` | Clear metadata | `Removing object files...` |
| `make fclean` | Full system wipe | `Removing binary & objects...` |
| `make re` | Hot reboot | `Re-initiating breach protocol...` |

**Interface Usage:** 
`./codexion <coders> <burnout> <compiling> <debugging> <refactoring> [rounds] [burnout_limit] [algo]`

## [03] LOGIC_CORE: PROTOCOL_STABILITY
The system utilizes high-level synchronization primitives and dual-mode scheduling to maintain neural stability:

* **Asymmetric Locking:** To neutralize **Deadlocks**, the protocol forces a non-circular wait. Odd-indexed Netrunners initiate the handshake via the left port, while even-indexed agents start from the right.

* **Advanced Synchronization (Safe Handlers):** All threading operations are managed via an **OPCODE-based interface**. This ensures that every mutex lock, condition wait, or thread creation is monitored for system errors, preventing silent failures.

* **Distributed Requisition Queues & Condition Variables:**
  Each hardware resource (**Dongle**) manages its own independent priority queue. Instead of "busy waiting," Netrunners utilize **Condition Variables** to enter a sleep state, waking up only when signalled by the system that their specific resource is available.

* **Dual-Mode Scheduling Daemon:**
  * **FIFO (First-In-First-Out):** Sequential resource access based on request arrival.
  * **EDF (Earliest Deadline First):** Dynamic priority scaling. The daemon prioritizes agents with the least time remaining before **Burnout** (synaptic overheat).

* **Immunity Protocol:** To prevent race conditions during status updates, agents holding both resources are granted temporary "Immortal" status, shielding them from the monitor's termination signal until the cycle is complete.

## 🏗️ [04] SYSTEM_STRUCTURE: DATA ARCHITECTURE
The exploit components are consolidated within the core directory for rapid neural access:

```bash

├── coders/               # Neural Interface Subsystem
│   ├── cleaner.c         # Memory Deallocation Rites
│   ├── codexion.h        # Main Protocol Definitions
│   ├── get_set.c         # Atomic Data Access
│   ├── init.c            # System Initialization
│   ├── main.c            # Entry Point
│   ├── parser.c          # Argument Parsing Logic
│   ├── routine_coder.c   # Netrunner Life-cycle
│   ├── routine_monitor.c # Burnout Detection Daemon
│   ├── safe_functions*.c # Protected Mutex/Cond Handlers
│   ├── simulator.c       # Core Execution Engine
│   ├── utils_*.c         # Synchronization & Time Tools
│   ├── utilse_dongle.c   # Hardware Resource Logic
│   └── utilse_queue.c    # EDF/FIFO Priority Queue
├── Makefile              # Deployment Script
└── README.md             # Readmy
```

## [05] INFORMATION_ASSETS: DATA HAVENS
The breach was made possible through the extraction of data from the following synchronized networks:

* **Pthread Archives:** Deep-level documentation on POSIX Threads and synchronization primitives (Mutexes, Condition Variables).
* **Code Vaults (YouTube):** Technical breakdowns of multithreading race conditions and deadlock prevention strategies.
* **Open Database:** Comprehensive guides on C-language memory management and atomic operations.
* **AI Collaboration (Gemini):** High-level architectural consulting, structural logic optimization, and data-flow visualization to stabilize the Netrunner's mental model.
* **Sector-42 Knowledge Base:** Peer-to-peer data exchange within the Warsaw cluster.**
