# My 42 projects

[![build](https://github.com/melselin/42-projects/actions/workflows/build.yml/badge.svg)](https://github.com/melselin/42-projects/actions/workflows/build.yml)

The code I wrote for the Common Core of [42 Luxembourg](https://42luxembourg.lu), from November 2024 to September 2026, sorted by topic. I am Melisa Selin Welfringer, `mwelfrin` at 42.

If you would rather read about the projects than read the code, [this page explains them one by one](https://melselin.github.io/42.html) ([en français](https://melselin.github.io/42-fr.html)), and you can try some of them in the browser.

## What is where

| Folder | Project | What it is | Done | Start reading at |
| --- | --- | --- | --- | --- |
| **[`web/`](web)** | [webserv](web/webserv) ★ | A web server in C++98, built on epoll. Team of three, I wrote the network layer | Sep 2026 | [`srcs/network/HttpServer.cpp`](web/webserv/srcs/network/HttpServer.cpp) |
| | [inception](web/inception) ★ | NGINX, WordPress and MariaDB in containers built from bare Debian | Jun 2026 | [`srcs/docker-compose.yml`](web/inception/srcs/docker-compose.yml) |
| **[`games/`](games)** | [cub3d](games/cub3d) ★ | A 3D maze drawn with ray casting. Team of two, I wrote the 3D view, the movement and the bonus | Sep 2025 | [`src/raycast/raycast_dda.c`](games/cub3d/src/raycast/raycast_dda.c) |
| | [so_long](games/so_long) ★ | A small 2D tile game with enemies | Mar 2025 | [`src/map_check.c`](games/so_long/src/map_check.c) |
| **[`unix/`](unix)** | [minishell](unix/minishell) | A small bash. Team of two, my parts include the built-in commands, the redirections and the signals | Jun 2025 | [`src/util/ft_util_redirect2.c`](unix/minishell/src/util/ft_util_redirect2.c) |
| | [philosophers](unix/philosophers) | Threads that share forks, and nobody may starve | May 2025 | [`routine.c`](unix/philosophers/routine.c) |
| | [minitalk](unix/minitalk) ★ | Two programs that send text with only two signals | Feb 2025 | [`client.c`](unix/minitalk/client.c) |
| **[`cpp/`](cpp)** | [modules 00 to 09](#c-modules) | Ten sets of exercises in object-oriented C++98 | Jul 2025 to Sep 2026 | [`cpp09/ex02/PmergeMe.cpp`](cpp/cpp09/ex02/PmergeMe.cpp) |
| **[`c/`](c)** | [push_swap](c/push_swap) | Sorts numbers with two stacks and as few moves as possible | Mar 2025 | [`srcs/sort_big.c`](c/push_swap/srcs/sort_big.c) |
| | [get_next_line](c/get_next_line) ★ | Returns a file one line at a time | Dec 2024 | [`get_next_line_bonus.c`](c/get_next_line/get_next_line_bonus.c) |
| | [ft_printf](c/ft_printf) | My own printf | Dec 2024 | [`ft_printf.c`](c/ft_printf/ft_printf.c) |
| | [libft](c/libft) | The basic functions of C, rewritten. Most of the other C projects use it | Nov 2024 | [`ft_split.c`](c/libft/ft_split.c) |

★ validated with bonus. Projects without a team size are my own work.

## Running them

Everything here is written for Linux. You need `make` and a C and C++ compiler. minishell also needs `libreadline-dev`, and the two games need `libx11-dev` and `libxext-dev`. Run each block from the top of the repository.

**push_swap** prints the moves that sort the numbers.

```sh
make -C c/push_swap && ./c/push_swap/push_swap 4 67 3 87 23 1
```

**philosophers** takes the number of philosophers, then how long they can go without food, eat and sleep, in milliseconds. The last number is optional: stop when everyone has eaten that often.

```sh
make -C unix/philosophers && ./unix/philosophers/philo 5 800 200 200 7
```

**minitalk** needs two terminals. The server prints its PID, and the client sends text to it.

```sh
make -C unix/minitalk && ./unix/minitalk/server
./unix/minitalk/client <PID> "hello"
```

**minishell** opens a prompt. Try `echo $HOME | cat`, or `nya`.

```sh
make -C unix/minishell && ./unix/minishell/minishell
```

**cub3d** and **so_long** open a window. The library they draw with, MiniLibX, comes with cub3d, so so_long needs a copy of it.

```sh
cd games/cub3d && make && ./cub3D map/valid.cub
```

```sh
cp -r games/cub3d/mlx games/so_long/mlx
cd games/so_long && make && ./so_long maps/1.ber
```

**webserv** serves a small site on http://localhost:8080. Its [README](web/webserv/README.md) lists what it can do.

```sh
cd web/webserv && make && ./webserv config/default.config
```

**inception** needs Docker and a `.env` file with your own passwords. [DEV_DOC.md](web/inception/DEV_DOC.md) explains the setup.

**libft**, **ft_printf** and **get_next_line** are libraries and have no program of their own.

## C++ modules

Every exercise has its own folder and Makefile, for example `make -C cpp/cpp09/ex01 && ./cpp/cpp09/ex01/RPN "8 9 * 9 -"`.

| Module | About | Exercises |
| --- | --- | --- |
| [`cpp00`](cpp/cpp00) | Classes | Megaphone, phone book, bank account |
| [`cpp01`](cpp/cpp01) | Memory, references | Zombies, weapons, text replacer, Harl |
| [`cpp02`](cpp/cpp02) | Operators | A fixed-point number type |
| [`cpp03`](cpp/cpp03) | Inheritance | ClapTrap and its family |
| [`cpp04`](cpp/cpp04) | Polymorphism | Animals with brains |
| [`cpp05`](cpp/cpp05) | Exceptions | Bureaucrats, forms, an intern |
| [`cpp06`](cpp/cpp06) | Casts | Converter, serializer, type identification |
| [`cpp07`](cpp/cpp07) | Templates | `swap`/`min`/`max`, `iter`, `Array` |
| [`cpp08`](cpp/cpp08) | Containers, iterators | `easyfind`, `Span`, `MutantStack` |
| [`cpp09`](cpp/cpp09) | Choosing a container | Bitcoin prices, RPN calculator, merge-insertion sort |

## Not in this repository

- **ft_transcendence** is a team project of five called debait. [Watch it on my portfolio](https://melselin.github.io/#debait).
- **Born2beroot**, **NetPractice** and **ft_resume** are a virtual machine, a set of network puzzles and a CV, so there is no code to show.

## If you are a 42 student

Read it, compare it, ask me about it. Please don't hand it in: you will have to explain every line, and the way there is the part that teaches you something.
