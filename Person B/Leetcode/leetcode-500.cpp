class Solution {
public:
    vector<string> findWords(vector<string>& words) {
        vector<string> result;
        // hardcoded setup
        unordered_set<char> row_q, row_a, row_z;
        string q = "qwertyuiopQWERTYUIOP";
        string a = "asdfghjklASDFGHJKL";
        string z = "zxcvbnmZXCVBNM";
        for (int i = 0; i < q.length(); i++) 
            row_q.insert(q[i]);
        for (int i = 0; i < a.length(); i++) 
            row_a.insert(a[i]);
        for (int i = 0; i < z.length(); i++) 
            row_z.insert(z[i]);
        
        // parse
        unordered_set<char>* curr_row;
        for (int i = 0; i < words.size(); i++) {
            string word = words[i];
            // words are always valid with 1 letter
            if (word.length() == 1) {
                result.push_back(word);
                continue;
            }

            // identify row
            if (row_q.find(word[0]) != row_q.end()) 
                curr_row = &row_q;
            else if (row_a.find(word[0]) != row_a.end()) 
                curr_row = &row_a;
            else 
                curr_row = &row_z;     
            
            // iterate the rest
            bool valid = true;
            for (int j = 1; j < word.size(); j++) {
                if (curr_row->find(word[j]) == curr_row->end()) {
                    valid = false;
                    break; // break inner loop
                }
            }

            if (valid) {
                result.push_back(word);
            }
        }
        
        return result;
        
        
    }

};