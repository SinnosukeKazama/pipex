HDR_DIR		:= hdr
OBJ_DIR		:= obj
SRC_DIR		:= src
ERROR_DIR	:= $(SRC_DIR)/error
INIT_DIR	:= $(SRC_DIR)/init
FREE_DIR	:= $(SRC_DIR)/free
LIBFT_DIR	:= libft
LIBFT		:= $(LIBFT_DIR)/libft.a
CC		:= cc
CFLAGS		:= -Wall -Werror -Wextra -I $(HDR_DIR)
NAME		:= pipex

SRCS		:= $(ERROR_DIR)/error_exit.c\
		   $(ERROR_DIR)/perror_exit.c\
		   $(INIT_DIR)/get_paths_in_env.c\
		   $(INIT_DIR)/init_args.c\
		   $(INIT_DIR)/init_cmd.c\
		   $(INIT_DIR)/init_command_with_slash.c\
		   $(INIT_DIR)/init_file.c\
		   $(INIT_DIR)/init_information.c\
		   $(INIT_DIR)/init_path_and_command.c\
		   $(INIT_DIR)/init_paths.c\
		   $(INIT_DIR)/search_command_in_paths.c\
		   $(FREE_DIR)/free_cmd.c\
		   $(FREE_DIR)/free_dp.c\
		   $(FREE_DIR)/free_information.c\
		   $(SRC_DIR)/main.c
all: $(NAME)
OBJS		:= $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))

$(NAME): $(OBJS) $(LIBFT)
	$(CC) $(OBJS) $(LIBFT) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

$(OBJ_DIR)/%.o:%.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean

fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean
	
re: fclean all

.PHONY: all clean fclean re
