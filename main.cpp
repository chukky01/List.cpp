#include <iostream>   // console I/O (cin, cout)
#include <list>       // STL doubly-linked list
using namespace std;  // save typing std::

/* ---------- Pretty-print any list of ratings ---------- */
void displayRatings(const list<int>& playersRatings) {
    // walk through the list with a const_iterator (read-only)
    for (list<int>::const_iterator it = playersRatings.begin();
         it != playersRatings.end(); it++) {
        cout << "Player rating: " << *it << endl;
    }
}

/* ---------- Insert a new rating into an *ordered* list (ascending) ---------- */
void insertPlayersIntoOrderedList(int newPlayerRating,
                                  list<int>& playersByRating) {
    // scan list until we find the first rating *larger* than the new one
    for (list<int>::iterator it = playersByRating.begin();
         it != playersByRating.end(); it++) {
        if (*it > newPlayerRating) {            // found insertion spot
            playersByRating.insert(it, newPlayerRating); // insert *before* iterator
            return;                             // job done, exit early
        }
    }
    // new rating is larger than every existing element → append at back
    playersByRating.push_back(newPlayerRating);
}

/* ================== MAIN: SPLIT & ORDER PLAYERS ================== */
int main() {
    /* ---- 1. Raw input list (can contain duplicates) ---- */
    list<int> allPlayers = {2, 9, 6, 7, 3, 1, 4, 8, 3, 2, 9};

    /* ---- 2. Two ordered buckets ---- */
    list<int> beginners;   // will hold ratings 1-5 (in ascending order)
    list<int> pros;        // will hold ratings 6-10 (in ascending order)

    /* ---- 3. Walk through raw list and insert each rating into correct bucket ---- */
    for (list<int>::iterator it = allPlayers.begin();
         it != allPlayers.end(); it++) {
        int rating = *it;                     // current rating

        if (rating >= 1 && rating <= 5) {     // beginner bucket
            insertPlayersIntoOrderedList(rating, beginners);
        }
        else if (rating >= 6 && rating <= 10) { // pro bucket
            insertPlayersIntoOrderedList(rating, pros);
        }
        // ratings outside 1-10 are ignored (could add else-branch if needed)
    }

    /* ---- 4. Print both ordered buckets ---- */
    cout << "Beginners: " << endl;
    displayRatings(beginners);

    cout << "Pros: " << endl;
    displayRatings(pros);

    /* ---- 5. Pause console ---- */
    cin.get();
    return 0;
}
/* Sample output (ascending order inside each bucket):
Beginners:
Player rating: 1
Player rating: 2
Player rating: 2
Player rating: 3
Player rating: 3
Player rating: 4
Player rating: 5
Pros:
Player rating: 6
Player rating: 7
Player rating: 8
Player rating: 9
Player rating: 9
*/
