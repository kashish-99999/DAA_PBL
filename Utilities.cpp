#include "Utilities.h"
#include <cctype>

bool isStrongPassword(string pass) {
    bool hasUpper=false, hasLower=false, hasDigit=false, hasSpecial=false;
    for(char c:pass){
        if(isupper(c)) hasUpper=true;
        else if(islower(c)) hasLower=true;
        else if(isdigit(c)) hasDigit=true;
        else hasSpecial=true;
    }
    return pass.size()>=8 && hasUpper && hasLower && hasDigit && hasSpecial;
}
