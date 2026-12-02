# Philosophers

An implementation of the Dining Philosophers problem in C as part of the 42 curriculum.

The project explores concurrent programming, thread synchronization and resource management using POSIX threads and mutexes.

## Features

- Concurrent philosopher execution using POSIX threads
- Mutex-based fork management
- Thread synchronization and shared resource protection
- Philosopher death detection
- Meal tracking and simulation monitoring
- Precise timing and timestamped status messages
- Configurable simulation parameters

## Build

Requires a C compiler, Make and POSIX threads.

```bash
make
```

## Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep [number_of_times_each_philosopher_must_eat]
```

Example:

```bash
./philo 5 800 200 200 5
```

The simulation runs with 5 philosophers, each having 800ms before starvation, 200ms to eat and 200ms to sleep. Each philosopher must eat 5 times.

## Technologies

- C
- POSIX Threads (pthreads)
- Mutexes
- Concurrent programming
- Thread synchronization
