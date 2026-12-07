
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size(), cnt = 0, lastInd = -1;

        for (int i = 0; i < n; i++) {

            if (hamsters[i] == 'H') {

                // Case 1: Current hamster is already fed
                if (i - 1 >= 0 && i - 1 == lastInd)
                    continue;

                // Case 2: Prefer placing bucket on the right
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    lastInd = i + 1;
                    cnt++;
                }

                // Case 3: Otherwise, place bucket on the left
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    lastInd = i - 1;
                    cnt++;
                }

                // Case 4: No valid position available
                else {
                    return -1;
                }
            }
        }

        return cnt;
    }
};