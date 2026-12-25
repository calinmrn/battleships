#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "functions.h"

int player_ship_counter(int N, int M)
{
	int nr_s = (N * M) / 70;
	int nr_y = (N * M) / 55;
	int nr_b = (N * M) / 40;
	int nr_l = (N * M) / 30;
	int nr_a = (N * M) / 20;

	int ships = nr_s + nr_y + nr_b + nr_l + nr_a;

	return ships;
}

void allocate_matrix(int ***a, int N, int M)
{
	*a = malloc((N + 1) * sizeof(int *));

	for (int i = 1; i <= N; i++) {
		(*a)[i] = calloc((M + 1), sizeof(int));
	}
}

void allocate_char_matrix(char ***a)
{
	*a = malloc(5 * sizeof(char *));

	for (int i = 0; i < 5; i++) {
		(*a)[i] = calloc(10, sizeof(char));
	}

	strcpy((*a)[0], "Shinano");
	strcpy((*a)[1], "Yamato");
	strcpy((*a)[2], "Belfast");
	strcpy((*a)[3], "Laffey");
	strcpy((*a)[4], "Albacore");
}

void print_matrix(int **a, int N, int M)
{
	for (int i = 1; i <= N; i++) {
		for (int j = 1; j <= M; j++) {
			if (j == M) {
				printf("%d", a[i][j]);
			} else {
				printf("%d ", a[i][j]);
			}
		}
		printf("\n");
	}
}

void free_matrix(int **a, int N)
{
	for (int i = 1; i <= N; i++) {
		free(a[i]);
	}
	free(a);
}

int ship_type(char c)
{
	switch (c) {
	case 'S':
		return 5;
	case 'Y':
		return 4;
	case 'B':
		return 3;
	case 'L':
		return 2;
	case 'A':
		return 1;
	}
	return -1;
}

bool coords_validity(int **a, int N, int M, char dir, int dx, int dy,
					 int length)
{
	if (dx < 1 || dx > N || dy < 1 || dy > M) {
		return false;
	}

	if (dir == 'V') {
		if (dx - length + 1 < 1) {
			return false;
		}
		for (int i = 0; i < length; i++) {
			if (a[dx - i][dy] != 0) {
				return false;
			}
		}
		return true;
	} else if (dir == 'H') {
		if (dy + length - 1 > M) {
			return false;
		}
		for (int j = 0; j < length; j++) {
			if (a[dx][dy + j] != 0) {
				return false;
			}
		}
		return true;
	}

	return false;
}

void ship_place(int ***a, int dx, int dy, char dir, int length)
{
	if (dir == 'V') {
		for (int i = 0; i < length; i++) {
			(*a)[dx - i][dy] = length;
		}
	} else if (dir == 'H') {
		for (int j = 0; j < length; j++) {
			(*a)[dx][dy + j] = length;
		}
	}
}

int find_round(char *command)
{
	int round = (command[4] - '0') + (command[3] - '0') * 10 +
		(command[2] - '0') * 100 - 1;
	return round;
}

double find_match_acc(struct stats *stats, int round, int idx)
{
	int landed_hits = (idx == 0) ? stats[round].landed_hits1 :
		stats[round].landed_hits2;
	int total_hits = (idx == 0) ? stats[round].total_hits1 :
		stats[round].total_hits2;

	double acc = (1.0 * landed_hits / total_hits) * 100.0;

	return acc;
}

double find_total_acc(struct stats *stats, int J, int idx)
{
	double numerator1 = 0;
	double numerator2 = 0;
	double denominator = 0;

	for (int i = 0; i < J; i++) {
		numerator1 += stats[i].acc_match1 * stats[i].ship_count;
		numerator2 += stats[i].acc_match2 * stats[i].ship_count;

		denominator += stats[i].ship_count;
	}

	return ((idx == 0) ? (numerator1 / denominator) :
		(numerator2 / denominator));
}

int one_round_stats(struct stats *stats, char *command, int player)
{
	int round = find_round(command);

	double acc = (command[7] - '0') + (command[6] - '0') * 10 +
		(command[5] - '0') * 100;
	double acc_zecimal = (command[10] - '0') / 100.0 +
		(command[9] - '0') / 10.0;
	acc += acc_zecimal;

	if (strcmp(command + 11, "MAX") == 0) {
		return stats4(stats, round, acc, player);
	} else {
		return stats2(stats, round, acc, player);
	}
}

int stats4(struct stats *stats, int round, double acc, int player)
{
	double round_acc = (player == 0) ? stats[round].acc_match1 :
		stats[round].acc_match2;
	int landed_hits = (player == 0) ? stats[round].landed_hits1 :
		stats[round].landed_hits2;
	int total_hits = (player == 0) ? stats[round].total_hits1 :
		stats[round].total_hits2;

	if (round_acc < acc) {
		return 0;
	}
	if (acc == 0) {
		return landed_hits;
	}

	int max_hits = 0;

	while (landed_hits - (max_hits + 1) >= 0 &&
	       (1.0 * (landed_hits - (max_hits + 1)) / total_hits) *
	       100.0 >= acc - 0.000000001) {
		max_hits++;
	}

	return max_hits;
}

int stats2(struct stats *stats, int round, double acc, int player)
{
	double round_acc = (player == 0) ? stats[round].acc_match1 :
		stats[round].acc_match2;
	int landed_hits = (player == 0) ? stats[round].landed_hits1 :
		stats[round].landed_hits2;
	int total_hits = (player == 0) ? stats[round].total_hits1 :
		stats[round].total_hits2;

	if (round_acc >= acc || acc == 0) {
		return 0;
	}

	int min_hits = 0;

	while (landed_hits + min_hits < total_hits &&
	       (1.0 * (landed_hits + min_hits) / total_hits) *
	       100.0 < acc - 0.000000001) {
		min_hits++;
	}

	return min_hits;
}

int all_rounds_stats(struct stats *stats, char *command, int player, int J)
{
	int len = strlen(command);
	int start = len - 9;

	double acc = (command[start + 2] - '0') +
		(command[start + 1] - '0') * 10 +
		(command[start] - '0') * 100;
	double acc_zecimal = (command[start + 5] - '0') / 100.0 +
		(command[start + 4] - '0') / 10.0;
	acc += acc_zecimal;

	if (strcmp(command + len - 3, "MAX") == 0) {
		return stats3(stats, acc, player, J);
	} else {
		return stats1(stats, acc, player, J);
	}
}

int stats3(struct stats *stats, double acc, int player, int J)
{
	if (find_total_acc(stats, J, player) < acc) {
		return 0;
	}

	if (acc == 0) {
		return J;
	}

	struct stats *aux = malloc(J * sizeof(struct stats));
	memcpy(aux, stats, J * sizeof(struct stats));

	for (int i = 0; i < J - 1; i++) {
		for (int j = i + 1; j < J; j++) {
			double acc_i = (player == 0) ? aux[i].acc_match1 :
				aux[i].acc_match2;
			double acc_j = (player == 0) ? aux[j].acc_match1 :
				aux[j].acc_match2;

			if (acc_i * aux[i].ship_count >
			    acc_j * aux[j].ship_count) {
				struct stats aux2 = aux[i];
				aux[i] = aux[j];
				aux[j] = aux2;
			}
		}
	}

	int counter = 0;

	while (counter < J) {
		if (player == 0) {
			aux[counter].acc_match1 = 0;
		} else {
			aux[counter].acc_match2 = 0;
		}

		if (find_total_acc(aux, J, player) >= acc) {
			counter++;
		} else {
			break;
		}
	}

	free(aux);

	return counter;
}

int stats1(struct stats *stats, double acc, int player, int J)
{
	if (find_total_acc(stats, J, player) >= acc || acc == 0) {
		return 0;
	}

	struct stats *aux = malloc(J * sizeof(struct stats));
	memcpy(aux, stats, J * sizeof(struct stats));

	for (int i = 0; i < J - 1; i++) {
		for (int j = i + 1; j < J; j++) {
			double acc_i = (player == 0) ? aux[i].acc_match1 :
				aux[i].acc_match2;
			double acc_j = (player == 0) ? aux[j].acc_match1 :
				aux[j].acc_match2;

			if ((100 - acc_i) * aux[i].ship_count <
			    (100 - acc_j) * aux[j].ship_count) {
				struct stats aux2 = aux[i];
				aux[i] = aux[j];
				aux[j] = aux2;
			}
		}
	}

	int counter = 0;

	while (counter < J && find_total_acc(aux, J, player) < acc) {
		if (player == 0) {
			aux[counter].acc_match1 = 100;
		} else {
			aux[counter].acc_match2 = 100;
		}
		counter++;
	}

	free(aux);

	return counter;
}

void ship_input(int ***a1, int ***a2, int N, int M, int counter1,
				int counter2, struct ship *ships1, struct ship *ships2,
				char **models)
{
	int turn = 1;
	int total_ships = counter1;

	while (counter1 != 0 || counter2 != 0) {
		char type, dir;
		int dx, dy;

		scanf(" %c %c %d %d", &type, &dir, &dx, &dy);
		int length = ship_type(type);

		if (turn & 1) {
			if (!coords_validity(*a1, N, M, dir, dx, dy, length)) {
				if (dir == 'V') {
					printf("Nava %s nu poate fi "
					       "amplasata vertical la "
					       "coordonatele (%d, %d).\n",
					       models[5 - length], dx, dy);
				} else {
					printf("Nava %s nu poate fi "
					       "amplasata orizontal la "
					       "coordonatele (%d, %d).\n",
					       models[5 - length], dx, dy);
				}
				continue;
			}

			ship_place(a1, dx, dy, dir, length);

			int idx = total_ships - counter1;
			ships1[idx].origin_x = dx;
			ships1[idx].origin_y = dy;
			ships1[idx].length = length;
			ships1[idx].dir = dir;
			ships1[idx].destroyed = false;

			counter1--;
		} else {
			if (!coords_validity(*a2, N, M, dir, dx, dy, length)) {
				if (dir == 'V') {
					printf("Nava %s nu poate fi "
					       "amplasata vertical la "
					       "coordonatele (%d, %d).\n",
					       models[5 - length], dx, dy);
				} else {
					printf("Nava %s nu poate fi "
					       "amplasata orizontal la "
					       "coordonatele (%d, %d).\n",
					       models[5 - length], dx, dy);
				}
				continue;
			}

			ship_place(a2, dx, dy, dir, length);

			int idx = total_ships - counter2;
			ships2[idx].origin_x = dx;
			ships2[idx].origin_y = dy;
			ships2[idx].length = length;
			ships2[idx].dir = dir;
			ships2[idx].destroyed = false;

			counter2--;
		}
		turn++;
	}
}

void calculate_hit(struct players p[2], char **models, struct stats *stats,
				   int round, int offensive, int defensive, int x, int y)
{
	int i = p[defensive].a[x][y] - 1;

	if (p[defensive].ships[i].destroyed) {
		p[defensive].a[x][y] = -1;
		printf("Jucatorul %d a ratat o lovitura "
		       "la coordonatele (%d, %d).\n", offensive + 1, x, y);
		return;
	}

	int end_x, end_y;

	if (p[defensive].ships[i].dir == 'H') {
		end_x = p[defensive].ships[i].origin_x;
		end_y = p[defensive].ships[i].origin_y +
			p[defensive].ships[i].length - 1;
	} else {
		end_x = p[defensive].ships[i].origin_x -
			p[defensive].ships[i].length + 1;
		end_y = p[defensive].ships[i].origin_y;
	}

	if (x == p[defensive].ships[i].origin_x &&
	    y == p[defensive].ships[i].origin_y) {
		p[defensive].ships[i].destroyed = true;
		p[defensive].alive_ships--;
		printf("Jucatorul %d a distrus o nava %s "
		       "plasata intre coordonatele (%d, %d) "
		       "si (%d, %d).\n", offensive + 1,
		       models[5 - p[defensive].ships[i].length],
		       p[defensive].ships[i].origin_x,
		       p[defensive].ships[i].origin_y, end_x, end_y);
	} else {
		printf("Jucatorul %d a lovit o nava %s "
		       "la coordonatele (%d, %d).\n", offensive + 1,
		       models[5 - p[defensive].ships[i].length], x, y);
	}

	if (offensive == 0) {
		stats[round].landed_hits1++;
	} else {
		stats[round].landed_hits2++;
	}

	p[defensive].a[x][y] = -1;
}

void attack_sequence(struct players p[2], char **models,
					 struct stats *stats, int round)
{
	int turn = 1;
	int offensive;
	int defensive;

	for (int player = 0; player < 2; player++) {
		for (int i = 0; i < p[player].total_ships; i++) {
			int x = p[player].ships[i].origin_x;
			int y = p[player].ships[i].origin_y;
			int length = p[player].ships[i].length;

			for (int k = 0; k < length; k++) {
				if (p[player].ships[i].dir == 'H') {
					p[player].a[x][y + k] = i + 1;
				} else {
					p[player].a[x - k][y] = i + 1;
				}
			}
		}
	}

	while (p[0].alive_ships > 0 && p[1].alive_ships > 0) {
		int x, y;
		scanf("%d%d", &x, &y);

		if (turn & 1) {
			offensive = 0;
			defensive = 1;
		} else {
			offensive = 1;
			defensive = 0;
		}

		if (offensive == 0) {
			stats[round].total_hits1++;
		} else {
			stats[round].total_hits2++;
		}

		if (p[defensive].a[x][y] > 0) {
			calculate_hit(p, models, stats, round, offensive, defensive, x, y);
		} else if (p[defensive].a[x][y] == 0) {
			printf("Jucatorul %d a ratat o lovitura "
				   "la coordonatele (%d, %d).\n", offensive + 1, x, y);
			p[defensive].a[x][y] = -1;
		} else {
			printf("Coordonatele (%d, %d) au fost deja "
				   "atacate de jucatorul %d.\n", x, y, offensive + 1);
		}

		if (p[defensive].alive_ships == 0) {
			printf("Jucatorul %d a castigat.\n", offensive + 1);
			break;
		}
		turn++;
	}
}

void statistics(struct stats *stats, char *command, int J)
{
	int player = (command[0] == 'O') ? 0 : 1;

	if (command[1] == 'U') {
		int round = find_round(command);

		if (round < 0 || round >= J) {
			printf("Nu exista date pentru meciul cerut.\n");
			return;
		}

		int hits = one_round_stats(stats, command, player);
		double acc = find_match_acc(stats, round, player);
		acc = ((int)(acc * 100.0 + 0.000000001)) / 100.0;

		if (acc < 100) {
			printf("0");
		}

		if (acc < 10) {
			printf("0");
		}

		printf("%.2f.%d\n", acc, hits);
	} else {
		int rounds = all_rounds_stats(stats, command, player, J);
		double acc = find_total_acc(stats, J, player);
		acc = ((int)(acc * 100.0 + 0.000000001)) / 100.0;

		if (acc < 100) {
			printf("0");
		}

		if (acc < 10) {
			printf("0");
		}

		printf("%.2f.%d\n", acc, rounds);
	}
}

int alphabet_conversion(char c)
{
	if (c >= '0' && c <= '9') {
		return c - '0';
	} else if (c >= 'A' && c <= 'Z') {
		return c - 'A' + 10;
	} else if (c == '.') {
		return 36;
	}

	return -1;
}

char number_conversion(int c)
{
	if (c >= 0 && c <= 9) {
		return c + '0';
	} else if (c == 36) {
		return '.';
	} else if (c >= 10 && c < 36) {
		return c - 10 + 'A';
	}

	return -1;
}

int mod(int a)
{
	a = ((a % 37) + 37) % 37;
	for (int i = 1; i < 37; i++) {
		if ((a * i) % 37 == 1) {
			return i;
		}
	}

	return 0;
}

int coeficient(int **matrix, int size, int i, int j)
{
	if (size == 1) {
		return 1;
	}
	if (size == 2) {
		int x = ((i + j) % 2 == 0) ? 1 : -1;

		return x * matrix[1 - i][1 - j];
	}

	int r1 = (i + 1) % 3;
	int r2 = (i + 2) % 3;
	int c1 = (j + 1) % 3;
	int c2 = (j + 2) % 3;

	return matrix[r1][c1] * matrix[r2][c2] - matrix[r1][c2] * matrix[r2][c1];
}

void invert_matrix(int **matrix, int **inverted, int size)
{
	int determinant = 0;

	for (int j = 0; j < size; j++) {
		determinant += matrix[0][j] * coeficient(matrix, size, 0, j);
	}

	int x = mod(determinant);

	for (int i = 0; i < size; i++) {
		for (int j = 0; j < size; j++) {
			int value = coeficient(matrix, size, i, j) * x;

			inverted[j][i] = ((value % 37) + 37) % 37;
		}
	}
}

void multiply_matrix(int **matrix, char *command, int sz)
{
	int *v = malloc(sz * sizeof(int));

	for (int i = 0; i < sz; i++) {
		v[i] = alphabet_conversion(command[i]);
	}

	for (int i = 0; i < sz; i++) {
		int sum = 0;

		for (int j = 0; j < sz; j++) {
			sum = (sum + matrix[i][j] * v[j]) % 37;
		}
		command[i] = number_conversion((sum + 37) % 37);
	}

	free(v);
}

void hill(char *command, char *key, bool condition)
{
	int key_length = strlen(key);
	int message_length = strlen(command);
	int counter = 1;

	while (counter * counter < key_length) {
		counter++;
	}

	for (int i = 0; i < message_length; i += counter) {
		int size = counter;

		if (message_length - i < counter) {
			size = message_length - i;
		}

		int **matrix = malloc(size * sizeof(int *));
		int **inverted_matrix = malloc(size * sizeof(int *));

		for (int j = 0; j < size; j++) {
			matrix[j] = calloc(size, sizeof(int));
			inverted_matrix[j] = calloc(size, sizeof(int));
			for (int k = 0; k < size; k++) {
				matrix[j][k] = alphabet_conversion(key[j * size + k]);
			}
		}

		if (condition) {
			invert_matrix(matrix, inverted_matrix, size);
			multiply_matrix(inverted_matrix, command + i, size);
		} else {
			multiply_matrix(matrix, command + i, size);
		}

		for (int j = 0; j < size; j++) {
			free(matrix[j]);
			free(inverted_matrix[j]);
		}
		free(matrix);
		free(inverted_matrix);
	}
}

void hill_cipher(struct stats *stats, char *key, char *command, int J)
{
	hill(command, key, true);

	int player = (command[0] == 'O') ? 0 : 1;
	char result[50];

	if (command[1] == 'U') {
		int round = find_round(command);

		if (round < 0 || round >= J) {
			printf("Nu exista date pentru meciul cerut.\n");
			return;
		}

		int hits = one_round_stats(stats, command, player);
		double acc = find_match_acc(stats, round, player);

		acc = ((int)(acc * 100.0 + 0.000000001)) / 100.0;
		sprintf(result, "%06.2f.%d", acc, hits);
	} else {
		int rounds = all_rounds_stats(stats, command, player, J);
		double acc = find_total_acc(stats, J, player);

		acc = ((int)(acc * 100.0 + 0.000000001)) / 100.0;
		sprintf(result, "%06.2f.%d", acc, rounds);
	}

	hill(result, key, false);
	printf("%s\n", result);
}
