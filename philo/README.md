# Philosophers

*This project has been created as part of the 42 curriculum by **jderachi***.

## Description

This project aims at implementing a simulation of the famous concurrency problem known as the Dining Philosophers Problem. The objective is to understand threads, processes, mutexes, and synchronization in Unix-like operating systems.

Each philosopher is represented by a thread. Philosophers alternate between thinking, eating, and sleeping while competing for shared resources (forks). Proper synchronization is required to prevent data races and deadlocks.

After an initialization phase, the simulation runs using POSIX threads and mutexes to manage shared resources and ensure safe concurrent execution.

Our project fulfills the mandatory part requirements.

## Instructions

### Compilation Rules

```bash
make                # Build the project
make re             # Rebuild from scratch
make fclean         # Clean all generated files
```

### Usage

```bash
./philo number_of_philosophers time_to_die time_to_eat time_to_sleep optional:number_of_times_each_philosopher_must_eat
```

Example:

```bash
./philo 5 800 200 200
```

## Resources

* POSIX Threads Programming
  https://en.wikipedia.org/wiki/POSIX_Threads

* Dining Philosophers Problem
  https://en.wikipedia.org/wiki/Dining_philosophers_problem

* Unix Processes & Threads
  https://man7.org/linux/man-pages/man7/pthreads.7.html
