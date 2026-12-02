# Haiku To-Do List

A minimal native Haiku GUI application written against the Haiku/BeAPI
(Interface Kit + Application Kit), for the "install & test a less common OS"
assignment.

## Build (run on Haiku itself)

```
make
```

## Run

```
./TodoApp
```

(or double-click the `TodoApp` binary in Tracker)

## What it does

- Type a task into the text field and click **Add** (or press Enter).
- The task appears in the list below; the status line shows the pending count.
- Double-click a task in the list to remove it.
- **Tasks are saved automatically** to
  `~/config/settings/Haiku-ToDo/tasks.txt` every time you add/remove a task
  and when you quit, and reloaded the next time the app starts — close and
  reopen it to see your list is still there.

## How to get this onto your Haiku VM

1. Push this folder to a public GitHub repo from your host machine.
2. In Haiku's Terminal: `pkgman install git` (if not already installed).
3. `git clone <your-repo-url>` then `cd` into the folder.
4. `make` to build, `./TodoApp` to run.

See the project report for the full installation and testing walkthrough.
