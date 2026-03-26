#include <iostream>
const unsigned char Invis = 0b00000001; 
const unsigned char Silence = 0b00000010; 
const unsigned char IS = 0b00000100;  
const unsigned char RadioMute = 0b00001000; 
const unsigned char PowerSaving = 0b00010000; 
void changeState(unsigned char& state, int num) {
    switch(num) {
        case 1: state ^= Invis; break;
        case 2: state ^= Silence; break;
        case 3: state ^= IS; break;
        case 4: state ^= RadioMute; break;
        case 5: state ^= PowerSaving; break;
    }
}
bool checkState(unsigned char state, int num) {
    switch(num) {
        case 1: return state & Invis;
        case 2: return state & Silence;
        case 3: return state & IS;
        case 4: return state & RadioMute;
        case 5: return state & PowerSaving;
        default: return false;
    }
}
int countActive(unsigned char state) {
    int count = 0;
    if (state & Invis) count++;
    if (state & Silence) count++;
    if (state & IS) count++;
    if (state & RadioMute) count++;
    if (state & PowerSaving) count++;
    return count;
}
bool detectStatus(unsigned char state) {
    int conditions = 0;
    
    //Invis выкл + IS вкл (обнаруживают по движению)
    if (!(state & Invis) && (state & IS)) conditions++;
    
    //RadioMute выкл + count > 2 (радиосигналы)
    if (!(state & RadioMute) && countActive(state) > 2) conditions++;
    
    //Silence выкл + PowerSaving вкл (шум от энергосбережения)
    if (!(state & Silence) && (state & PowerSaving)) conditions++;
    
    return conditions >= 2;
}
int main() {
    unsigned char suit = 0;

    //исходные вызовы
    //changeState(suit, 1);  // suit = 00000001 (Invis вкл)
    changeState(suit, 5); 
    bool a = checkState(suit, 1);  // true
    bool b = checkState(suit, 2);  //true / false 
    
    changeState(suit, 4);  // suit = 00001001 (RadioMute вкл)
    
    //countActive
    int activeCount1 = countActive(suit);  // 2
    
    //Первое обнаружение
    bool detected1 = detectStatus(suit);  // false (<2 условий)
    // активируем IS для условия обнаружения
    changeState(suit, 3);  // suit = 00001101 (IS вкл)
    
    //countActive после изменений
    int activeCount2 = countActive(suit);  // 3
    
    //Второе обнаружение 
    bool detected2 = detectStatus(suit);  // false (условие 1 + 2)
    
    return 0;
}
