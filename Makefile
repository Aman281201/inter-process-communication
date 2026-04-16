all: socket fifo msgQ

socket: 
	gcc socketP1.c -o s1
	gcc socketP2.c -o s2
fifo:
	gcc fifoP1.c -o f1
	gcc fifoP2.c -o f2
msgQ:	
	gcc msgqP1.c -o m1
	gcc msgqP2.c -o m2
