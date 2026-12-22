# C++ Patient Management Prototypes

Two standalone console applications developed in BME506 at Toronto Metropolitan University (Fall 2026). They demonstrate structured data, persistence and object-oriented design in a biomedical context.

| Project | Implementation |
| --- | --- |
| [Transplant registry](transplant-registry/) | Patient structs, enumerations, record validation, text-file load/save, formatted console display |
| [Patient queue](patient-queue/) | Patient and registry classes, STL deque, dynamic allocation, examination workflow and input validation |

## Build and run

Use a C++17 compiler (examples use GCC).

```sh
cd transplant-registry
g++ -std=c++17 -Wall -Wextra Lab4.cpp -o registry
./registry example-patients.txt
```

```sh
cd patient-queue
g++ -std=c++17 -Wall -Wextra Lab5Main.cpp Patient.cpp OTPRegister.cpp -o patient-queue
./patient-queue
```

The registry saves records to `transplantPatients.txt` in its working directory. The example records are fictional. The queue is an in-memory exercise that removes or requeues patients according to an assignment-defined rule. That rule is not clinical guidance.

## Scope

These are educational demonstrations, not clinical systems. They lack production-grade security, privacy, clinical validation, audit trails and persistent storage for the queue. Never use real health records or actual health card numbers. Built successfully using GCC; original course code is preserved except for portfolio documentation and the fictional example dataset.
