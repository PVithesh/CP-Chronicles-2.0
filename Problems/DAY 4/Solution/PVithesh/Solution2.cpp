// Problem: CSES 1164 - Room Allocation (Day 4, Problem 2)
// Link: https://cses.fi/problemset/task/1164
//
// Approach:
// - Sort all customers by arrival day in ascending order while keeping each
//   customer's original 0-based index so room assignments can be printed in
//   input order.
// - Maintain a min-heap storing {departure_day, room_number} for all currently
//   allocated rooms, ordered by earliest departure day.
// - For each customer (arrival, departure, index) in sorted order:
//     * Inspect the room with the earliest departure at the top of the heap.
//     * If the heap is non-empty and earliest_departure < arrival (strictly
//       earlier, since two guests cannot share a room on the same day), reuse
//       that room, pop the old entry, and push {departure, room_id}.
//     * Otherwise, allocate a new room (++total_rooms) and push
//       {departure, room_id}.
// - Record room_assigned[index] = room_id for every customer and print
//   total_rooms followed by the assignments.
//
// Time Complexity: O(n log n) — sorting n intervals takes O(n log n), and
//                  each of the n customers performs at most one push and one
//                  pop on the min-heap in O(log n).
// Space Complexity: O(n) — storing the n customer records, the min-heap of at
//                   most n rooms, and the output array of size n.

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct Customer {
    int arrival;
    int departure;
    int index;

    bool operator<(const Customer& other) const {
        if (arrival != other.arrival) {
            return arrival < other.arrival;
        }
        return departure < other.departure;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }

    vector<Customer> customers(n);
    for (int i = 0; i < n; ++i) {
        cin >> customers[i].arrival >> customers[i].departure;
        customers[i].index = i;
    }

    sort(customers.begin(), customers.end());

    // Min-heap of {departure_day, room_number}
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> room_assigned(n);
    int total_rooms = 0;

    for (const auto& c : customers) {
        if (!pq.empty() && pq.top().first < c.arrival) {
            int room_id = pq.top().second;
            pq.pop();
            room_assigned[c.index] = room_id;
            pq.push({c.departure, room_id});
        } else {
            int room_id = ++total_rooms;
            room_assigned[c.index] = room_id;
            pq.push({c.departure, room_id});
        }
    }

    cout << total_rooms << '\n';
    for (int i = 0; i < n; ++i) {
        cout << room_assigned[i] << (i + 1 < n ? ' ' : '\n');
    }

    return 0;
}
