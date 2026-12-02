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
