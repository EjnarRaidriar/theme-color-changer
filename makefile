OUT = colors
all:
	cc -o $(OUT) main.c color.c oklch.c -lm

clean:
	rm $(OUT)
