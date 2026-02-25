#include<iostream>
#include<vector>
#include<climits>

using namespace std;

// Static global variable for maximum unsigned int value
static const unsigned int MAX_VAL = ~0u;


// Gale-Shapley Algorithm for Stable Marriage Problem
class GaleShapley {
private:
    unsigned int n;  // Number of men and women
    vector<vector<unsigned int>> menPreference;      // men[i] = preference list of man i
    vector<vector<unsigned int>> womenPreference;    // women[i] = preference list of woman i
    vector<unsigned int> menPartner;                 // menPartner[i] = partner of man i (UINT_MAX if free)
    vector<unsigned int> womenPartner;               // womenPartner[i] = partner of woman i (UINT_MAX if free)
    vector<vector<unsigned int>> womenRank;          // womenRank[i][j] = rank of man j in woman i's preference
    
public:
    // Constructor
    explicit GaleShapley(unsigned int size) : n(size) {
        menPartner.assign(static_cast<size_t>(n), MAX_VAL);
        womenPartner.assign(static_cast<size_t>(n), MAX_VAL);
        menPreference.resize(static_cast<size_t>(n));
        womenPreference.resize(static_cast<size_t>(n));
        womenRank.resize(static_cast<size_t>(n));
    }
    
    // Set preference list for man i
    void setManPreference(unsigned int man, vector<unsigned int>& preference) {
        menPreference[man] = preference;
    }
    
    // Set preference list for woman i
    void setWomanPreference(unsigned int woman, vector<unsigned int>& preference) {
        womenPreference[woman] = preference;
        // Build ranking for quick comparison
        womenRank[woman].assign(static_cast<size_t>(n), MAX_VAL);
        size_t rank = 0;
        for (; rank < preference.size(); rank++) {
            womenRank[woman][preference[rank]] = static_cast<unsigned int>(rank);
        }
    }
    
    // Main Gale-Shapley Algorithm
    void solve() {
        vector<unsigned int> next(static_cast<size_t>(n), 0);  // next[index] = next woman to propose to for man index
        vector<bool> freeMen;
        freeMen.assign(static_cast<size_t>(n), true);
        
        int freeCount = static_cast<int>(n);  // Number of free men
        unsigned int index = 0;
        unsigned int man = 0;
        
        // While there exists a free man
        while (freeCount > 0) {
            man = MAX_VAL;
            
            // Find a free man
            for (index = 0; index < n; index++) {
                if (freeMen[index]) {
                    man = index;
                    break;
                }
            }
            
            // If no free man found, exit
            if (man == MAX_VAL) break;
            
            // This man proposes to the next woman in his preference list
            unsigned int woman = menPreference[man][next[man]];
            next[man]++;
            
            // If woman is free, engage them
            if (womenPartner[woman] == MAX_VAL) {
                menPartner[man] = woman;
                womenPartner[woman] = man;
                freeMen[man] = false;
                freeCount--;
            }
            // Woman is not free, check if she prefers the new man
            else {
                int currentPartner = womenPartner[woman];
                // If woman prefers new man over current partner
                if (womenRank[woman][man] < womenRank[woman][currentPartner]) {
                    menPartner[man] = woman;
                    menPartner[currentPartner] = MAX_VAL;
                    womenPartner[woman] = man;
                    freeMen[man] = false;
                    freeMen[currentPartner] = true;
                }
                // Woman rejects new man (man remains free)
            }
        }
    }
    
    // Display matching results
    void displayResults() const {
        cout << "\n=== Gale-Shapley Algorithm Results ===" << endl;
        cout << "Stable Matching:" << endl;
        unsigned int index = 0;
        for (index = 0; index < n; index++) {
            cout << "Man " << index << " <-> Woman " << menPartner[index] << endl;
        }
    }
    
    // Verify if matching is stable
    bool isStable() const {
        cout << "\n=== Stability Check ===" << endl;
        
        unsigned int man = 0;
        unsigned int index = 0;
        for (man = 0; man < n; man++) {
            unsigned int womanPartner = menPartner[man];
            
            // Check all women this man prefers to his current partner
            for (index = 0; index < n; index++) {
                unsigned int woman = menPreference[man][index];
                
                // If this woman is not his current partner
                if (woman != womanPartner) {
                    // Get woman's current partner
                    unsigned int manPartner = womenPartner[woman];
                    
                    // If woman prefers this man to her current partner
                    if (womenRank[woman][man] < womenRank[woman][manPartner]) {
                        cout << "Unstable pair found: Man " << man 
                             << " and Woman " << woman << endl;
                        return false;
                    }
                }
                // If we reached man's current partner in his list, no unstable pair
                if (woman == womanPartner) {
                    break;
                }
            }
        }
        
        cout << "Matching is stable!" << endl;
        return true;
    }
};

int main(int argc, char *argv[])
{
    // ===== Gale-Shapley Algorithm Demo =====
    cout << "=== Gale-Shapley Algorithm (Stable Marriage Problem) ===" << endl;
    
    // Create instance for 4 men and 4 women
    unsigned int n = 4;
    GaleShapley gs(n);
    
    // Set preferences for men
    // Man 0 prefers women in order: 0, 1, 2, 3
    vector<unsigned int> man0 = {0, 1, 2, 3};
    gs.setManPreference(0, man0);
    
    // Man 1 prefers women in order: 1, 0, 3, 2
    vector<unsigned int> man1 = {1, 0, 3, 2};
    gs.setManPreference(1, man1);
    
    // Man 2 prefers women in order: 2, 1, 0, 3
    vector<unsigned int> man2 = {2, 1, 0, 3};
    gs.setManPreference(2, man2);
    
    // Man 3 prefers women in order: 3, 0, 1, 2
    vector<unsigned int> man3 = {3, 0, 1, 2};
    gs.setManPreference(3, man3);
    
    // Set preferences for women
    // Woman 0 prefers men in order: 3, 2, 1, 0
    vector<unsigned int> woman0 = {3, 2, 1, 0};
    gs.setWomanPreference(0, woman0);
    
    // Woman 1 prefers men in order: 2, 3, 0, 1
    vector<unsigned int> woman1 = {2, 3, 0, 1};
    gs.setWomanPreference(1, woman1);
    
    // Woman 2 prefers men in order: 0, 1, 2, 3
    vector<unsigned int> woman2 = {0, 1, 2, 3};
    gs.setWomanPreference(2, woman2);
    
    // Woman 3 prefers men in order: 1, 3, 2, 0
    vector<unsigned int> woman3 = {1, 3, 2, 0};
    gs.setWomanPreference(3, woman3);
    
    cout << "\nMen's Preferences:" << endl;
    unsigned int index = 0;
    for (index = 0; index < n; index++) {
        cout << "Man " << index << ": ";
        if (index == 0) cout << "0 1 2 3" << endl;
        else if (index == 1) cout << "1 0 3 2" << endl;
        else if (index == 2) cout << "2 1 0 3" << endl;
        else cout << "3 0 1 2" << endl;
    }
    
    cout << "\nWomen's Preferences:" << endl;
    cout << "Woman 0: 3 2 1 0" << endl;
    cout << "Woman 1: 2 3 0 1" << endl;
    cout << "Woman 2: 0 1 2 3" << endl;
    cout << "Woman 3: 1 3 2 0" << endl;
    
    // Run Gale-Shapley Algorithm
    cout << "\nRunning Gale-Shapley Algorithm..." << endl;
    gs.solve();
    
    // Display results and verify stability
    gs.displayResults();
    gs.isStable();

    return 0;
}