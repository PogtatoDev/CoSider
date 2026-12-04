# !! makefile shamelessly stolen from https://github.com/TheNetAdmin/Makefile-Templates/ !!
#
# tool macros
CC             := clang
CFLAGS         := --shared -lSDL2_image -lSDL2 -Iinclude -fPIC -g -O0
DBGFLAGS       := -g -O0
COBJFLAGS      := $(CFLAGS) -c

BIN_PATH       := bin
OBJ_PATH       := obj
SRC_PATH       := src
DBG_PATH       := debug

TARGET_NAME    := libCoSider.so
TARGET         := $(BIN_PATH)/$(TARGET_NAME)
TARGET_DEBUG   := $(DBG_PATH)/$(TARGET_NAME)

# src files &   obj files
SRC            := $(foreach x, $(SRC_PATH), $(wildcard $(addprefix $(x)/*,.c*)))
OBJ            := $(addprefix $(OBJ_PATH)/, $(addsuffix .o, $(notdir $(basename $(SRC)))))
OBJ_DEBUG      := $(addprefix $(DBG_PATH)/, $(addsuffix .o, $(notdir $(basename $(SRC)))))

GAME_SRC_NAME  := game.c
GAME_TARGET    := main.out

# clean files list
DISTCLEAN_LIST := $(OBJ) \
                  $(OBJ_DEBUG)
CLEAN_LIST     := $(TARGET) \
		          $(TARGET_DEBUG) \
		          $(DISTCLEAN_LIST) \


# default rule
default: makedir all

# non-phony targets
$(TARGET): $(OBJ)
	$(CC) -o $@ $(OBJ) $(CFLAGS)

$(OBJ_PATH)/%.o: $(SRC_PATH)/%.c*
	$(CC) $(COBJFLAGS) -o $@ $<

$(DBG_PATH)/%.o: $(SRC_PATH)/%.c*
	$(CC) $(COBJFLAGS) $(DBGFLAGS) -o $@ $<

$(TARGET_DEBUG): $(OBJ_DEBUG)
	$(CC) $(CFLAGS) $(DBGFLAGS) $(OBJ_DEBUG) -o $@

# phony rules
.PHONY: makedir
makedir:
	@mkdir -p $(BIN_PATH) $(OBJ_PATH) $(DBG_PATH)

.PHONY: all
all: $(TARGET)

.PHONY: debug
debug: $(TARGET_DEBUG)

.PHONY: clean
clean:
	@echo CLEAN $(CLEAN_LIST)
	@rm -f $(CLEAN_LIST)

.PHONY: distclean
distclean:
	@echo CLEAN $(CLEAN_LIST)
	@rm -f $(DISTCLEAN_LIST)

.PHONY: game
game: $(GAME_TARGET)

$(GAME_TARGET): $(GAME_SRC_NAME) $(TARGET)
	$(CC) -Iinclude -o $@ $(GAME_SRC_NAME) -L$(BIN_PATH) -lCoSider \
	    -Wl,-rpath,'$$ORIGIN/bin'


.PHONY: game_debug
game_debug: $(GAME_TARGET)

$(GAME_TARGET): $(GAME_SRC_NAME) $(TARGET)
	$(CC) -Iinclude -o $@ $(GAME_SRC_NAME) -L$(BIN_PATH) -lCoSider \
	    -Wl,-rpath,'$$ORIGIN/bin'
