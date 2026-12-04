#include <cassert> //allows use of assert() for tests
#include <iostream> //allows cout and endl
#include <cstdlib> //rand() for sim shot
#include <ctime> //used to seed random numbers

using namespace std;
const int AARON_HIT_DENOMINATOR = 3; //aaron hits 1 out of 3 times
const int BOB_HIT_DENOMINATOR = 2; //bob hits 1 out of 2 times
const int CHARLIE_HIT_DENOMINATOR = 1; //charlie always hits
const int TOTAL_RUNS = 10000; //number of duels per strategy

//bool for telling who is alive
//checks every possible pair, if a pair is alive duel continues
bool at_least_two_alive(bool A_alive, bool B_alive, bool C_alive) {
  return (A_alive && B_alive) || (A_alive && C_alive) || (B_alive && C_alive);
}

//check all 8 possible combinations of alive vs dead contestants
void test_at_least_two_alive() {
  cout << "Unit Testing 1: at_least_two_alive()" << endl;
  //with 3 or 2 contestants alive we expect true
  assert(at_least_two_alive(true, true, true));
  assert(at_least_two_alive(false, true, true));
  assert(at_least_two_alive(true, false, true));
  assert(at_least_two_alive(true, true, false));
  //one or zero alive, expect false. the ! makes expected false result in a true condition
  assert(!at_least_two_alive(false, false, true));
  assert(!at_least_two_alive(false, true, false));
  assert(!at_least_two_alive(true, false, false));
  assert(!at_least_two_alive(false, false, false));
  //only gets here if every assertion passes
  cout << "All 8 cases passed" << endl;
}

//Strategy 1: AAron aims at the most accurate opponent still alive. The & lets function change original alive flags on a hit
void Aaron_shoots1(bool& B_alive, bool& C_alive) {
  //no opponents left, nobody to shoot at
  if (!B_alive && !C_alive) {
      return;
  }

  //remainder can be a 0,1,2.Count 0 as hit
  bool hit = (rand() % AARON_HIT_DENOMINATOR == 0);

  if (hit) {
      if (C_alive) {
          C_alive = false; //charlie first choide
      } else {
          B_alive = false; //bob only opponent left
      }
  }
  //on a miss, both alive flags keep current values
}

void test_Aaron_shoots1() {
  cout << "Unit Testing 2: Aaron_shoots1()" << endl;
  //Case1: both opp. are alive, Aaron aims at Charlie
  cout << "Case 1: Bob alive, Charlie alive" << endl;
  bool B_alive = true;
  bool C_alive = true;
  Aaron_shoots1(B_alive, C_alive);
  assert(B_alive); //Bob must survive because Aaron is aiming at Charlie
  cout << (C_alive ? "Aaron misses." : "Charlie is out.") << endl;

  //Case2: Charlie is left
  cout << "Case 2: Bob out, Charlie alive" << endl;
  B_alive = false;
  C_alive = true;
  Aaron_shoots1(B_alive, C_alive);
  assert(!B_alive); //Bob must stay out
  cout << (C_alive ? "Aaron misses." : "Charlie is out.") << endl;

  //Case3: Bob only opponent left.
  cout << "Case 3: Bob alive, Charlie out" << endl;
  B_alive = true;
  C_alive = false;
  Aaron_shoots1(B_alive, C_alive);
  assert(!C_alive); //charlie must stay out
  cout << (B_alive ? "Aaron misses." : "Bob is out.") << endl;
}

//Strategy2: leave both opponents alive on opening turn
void Aaron_shoots2(bool& B_alive, bool& C_alive) {
    if (B_alive && C_alive) {
        return;
    }

    // Reuse Aaron's normal shooting rules once an opponent is out.
    Aaron_shoots1(B_alive, C_alive);
}

void test_Aaron_shoots2() {
  cout << "Unit Testing 5: Aaron_shoots2()" << endl;

  //case1: with both oppon alive, aaron intentionally misses
  cout << "Case 1: Bob alive, Charlie alive" << endl;
  bool B_alive = true;
  bool C_alive = true;
  Aaron_shoots2(B_alive, C_alive);
  assert(B_alive && C_alive);
  cout << "Aaron intentionally misses. Both opponents are alive." << endl;

  //case2: Charlie is only target, bob must stay out
  cout << "Case 2: Bob out, Charlie alive" << endl;
    B_alive = false;
    C_alive = true;
    Aaron_shoots2(B_alive, C_alive);
    assert(!B_alive);
    cout << (C_alive ? "Aaron misses." : "Charlie is out.") << endl;

  //case3: bob only target, charlie stay out
    cout << "Case 3: Bob alive, Charlie out" << endl;
    B_alive = true;
    C_alive = false;
    Aaron_shoots2(B_alive, C_alive);
    assert(!C_alive);
    cout << (B_alive ? "Aaron misses." : "Bob is out.") << endl;
}
  //Bob hits half the time and aims at Charlie first
   void Bob_shoots(bool& A_alive, bool& C_alive) {
    if (!A_alive && !C_alive) {
        return;
    }

    bool hit = (rand() % BOB_HIT_DENOMINATOR == 0);

    if (hit) {
        if (C_alive) {
            C_alive = false;
        } else {
            A_alive = false;
        }
    }
}

  //Charlie always hits and aims at Bob first
   void Charlie_shoots(bool& A_alive, bool& B_alive) {
    if (!A_alive && !B_alive) {
        return;
    }

    bool hit = (rand() % CHARLIE_HIT_DENOMINATOR == 0);

    if (hit) {
        if (B_alive) {
            B_alive = false;
        } else {
            A_alive = false;
        }
    }
}
  //Unit Test 4: Charlie shooting
    void test_Charlie_shoots() {
    cout << "Unit Testing 4: Charlie_shoots()" << endl;

    //Case1: both opponents alive
    cout << "Case 1: Aaron alive, Bob alive" << endl;
    bool A_alive = true;
    bool B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(A_alive && !B_alive);
    cout << "Bob is out." << endl;

    //Case2: Bob is the only opponent
    cout << "Case 2: Aaron out, Bob alive" << endl;
    A_alive = false;
    B_alive = true;
    Charlie_shoots(A_alive, B_alive);
    assert(!A_alive && !B_alive);
    cout << "Bob is out." << endl;

    //Case3: Aaron is the only opponent
    cout << "Case 3: Aaron alive, Bob out" << endl;
    A_alive = true;
    B_alive = false;
    Charlie_shoots(A_alive, B_alive);
    assert(!A_alive && !B_alive);
    cout << "Aaron is out." << endl;
}
    //Unit Test 3: Bob shooting
    void test_Bob_shoots() {
    cout << "Unit Testing 3: Bob_shoots()" << endl;

    //Case1: both opponents alive
    cout << "Case 1: Aaron alive, Charlie alive" << endl;
    bool A_alive = true;
    bool C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(A_alive);
    cout << (C_alive ? "Bob misses." : "Charlie is out.") << endl;

    //Case2: Charlie is the only opponent
    cout << "Case 2: Aaron out, Charlie alive" << endl;
    A_alive = false;
    C_alive = true;
    Bob_shoots(A_alive, C_alive);
    assert(!A_alive);
    cout << (C_alive ? "Bob misses." : "Charlie is out.") << endl;

    //Case3: Aaron is the only opponent
    cout << "Case 3: Aaron alive, Charlie out" << endl;
    A_alive = true;
    C_alive = false;
    Bob_shoots(A_alive, C_alive);
    assert(!C_alive);
    cout << (A_alive ? "Bob misses." : "Aaron is out.") << endl;
}
    int main() {
    srand(time(0));

    cout << "*** Welcome to the Duel Simulator ***" << endl;

    //Run all five unit tests in order
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();

    int Aaron_wins1 = 0;
    int Bob_wins1 = 0;
    int Charlie_wins1 = 0;

    int Aaron_wins2 = 0;
    int Bob_wins2 = 0;
    int Charlie_wins2 = 0;

    //Strategy 1 simulation
    cout << "\nReady to test strategy 1 (run 10000 times):" << endl;

    for (int i = 0; i < TOTAL_RUNS; i++) {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive)) {
            if (A_alive)
                Aaron_shoots1(B_alive, C_alive);

            if (B_alive && at_least_two_alive(A_alive, B_alive, C_alive))
                Bob_shoots(A_alive, C_alive);

            if (C_alive && at_least_two_alive(A_alive, B_alive, C_alive))
                Charlie_shoots(A_alive, B_alive);
        }

        if (A_alive)
            Aaron_wins1++;
        else if (B_alive)
            Bob_wins1++;
        else
            Charlie_wins1++;
    }

    cout << "Aaron won " << Aaron_wins1 << "/" << TOTAL_RUNS
         << " duels or " << Aaron_wins1 * 100.0 / TOTAL_RUNS << "%" << endl;

    cout << "Bob won " << Bob_wins1 << "/" << TOTAL_RUNS
         << " duels or " << Bob_wins1 * 100.0 / TOTAL_RUNS << "%" << endl;

    cout << "Charlie won " << Charlie_wins1 << "/" << TOTAL_RUNS
         << " duels or " << Charlie_wins1 * 100.0 / TOTAL_RUNS << "%" << endl;

    //Strategy 2 simulation
    cout << "\nReady to test strategy 2 (run 10000 times):" << endl;

    for (int i = 0; i < TOTAL_RUNS; i++) {
        bool A_alive = true;
        bool B_alive = true;
        bool C_alive = true;

        while (at_least_two_alive(A_alive, B_alive, C_alive)) {
            if (A_alive)
                Aaron_shoots2(B_alive, C_alive);

            if (B_alive && at_least_two_alive(A_alive, B_alive, C_alive))
                Bob_shoots(A_alive, C_alive);

            if (C_alive && at_least_two_alive(A_alive, B_alive, C_alive))
                Charlie_shoots(A_alive, B_alive);
        }

        if (A_alive)
            Aaron_wins2++;
        else if (B_alive)
            Bob_wins2++;
        else
            Charlie_wins2++;
    }

    cout << "Aaron won " << Aaron_wins2 << "/" << TOTAL_RUNS
         << " duels or " << Aaron_wins2 * 100.0 / TOTAL_RUNS << "%" << endl;

    cout << "Bob won " << Bob_wins2 << "/" << TOTAL_RUNS
         << " duels or " << Bob_wins2 * 100.0 / TOTAL_RUNS << "%" << endl;

    cout << "Charlie won " << Charlie_wins2 << "/" << TOTAL_RUNS
         << " duels or " << Charlie_wins2 * 100.0 / TOTAL_RUNS << "%" << endl;

    //Compare Aaron's results
    if (Aaron_wins2 > Aaron_wins1)
        cout << "\nStrategy 2 is better than strategy 1." << endl;
    else if (Aaron_wins1 > Aaron_wins2)
        cout << "\nStrategy 1 is better than strategy 2." << endl;
    else
        cout << "\nBoth strategies are equally effective." << endl;

    return 0;
}
