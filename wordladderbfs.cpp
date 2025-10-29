#include <iostream>
#include <queue>
#include <unordered_set>
#include <string>
using namespace std;

int wordLadderLength(string beginWord, string endWord, unordered_set<string> &dict) {
    queue<pair<string, int>> q;
    q.push(make_pair(beginWord, 1));

    // remove beginWord if it exists (no need to revisit)
    dict.erase(beginWord);

    while (!q.empty()) {
        pair<string, int> front = q.front();
        q.pop();

        string word = front.first;
        int steps = front.second;

        if (word == endWord)
            return steps;

        for (int i = 0; i < word.length(); i++) {
            string temp = word;
            for (char c = 'a'; c <= 'z'; c++) {
                temp[i] = c;

                // skip same word or word not in dict
                if (temp == word || !dict.count(temp))
                    continue;

                // add to queue and remove from dict
                q.push(make_pair(temp, steps + 1));
                cout<<temp<<" ";
                dict.erase(temp);
            }
        }
    }
    return 0;
}

int main() {
    string beginWord, endWord;
    int n;
    cout << "Enter start word: ";
    cin >> beginWord;
    cout << "Enter end word: ";
    cin >> endWord;

    cout << "Enter number of words in dictionary: ";
    cin >> n;

    unordered_set<string> dict;
    cout << "Enter dictionary words:\n";
    for (int i = 0; i < n; i++) {
        string w;
        cin >> w;
        dict.insert(w);
    }

    int result = wordLadderLength(beginWord, endWord, dict);
    if (result == 0)
        cout << "\nNo transformation found!\n";
    else
        cout << "\nShortest transformation length: " << result << "\n";

    return 0;
}
