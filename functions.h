#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <stdbool.h>

struct stats {
	int landed_hits1;
	int landed_hits2;
	int total_hits1;
	int total_hits2;
	int ship_count;
	double acc_match1;
	double acc_match2;
	double acc_total1;
	double acc_total2;
};

struct ship {
	int origin_x, origin_y;
	int length;
	char dir;
	bool destroyed;
};

struct players {
	int total_ships;
	int alive_ships;
	int **a;
	struct ship *ships;
};

int player_ship_counter(int N, int M);
void allocate_matrix(int ***a, int N, int M);
void allocate_char_matrix(char ***a);
void print_matrix(int **a, int N, int M);
void free_matrix(int **a, int N);
int ship_type(char c);
bool coords_validity(int **a, int N, int M, char dir, int dx, int dy,
					 int length);
void ship_place(int ***a, int dx, int dy, char dir, int length);
int find_round(char *command);
double find_match_acc(struct stats *stats, int round, int idx);
double find_total_acc(struct stats *stats, int J, int idx);
int one_round_stats(struct stats *stats, char *command, int player);
int stats4(struct stats *stats, int round, double acc, int player);
int stats2(struct stats *stats, int round, double acc, int player);
int all_rounds_stats(struct stats *stats, char *command, int player, int J);
int stats3(struct stats *stats, double acc, int player, int J);
int stats1(struct stats *stats, double acc, int player, int J);
void ship_input(int ***a1, int ***a2, int N, int M, int counter1,
				int counter2, struct ship *ships1, struct ship *ships2,
				char **models);
void calculate_hit(struct players p[2], char **models, struct stats *stats,
				   int round, int offensive, int defensive, int x, int y);
void attack_sequence(struct players p[2], char **models,
					 struct stats *stats, int round);
void statistics(struct stats *stats, char *command, int J);
int alphabet_conversion(char c);
char number_conversion(int c);
int mod(int a);
int coeficient(int **matrix, int size, int i, int j);
void invert_matrix(int **matrix, int **inverted, int size);
void multiply_matrix(int **matrix, char *command, int sz);
void hill(char *command, char *key, bool condition);
void hill_cipher(struct stats *stats, char *key, char *command, int J);

#endif
