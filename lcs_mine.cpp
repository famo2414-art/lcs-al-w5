#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Function to compute longest common substring using DP
string longestCommonSubstring(const string &s1, const string &s2)
{
  int n = s1.size();
  vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0)); // DP table, (n+1)x(n+1)

  int maxLen = 0;   // Tracks longest substring length
  int endIndex = 0; // 0-based end index in s1 for substring

  // Fill DP table: if chars match, diagonal +1; else 0
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= n; j++)
    {
      if (s1[i - 1] == s2[j - 1])
      {
        dp[i][j] = dp[i - 1][j - 1] + 1;
        if (dp[i][j] > maxLen)
        { // First tie wins (use >= for last, e.g., "BAB")
          maxLen = dp[i][j];
          endIndex = i - 1;
        }
      }
    }
  }

  // Print DP table with labels, matching slide format
  cout << "DP Table:" << endl;
  cout << "   "; // Corner spacer
  for (char c : s2)
  {
    cout << setw(2) << c << " ";
  }
  cout << endl;
  for (int i = 1; i <= n; i++)
  {
    cout << setw(2) << s1[i - 1] << " ";
    for (int j = 1; j <= n; j++)
    {
      cout << setw(2) << dp[i][j] << " ";
    }
    cout << endl;
  }

  // Extract one substring (e.g., "ELLO" for HELLO/CELLO)
  return s1.substr(endIndex - maxLen + 1, maxLen);
}

int main()
{
  string s1, s2;
  cin >> s1 >> s2; // Raw input: two strings, space-separated

  // Optional: Check equal length (assumed equal per specs)
  if (s1.size() != s2.size())
  {
    cout << "Error: Strings must be of equal length." << endl;
    return 1;
  }

  string result = longestCommonSubstring(s1, s2);

  cout << "Longest Common Substring: " << result << endl;
  cout << "Length: " << result.size() << endl;

  return 0;
}
