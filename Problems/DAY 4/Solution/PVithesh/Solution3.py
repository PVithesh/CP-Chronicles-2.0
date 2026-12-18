# Problem: Codeforces 1978D - Elections (Day 4, Problem 3)
# Link: https://codeforces.com/problemset/problem/1978/D
#
# Approach:
# - Let M = max(a). With 0 exclusions, candidate 1 (0-based index 0) receives
#   a[0] + c votes and wins any tie, so candidate 1 wins with 0 exclusions if
#   a[0] + c >= M; otherwise, the earliest candidate achieving M wins with 0
#   exclusions. Call this initial winner w0 (answer = 0 for w0).
# - For any other candidate i != w0, leaving any candidate j < i in the race
#   routes all undecided votes to the smallest remaining index < i, who then
#   has at least as many votes as i (or strictly more if M lies after i).
#   Hence all i candidates before index i must be excluded (i exclusions).
# - Once candidates 0..i-1 are excluded, candidate i is the smallest remaining
#   index and collects pref[i] + c votes (where pref[i] = sum(a[0..i])).
#   Since i has a smaller index than every remaining candidate j > i, i wins
#   on ties as well, so i exclusions suffice iff pref[i] + c >= M.
# - Otherwise (pref[i] + c < M), additionally excluding one candidate with M
#   votes gives candidate i pref[i] + c + M >= M votes, guaranteeing victory
#   in i + 1 exclusions.
#
# Time Complexity: O(n) per test case, O(sum of n) overall.
# Space Complexity: O(n) to store the vote counts and output answers.

import sys


def solve() -> None:
    data = sys.stdin.buffer.read().split()
    if not data:
        return

    t = int(data[0])
    pos = 1
    out = []

    for _ in range(t):
        n = int(data[pos])
        c = int(data[pos + 1])
        pos += 2

        a = [int(x) for x in data[pos : pos + n]]
        pos += n

        max_votes = max(a)
        w0 = 0 if a[0] + c >= max_votes else a.index(max_votes)

        pref = 0
        ans = []
        for i, votes in enumerate(a):
            pref += votes
            if i == w0:
                ans.append("0")
            elif pref + c >= max_votes:
                ans.append(str(i))
            else:
                ans.append(str(i + 1))

        out.append(" ".join(ans))

    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    solve()
