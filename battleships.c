#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "functions.h"

int main(void)
{
	char **models;
	struct players p[2];
	int J, N, M;

	scanf("%d", &J);

	struct stats *stats = calloc(J, sizeof(struct stats));
	allocate_char_matrix(&models);

	for (int i = 0; i < J; i++) {
		scanf("%d%d", &N, &M);

		p[0].total_ships = player_ship_counter(N, M);
		p[1].total_ships = p[0].total_ships;
		p[0].alive_ships = p[0].total_ships;
		p[1].alive_ships = p[0].total_ships;
		p[0].ships = malloc(p[0].total_ships * sizeof(struct ship));
		p[1].ships = malloc(p[1].total_ships * sizeof(struct ship));
		stats[i].ship_count = p[0].total_ships;

		allocate_matrix(&p[0].a, N, M);
		allocate_matrix(&p[1].a, N, M);

		ship_input(&p[0].a, &p[1].a, N, M, p[0].total_ships,
				   p[1].total_ships, p[0].ships, p[1].ships, models);

		print_matrix(p[0].a, N, M);
		printf("\n");
		print_matrix(p[1].a, N, M);

		attack_sequence(p, models, stats, i);

		stats[i].acc_match1 = find_match_acc(stats, i, 0);
		stats[i].acc_match2 = find_match_acc(stats, i, 1);

		free_matrix(p[0].a, N);
		free_matrix(p[1].a, N);
		free(p[0].ships);
		free(p[1].ships);
	}

	char *key = malloc(10000 * sizeof(char));
	char *command = malloc(10000 * sizeof(char));

	scanf("%s", key);

	if (strcmp(key, "Q") != 0) {
		do {
			if (scanf("%s", command) != 1 ||
			    strcmp(command, "Q") == 0) {
				break;
			}

			if (key[0] == '-') {
				statistics(stats, command, J);
			} else {
				hill_cipher(stats, key, command, J);
			}
		} while (true);
	}

	for (int i = 0; i < 5; i++) {
		free(models[i]);
	}
	free(models);
	free(stats);
	free(key);
	free(command);

	return 0;
}
