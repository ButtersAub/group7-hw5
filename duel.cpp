#include <cassert> //allows use of assert() for tests
#include <iostream> //allows cout and endl
#include <cstdlib> //rand() for sim shot

using namespace std;
const int AARON_HIT_DENOMINATOR = 3; //aaron hits 1 out of 3 times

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
