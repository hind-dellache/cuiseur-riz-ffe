# Cuiseur a riz intelligent FFE - SI.4.3 (construction)
SRC = src/cycle/cycle.c src/hal/hal_sim.c src/modes_cuisson/modes.c \
      src/regulation_temperature/temperature.c src/securite/securite.c \
      src/interface_utilisateur/signal_sonore.c src/main.c
INC = -Isrc -Isrc/cycle -Isrc/hal -Isrc/modes_cuisson -Isrc/regulation_temperature \
      -Isrc/securite -Isrc/interface_utilisateur

cuiseur: $(SRC)
	gcc -Wall -Wextra $(INC) -o cuiseur $(SRC)
