class Solution {
public:
    string replaceDigits(string s) {
        string snew;

        for(int i=0; i<=s.size()-1; i++){
            if(i%2==0) snew+=s[i];
            else{
                char alp = s[i-1]+(s[i]-'0');
                snew+=alp; 
            }
        }
        return snew;
    }
};