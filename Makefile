.PHONY: all clean task1 task1_2 task2_1 task2_2 task2_3

all: task1 task1_2 task2_1 task2_2 task2_3

task1:
	$(MAKE) -C ws1 src/task1

task1_2:
	$(MAKE) -C ws1 src/task1_2

task2_1:
	$(MAKE) -C ws1 src/task2_1

task2_2:
	$(MAKE) -C ws1 src/task2_2

task2_3:
	$(MAKE) -C ws1 src/task2_3

clean:
	$(MAKE) -C ws1 clean
