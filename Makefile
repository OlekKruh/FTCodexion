#***************************************************************#
#						Codexion Makefile						#
#***************************************************************#

# --- Compiler Setings ---
NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
RM = rm -f

# --- Directories ---
SRC_DIR = coders
OBJ_DIR = obj
INC_DIR = inc

# --- Source & Objects ---
SRC_FILES = main.c \
			utils_time.c \
			safe_functions01.c \
			simulator.c \
			parser.c \
			safe_functions00.c \
			utilse_dongle.c \
			get_set.c \
			cleaner.c \
			routine_monitor.c \
			utils_synchro.c \
			routine_coder.c \
			init.c \
			utils_general.c \
			utilse_queue.c

SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS = $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
DEPS = $(OBJS:.o=.d)

# --- Colors For Output ---
GRN = \033[0;32m
RED = \033[0;31m
YEL = \033[0;33m
RST = \033[0m

#---------------------------------------------------#
#						RULES						#
#---------------------------------------------------#

all: $(NAME)

$(NAME): $(OBJS)
	@$(CC) $(CFLAGS) $(OBJS) -o $(NAME)
	@echo "$(GRN) [✔] $(NAME) successfuly compiled! $(RST)"

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@echo "$(YEL) [🪄] Compiling $<... $(RST)"
	@$(CC) $(CFLAGS) -MMD -MP -I$(INC_DIR) -c $< -o $@

-include $(DEPS)

clean: 
	@$(RM) -r $(OBJ_DIR)
	@echo "$(RED) [🧹] Cleaned object files. $(RST)"

fclean: clean
	@$(RM) $(NAME)
	@echo "$(RED) [🗑️] Cleaned executable ($(NAME)) $(RST)"

re: fclean all

.PHONY: all clean fclean re
