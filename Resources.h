#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <iostream>
#include <format>
#include <algorithm>
using namespace std;


// before the allegations yes i made the code with assitance from ai at print, sortQuestionsByDifficulty and askQuestion. No bully.
// rest of the code is made by me
// trust
// i wasted 2h of my lifetime on this.
// at least apreciate

enum Difficulty
{
    EASY,
    MEDIUM,
    HARD,
    INSANE
};

struct Question
{
    string question;
    vector<string> answers;
    short correctanswerindex;
    Difficulty difficulty;
};

struct Corecter
{
    int questions;
    int correctQuestions;
    int wrongQuestions;
    float accuracy;
};

template <typename... Args>
void print(string_view formatString, Args&&... args) {
    cout << vformat(formatString, make_format_args(args...)) << endl;
}

template<typename T>
void reverseVector(vector<T>& vec) {
    reverse(vec.begin(), vec.end());
}

string parseDifficultyName(Difficulty diff) {
    if (diff == EASY) {
        return "Easy";
    }
    else if (diff == MEDIUM) {
        return "Medium";
    }
    else if (diff == HARD) {
        return "Hard";
    }
    else {
        return "Insane";
    }
}

short parseDifficultyNumber(Difficulty diff) {
    if (diff == EASY) {
        return 0;
    }
    else if (diff == MEDIUM) {
        return 1;
    }
    else if (diff == HARD) {
        return 2;
    }
    else {
        return 3;
    }
}

void addQuestion(vector<Question>& questions, Question question) {
    questions.push_back(question);
    print("Loaded question {}", questions.size());
};

void sortQuestionsByDifficulty(vector<Question>& questions) {
    print("Ordering...");
    stable_sort(questions.begin(), questions.end(),
        [](const Question& a, const Question& b) {
            return parseDifficultyNumber(a.difficulty) <
                parseDifficultyNumber(b.difficulty);
        }
    );
    print("Ordering done.");
}

void askQuestion(const vector<Question>& questions, int questionindex) {
    if (questionindex < 0 || questionindex >= questions.size()) {
        print("Invalid question index!");
        return;
    }

    const Question& selected = questions[questionindex];

    int answer = 0;

    print("Difficulty: {}.", parseDifficultyName(selected.difficulty));
    print("Question: {}.", selected.question);

    for (size_t i = 0; i < selected.answers.size(); i++) {
        print("Option {}: {}.", i + 1, selected.answers[i]);
    }

    print("Enter your answer:");
    cin >> answer;

    if (answer < 1 || answer > selected.answers.size()) {
        print("Invalid answer!");
        return;
    }

    if (answer - 1 == selected.correctanswerindex) {
        print("Correct!");
    }
    else {
        print("Wrong, correct was {}.", selected.answers[selected.correctanswerindex]);
    }
}