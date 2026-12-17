#include <iostream>
#include <vector>
#include <climits>

using namespace std;

string expression;
vector<int> path;
int ans = INT_MIN;

/*
    a - f 소문자 알파벳
    + - * 기호만으로 이루어져 있는 문자열

    각 소문자 알파벳에 1 이상 4 이하의 정수 중 적절한 수를 집어넣어
    식의 결과를 최대로 하는 프로그램을 작성하기

    사칙연산에서 연산자의 우선순위는 동일한 것으로 가정
*/

int calc() {
    int sum = path[expression[0] - 'a'];;

     for (int i = 1; i < expression.length(); i++) {
        switch (expression[i]) {
            case '+':
                sum += path[expression[i + 1] - 'a'];
                break;
            case '-':
                sum -= path[expression[i + 1] - 'a'];
                break;
            case '*':
                sum *= path[expression[i + 1] - 'a'];
                break;
        }
    }

    return sum;
}

void dfs(int level) {

    if(level == 6) { // a b c d e f 6개
        ans = max(ans, calc());
        return;
    }
    
    for(int i = 1; i<=4; i++) {
        path.push_back(i);

        dfs(level + 1);

        path.pop_back();
    }
}

int main() {
    cin >> expression;

    dfs(0);

    cout << ans;
    

    return 0;
}
