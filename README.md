COE428 Lab 4: State Machine

This lab focused on implementing a configurable finite state machine (FSM) using C. It was completed over a two-week period and involved building a simulation engine that could read commands from standard input, modify state transitions dynamically, and analyze the reachability of states.

Lab Summary

I developed a command-driven FSM program called simState that simulated the behavior of a dynamic state machine. The program allowed inputs such as binary transitions, live configuration changes, garbage state detection, and state deletion. The initial machine configuration was loaded from a custom input file, and various commands were issued during runtime to manipulate and evaluate the FSM.

Key Features

- Printed the current state before any commands were received
- Accepted binary inputs (0 or 1) to update and display the next state
- Handled the change command to modify state transitions dynamically
- Printed the current FSM configuration using the print command
- Identified unreachable states using the garbage identify command
- Deleted either unreachable states or specific states using the delete command
- Ensured all state deletions and changes reflected in subsequent machine behavior
