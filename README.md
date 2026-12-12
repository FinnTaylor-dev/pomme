# Pomme 🍎

> A minimal C program for managing your pomodoro sessions in the terminal.

## Build and run

```sh
make - builds the project
./pomme 
make run # build and run the timer.
make clean # removes the build files.
```
## Options
```sh
-w MINUTES   Set the work-session duration
-b MINUTES   Set the break duration
-r COUNT     Set the number of work sessions
```
For example to run four 25 minute work sessions with 5 minute breaks:
```sh
./pomme -w 25 -b 5 -r 4
```
If an option is ommitted, Pomme will use the corresponding default value defined in `pomodoro.h`.

## Keybinds

`q` - quits the timer.
`n` - skip the current work or break session.
`p` - pauses the timer.

## Notifications 
Pomme uses terminal-notifier to show desktop notifications. 
Install it for notifications. 

## 📄 License

This project is licensed under the MIT License. See [LICENSE](/license.txt) for details.

---
Made with ❤️ by [Finn Taylor](https://github.com/FinnTaylor-dev)
