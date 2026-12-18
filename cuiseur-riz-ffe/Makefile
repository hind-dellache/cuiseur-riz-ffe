# Road Runner - Cuiseur a riz intelligent FFE
# SI.4.3 : construction du logiciel
# SI.4.4 : execution des tests unitaires

CC       = gcc
CFLAGS   = -Wall -Wextra -std=c11
LDFLAGS  = -lm

# Sources de l'application (HAL simulee pour les tests sur PC)
APP_SRC = \
	src/main.c \
	src/cycle/cycle.c \
	src/hal/hal_sim.c \
	src/modes_cuisson/modes.c \
	src/regulation_temperature/temperature.c \
	src/securite/securite.c \
	src/interface_utilisateur/signal_sonore.c \
	src/minuterie/minuterie.c

# Sources necessaires aux tests unitaires (sans main.c)
TEST_SRC = tests/tests_unitaires/test_unitaires.c
TEST_LIB = \
	src/cycle/cycle.c \
	src/hal/hal_sim.c \
	src/modes_cuisson/modes.c \
	src/regulation_temperature/temperature.c \
	src/securite/securite.c \
	src/interface_utilisateur/signal_sonore.c \
	src/minuterie/minuterie.c

# Dossiers contenant les fichiers d'en-tete
INC = \
	-Isrc \
	-Isrc/cycle \
	-Isrc/hal \
	-Isrc/modes_cuisson \
	-Isrc/regulation_temperature \
	-Isrc/securite \
	-Isrc/interface_utilisateur \
	-Isrc/minuterie

APP_BIN  = cuiseur
TEST_BIN = tests/tests_unitaires/test_unitaires

.PHONY: all cuiseur test clean

all: cuiseur

cuiseur: $(APP_SRC)
	$(CC) $(CFLAGS) $(INC) -o $(APP_BIN) $(APP_SRC) $(LDFLAGS)

test: $(TEST_SRC) $(TEST_LIB)
	mkdir -p tests/tests_unitaires
	$(CC) $(CFLAGS) $(INC) -o $(TEST_BIN) $(TEST_SRC) $(TEST_LIB) $(LDFLAGS)
	./$(TEST_BIN)

clean:
	rm -f $(APP_BIN) $(TEST_BIN)
