class Solution {
public:
    int flipLights(int n, int presses) {
        int len = min(n, 6);  // modifies the x-th light also modifies the (x+6)-th light.
        string state(n, '0');

        unordered_set<string> s;
        s.insert(state);

        for (int p=0; p<presses; p++) {
            unordered_set<string> nxtS;
            for (auto &ss:s) {
                for (int op=1; op<=4; op++) {
                    string curr = ss;
                    for (int i=0; i<curr.size(); i++) {
                        int idx = i+1;
                        if (op == 1) {
                            curr[i] = '0' + '1' - curr[i];
                        } else if (op == 2) {
                            if (idx%2 == 0) {
                                curr[i] = '0' + '1' - curr[i];
                            }
                        } else if (op == 3) {
                            if (idx%2 == 1) {
                                curr[i] = '0' + '1' - curr[i];
                            }
                        } else {
                            if ((idx-1)%3 == 0) {
                                curr[i] = '0' + '1' - curr[i];
                            }
                        }
                    }
                    nxtS.insert(curr);
                }
            }
            s = nxtS;
        }

        return s.size();
    }
};