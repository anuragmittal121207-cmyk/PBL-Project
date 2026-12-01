#ifndef SCHEDULER_H
#define SCHEDULER_H

#define MAX_COURSES 20
#define MAX_FACULTY 10
#define MAX_ROOMS 10
#define MAX_SLOTS 20
#define NAME_LEN 40
#define OUTPUT_LEN 16000

typedef struct {
    int id;
    char name[NAME_LEN];
    int faculty_id;
    int group_id;
    int students;
} Course;

typedef struct {
    int id;
    char name[NAME_LEN];
} Faculty;

typedef struct {
    int id;
    char name[NAME_LEN];
    int capacity;
} Room;

typedef struct {
    int id;
    int day;        /* 1 = Monday, 2 = Tuesday, etc. */
    int start_hour;
    int end_hour;
} TimeSlot;

typedef struct {
    int course_index;
    int room_index;
    int slot_index;
    int assigned;
} ClassSession;

void load_sample_data(void);
int validate_data(char *message, int message_size);
int generate_greedy(char *output, int output_size);
int generate_backtracking(char *output, int output_size);
void show_data(char *output, int output_size);
void show_timetable(char *output, int output_size);
int sort_courses_by_size(int indexes[], int count);
int find_course_by_id(int id);

#endif
