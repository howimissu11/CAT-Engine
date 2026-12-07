CC = gcc
CFLAGS = -Wall -Wextra -O2 -I.

# ===== Sources =====
MAIN = main.c

TRANSFORM_SRCS = Transform/laplace_transform.c \
                 Transform/fourier_transform.c \
                 Transform/transform_ui.c

MATRIX_SRCS    = Matrix/matrix.c \
                 Matrix/matrix_ui.c

ASCII_SRCS = ascii_ui.c
CAT_SRCS   = cat.c

SRCS = $(MAIN) $(TRANSFORM_SRCS) $(MATRIX_SRCS) $(ASCII_SRCS) $(CAT_SRCS)

# ===== Objects =====
OBJS = $(SRCS:.c=.o)

# ===== Output Program =====
TARGET = calculator

# ===== Build Rules =====
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -lm -o $(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
