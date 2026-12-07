class Solution {
public:
    int minimumBuckets(string hamsters) {
        int N = hamsters.size(), Hcount = 0;
        
        for (int i=0; i<N; i++) {
            if (hamsters[i] == 'H') {
                Hcount++;
                if (i < N-1 && hamsters[i+1] == '.') {
                    continue;
                }
                if (i > 0 && hamsters[i-1] == '.') {
                    continue;
                }
                return -1;
            }
        }

        // find patterns like H.H.H.H , and minus (count of H in this pattern)/2
        int idx = 0;
        while (idx < N) {
            if (hamsters[idx] == 'H') {
                int patternH = 0;
                while (idx + 2 < N  && hamsters[idx+1] == '.' && hamsters[idx+2] == 'H') {
                    patternH++;
                    idx += 2;
                }
                if (patternH > 0) {
                    Hcount -= (patternH+1)/2;
                }
            }
            idx++;
        }

        return Hcount;
    }
};


// Better
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int N = hamsters.size(), idx = 0, res = 0;

        while (idx < N) {
            if (hamsters[idx] == 'H') {
                if (idx + 1 < N && hamsters[idx] == 'H' && hamsters[idx+1] == '.') {
                    res++;
                    idx += 3;
                } else if (idx > 0 && hamsters[idx] == 'H' && hamsters[idx-1] == '.') {
                    res++;
                    idx++;
                } else {
                    return -1;
                }
            } else {
                idx++;
            }

        }

        return res;
    }
};