#include <stdio.h>
#include <string.h>
#include "scheduler.h"

static Course courses[MAX_COURSES];
static Faculty faculty[MAX_FACULTY];
static Room rooms[MAX_ROOMS];
static TimeSlot slots[MAX_SLOTS];
static ClassSession schedule[MAX_COURSES];

static int course_count = 0;
static int faculty_count = 0;
static int room_count = 0;
static int slot_count = 0;

static const char *day_name(int day)
{
    switch (day) {
        case 1: return "Monday";
        case 2: return "Tuesday";
        case 3: return "Wednesday";
        case 4: return "Thursday";
        case 5: return "Friday";
        default: return "Unknown";
    }
}

static void reset_schedule(void)
{
    int i;
    for (i = 0; i < course_count; i++) {
        schedule[i].course_index = i;
        schedule[i].room_index = -1;
        schedule[i].slot_index = -1;
        schedule[i].assigned = 0;
    }
}

void load_sample_data(void)
{
    course_count = 6;
    faculty_count = 3;
    room_count = 3;
    slot_count = 6;

    courses[0] = (Course){101, "C Programming", 1, 1, 40};
    courses[1] = (Course){102, "Mathematics", 2, 1, 35};
    courses[2] = (Course){103, "Physics", 1, 2, 30};
    courses[3] = (Course){104, "Data Structures", 3, 2, 45};
    courses[4] = (Course){105, "English", 2, 3, 25};
    courses[5] = (Course){106, "Digital Logic", 3, 3, 38};

    faculty[0] = (Faculty){1, "Dr Sharma"};
    faculty[1] = (Faculty){2, "Dr Verma"};
    faculty[2] = (Faculty){3, "Dr Gupta"};

    rooms[0] = (Room){201, "Room A", 50};
    rooms[1] = (Room){202, "Room B", 40};
    rooms[2] = (Room){203, "Computer Lab", 60};

    slots[0] = (TimeSlot){1, 1, 9, 10};
    slots[1] = (TimeSlot){2, 1, 10, 11};
    slots[2] = (TimeSlot){3, 2, 9, 10};
    slots[3] = (TimeSlot){4, 2, 10, 11};
    slots[4] = (TimeSlot){5, 3, 9, 10};
    slots[5] = (TimeSlot){6, 3, 10, 11};

    reset_schedule();
}

int find_course_by_id(int id)
{
    int i;
    for (i = 0; i < course_count; i++) {
        if (courses[i].id == id) return i;
    }
    return -1;
}

/* Selection sort: courses with the largest student groups come first. */
int sort_courses_by_size(int indexes[], int count)
{
    int i, j, max_pos, temp;

    for (i = 0; i < count; i++) indexes[i] = i;

    for (i = 0; i < count - 1; i++) {
        max_pos = i;
        for (j = i + 1; j < count; j++) {
            if (courses[indexes[j]].students >
                courses[indexes[max_pos]].students) {
                max_pos = j;
            }
        }
        temp = indexes[i];
        indexes[i] = indexes[max_pos];
        indexes[max_pos] = temp;
    }
    return count;
}

int validate_data(char *message, int message_size)
{
    int i, j, found;
    message[0] = '\0';

    if (course_count == 0 || faculty_count == 0 ||
        room_count == 0 || slot_count == 0) {
        snprintf(message, message_size, "No data loaded. Click Load Sample Data first.");
        return 0;
    }

    for (i = 0; i < course_count; i++) {
        if (courses[i].id <= 0 || courses[i].students <= 0) {
            snprintf(message, message_size, "Invalid course record at row %d.", i + 1);
            return 0;
        }

        for (j = i + 1; j < course_count; j++) {
            if (courses[i].id == courses[j].id) {
                snprintf(message, message_size, "Duplicate course ID: %d", courses[i].id);
                return 0;
            }
        }

        found = 0;
        for (j = 0; j < faculty_count; j++) {
            if (courses[i].faculty_id == faculty[j].id) found = 1;
        }
        if (!found) {
            snprintf(message, message_size, "Faculty ID %d for course %s does not exist.",
                     courses[i].faculty_id, courses[i].name);
            return 0;
        }
    }

    for (i = 0; i < room_count; i++) {
        if (rooms[i].capacity <= 0) {
            snprintf(message, message_size, "Invalid capacity for %s.", rooms[i].name);
            return 0;
        }
    }

    for (i = 0; i < slot_count; i++) {
        if (slots[i].day < 1 || slots[i].day > 5 ||
            slots[i].start_hour >= slots[i].end_hour) {
            snprintf(message, message_size, "Invalid time slot ID %d.", slots[i].id);
            return 0;
        }
    }

    snprintf(message, message_size,
             "Validation successful!\r\n\r\nCourses: %d\r\nFaculty: %d\r\nRooms: %d\r\nTime slots: %d\r\n\r\nNo invalid course IDs, missing faculty, or invalid room/time data were found.",
             course_count, faculty_count, room_count, slot_count);
    return 1;
}

static int faculty_is_free(int course_index, int slot_index)
{
    int i;
    int faculty_id = courses[course_index].faculty_id;

    for (i = 0; i < course_count; i++) {
        if (schedule[i].assigned &&
            schedule[i].slot_index == slot_index &&
            courses[schedule[i].course_index].faculty_id == faculty_id) {
            return 0;
        }
    }
    return 1;
}

static int group_is_free(int course_index, int slot_index)
{
    int i;
    int group_id = courses[course_index].group_id;

    for (i = 0; i < course_count; i++) {
        if (schedule[i].assigned &&
            schedule[i].slot_index == slot_index &&
            courses[schedule[i].course_index].group_id == group_id) {
            return 0;
        }
    }
    return 1;
}

static int room_is_free(int room_index, int slot_index)
{
    int i;
    for (i = 0; i < course_count; i++) {
        if (schedule[i].assigned &&
            schedule[i].room_index == room_index &&
            schedule[i].slot_index == slot_index) {
            return 0;
        }
    }
    return 1;
}

static int can_place(int course_index, int room_index, int slot_index)
{
    if (rooms[room_index].capacity < courses[course_index].students)
        return 0;

    if (!faculty_is_free(course_index, slot_index)) return 0;
    if (!group_is_free(course_index, slot_index)) return 0;
    if (!room_is_free(room_index, slot_index)) return 0;

    return 1;
}

static int assigned_count(void);

static void format_timetable(char *output, int output_size, const char *title)
{
    int i;
    int used = 0;
    int written;

    written = snprintf(output, output_size,
        "%s\r\n============================================\r\n", title);
    if (written < 0) return;
    used += written;

    for (i = 0; i < course_count && used < output_size - 250; i++) {
        char line[300];

        if (schedule[i].assigned) {
            Course *c = &courses[schedule[i].course_index];
            Room *r = &rooms[schedule[i].room_index];
            TimeSlot *t = &slots[schedule[i].slot_index];
            Faculty *f = NULL;
            int k;

            for (k = 0; k < faculty_count; k++)
                if (faculty[k].id == c->faculty_id) f = &faculty[k];

            snprintf(line, sizeof(line),
                "Course: %-18s | Teacher: %-10s | Room: %-12s | %s %02d:00-%02d:00\r\n",
                c->name, f ? f->name : "Unknown", r->name,
                day_name(t->day), t->start_hour, t->end_hour);
        } else {
            snprintf(line, sizeof(line), "UNSCHEDULED: %s (ID %d)\r\n",
                     courses[i].name, courses[i].id);
        }

        written = snprintf(output + used, output_size - used, "%s", line);
        if (written < 0) break;
        used += written;
    }

    snprintf(output + used, output_size - used,
             "\r\nScheduled: %d of %d courses.",
             assigned_count(), course_count);
}

/* Count assigned sessions without exposing the internal arrays. */
static int assigned_count(void)
{
    int i, count = 0;
    for (i = 0; i < course_count; i++)
        if (schedule[i].assigned) count++;
    return count;
}

/* Greedy: process the largest classes first and take the first valid room/slot. */
int generate_greedy(char *output, int output_size)
{
    int order[MAX_COURSES];
    int i, r, s;
    int assigned = 0;

    if (course_count == 0) {
        snprintf(output, output_size, "Load sample data first.");
        return 0;
    }

    reset_schedule();
    sort_courses_by_size(order, course_count);

    for (i = 0; i < course_count; i++) {
        int ci = order[i];
        int placed = 0;

        for (s = 0; s < slot_count && !placed; s++) {
            for (r = 0; r < room_count && !placed; r++) {
                if (can_place(ci, r, s)) {
                    schedule[ci].room_index = r;
                    schedule[ci].slot_index = s;
                    schedule[ci].assigned = 1;
                    placed = 1;
                    assigned++;
                }
            }
        }
    }

    format_timetable(output, output_size, "GREEDY TIMETABLE");
    {
        char tail[120];
        snprintf(tail, sizeof(tail), "\r\n\r\nGreedy result: %d/%d courses scheduled.",
                 assigned, course_count);
        strncat(output, tail, output_size - strlen(output) - 1);
    }
    return assigned == course_count;
}

/* Backtracking tries alternatives and undoes an assignment when it leads to a dead end. */
static int backtrack(int position, const int order[])
{
    int ci, r, s;

    if (position == course_count) return 1;

    ci = order[position];

    for (s = 0; s < slot_count; s++) {
        for (r = 0; r < room_count; r++) {
            if (can_place(ci, r, s)) {
                schedule[ci].room_index = r;
                schedule[ci].slot_index = s;
                schedule[ci].assigned = 1;

                if (backtrack(position + 1, order)) return 1;

                /* Undo the choice so another option can be tried. */
                schedule[ci].assigned = 0;
                schedule[ci].room_index = -1;
                schedule[ci].slot_index = -1;
            }
        }
    }
    return 0;
}

int generate_backtracking(char *output, int output_size)
{
    int order[MAX_COURSES];
    int success;

    if (course_count == 0) {
        snprintf(output, output_size, "Load sample data first.");
        return 0;
    }

    reset_schedule();
    sort_courses_by_size(order, course_count);
    success = backtrack(0, order);

    if (success) {
        format_timetable(output, output_size, "BACKTRACKING TIMETABLE");
        strncat(output, "\r\n\r\nBacktracking found a complete timetable.",
                output_size - strlen(output) - 1);
    } else {
        format_timetable(output, output_size, "BACKTRACKING RESULT");
        strncat(output, "\r\n\r\nNo complete timetable was found for this data.",
                output_size - strlen(output) - 1);
    }
    return success;
}

void show_data(char *output, int output_size)
{
    int i;
    size_t used = 0;

    if (course_count == 0) {
        snprintf(output, output_size, "No data loaded. Click Load Sample Data.");
        return;
    }

    used += (size_t)snprintf(output + used, output_size - used,
                             "COURSES\r\n--------------------------------\r\n");
    for (i = 0; i < course_count && used < (size_t)output_size - 150; i++) {
        used += (size_t)snprintf(output + used, output_size - used,
            "%d | %-18s | Faculty ID: %d | Group: %d | Students: %d\r\n",
            courses[i].id, courses[i].name, courses[i].faculty_id,
            courses[i].group_id, courses[i].students);
    }

    snprintf(output + used, output_size - used,
             "\r\nFaculty: %d   Rooms: %d   Time slots: %d",
             faculty_count, room_count, slot_count);
}

void show_timetable(char *output, int output_size)
{
    if (course_count == 0) {
        snprintf(output, output_size, "No data loaded. Click Load Sample Data.");
        return;
    }
    format_timetable(output, output_size, "CURRENT TIMETABLE");
    {
        char tail[100];
        snprintf(tail, sizeof(tail), "\r\n\r\nScheduled: %d of %d courses.",
                 assigned_count(), course_count);
        strncat(output, tail, output_size - strlen(output) - 1);
    }
}
