#include "Ark.h"
#include <cassert>
#include <iostream>
#include <sstream>
#include <vector>
#include <string>

void care(Ark& ark) {
    for (Health health : {Health::Critical, Health::Sick})
        for (int i = 0; i < ark.population(); i++)
            if (ark.animalAt(i).getHealth() == health)
                while (ark.animalAt(i).getHealth() != Health::Healthy && ark.treatAnimal(i)) {}
    while (ark.getFood() + 40 < ark.population() + 20 && ark.getMedicine() > 3 && ark.tradeMedicineForFood()) {}
}
std::string snapshot(const Ark& ark) { std::ostringstream out; assert(ark.save(out)); return out.str(); }
std::string fixture(const std::string& meta, const std::vector<std::string>& animals, unsigned seed) {
    Ark base(seed); std::string data = snapshot(base); std::istringstream original(data);
    std::string line; for(int i=0;i<15;i++) std::getline(original,line);
    std::ostringstream out; out << "NOAHS_ARK_V1\n" << meta << '\n' << animals.size() << '\n';
    for (const auto& a:animals) out << a << '\n';
    out << original.rdbuf(); return out.str();
}
std::vector<std::string> pairs(int age) {
    std::vector<std::string> result;
    for(const auto& s:Ark::speciesList()) for(int female=0;female<=1;female++)
        result.push_back(s+" "+std::to_string(female)+" "+std::to_string(age)+" 0");
    return result;
}
void loadFixture(Ark& ark,const std::string& meta,const std::vector<std::string>& animals,unsigned seed) {
    std::istringstream in(fixture(meta,animals,seed)); assert(ark.load(in));
}
int main() {
    Ark ark(42); assert(ark.population()==12 && ark.getMonth()==0);
    for(const auto& s:Ark::speciesList()) { auto c=ark.countSpecies(s); assert(c.males==1 && c.females==1); }
    for(int i=0;i<12;i++) assert(ark.animalAt(i).getAge()==0 && ark.animalAt(i).getHealth()==Health::Healthy);
    std::cout<<"PASS initialization\n";
    for(auto s:Ark::speciesList()) { auto a=createAnimal(s,true); int interval=(s=="cat"||s=="dog")?12:(s=="eagle"||s=="parakeet")?9:6;
        assert(a->reproductionInterval()==interval && !a->canGiveBirth()); for(int i=1;i<=interval;i++){a->ageOneMonth(); assert(a->canGiveBirth()==(i==interval));} }
    std::cout<<"PASS all six species reproduction intervals\n";
    for(int month=1;month<=12;month++) {care(ark); ark.advanceMonth(); assert(ark.getMonth()==month && ark.status()==GameStatus::Playing); if(month==6 || month==9 || month==12) {int newborns=0;for(int i=0;i<ark.population();i++) if(ark.animalAt(i).getAge()==0) newborns++; assert(newborns>=2); if(month==6||month==9) assert(newborns==2);}}
    std::cout<<"PASS monthly aging and births at 6, 9, 12\n";
    std::string state=snapshot(ark); Ark loaded(10); std::istringstream in(state); assert(loaded.load(in) && snapshot(loaded)==state);
    ark.advanceMonth();loaded.advanceMonth();assert(snapshot(ark)==snapshot(loaded));
    std::string before=snapshot(loaded);std::istringstream bad("invalid");assert(!loaded.load(bad)&&snapshot(loaded)==before);
    std::cout<<"PASS save round trip, RNG continuity, invalid save isolation\n";
    auto a=pairs(11); for(int i=0;i<37;i++) a.push_back("cat 0 0 0");
    loadFixture(ark,"11 150 12 37 0 0",a,8); ark.advanceMonth(); assert(ark.population()==50 && ark.getBlockedBirths()>=1);
    std::cout<<"PASS capacity 49 -> 50, excess births blocked\n";
    a=pairs(1);a.erase(a.begin());loadFixture(ark,"1 100 8 0 1 0",a,1);assert(ark.status()==GameStatus::Lost && ark.lossReason().find("cannot reproduce")!=std::string::npos); ark.advanceMonth();assert(ark.getMonth()==1);
    a.erase(a.begin());loadFixture(ark,"1 100 8 0 2 0",a,1);assert(ark.status()==GameStatus::Lost && ark.lossReason().find("extinct")!=std::string::npos);
    std::cout<<"PASS both loss conditions and terminal lock\n";
    before = snapshot(ark);
    std::istringstream invalidInitial(fixture("0 100 8 0 2 0", a, 1));
    assert(!ark.load(invalidInitial) && snapshot(ark) == before);
    a = pairs(0); a[0] = "cat 0 0 1";
    std::istringstream sickInitial(fixture("0 100 8 0 0 0", a, 1));
    assert(!ark.load(sickInitial) && snapshot(ark) == before);
    assert(createAnimal("cat", true, 1)->description().find("1 month old") != std::string::npos);
    std::cout<<"PASS initial-state integrity and singular age\n";
    a=pairs(3);a[0]="cat 0 3 2";loadFixture(ark,"3 100 8 0 0 0",a,1);assert(ark.treatAnimal(0) && ark.animalAt(0).getHealth()==Health::Sick && ark.getMedicine()==7);assert(ark.treatAnimal(0) && ark.animalAt(0).getHealth()==Health::Healthy && ark.getMedicine()==6);assert(!ark.treatAnimal(0));assert(ark.tradeMedicineForFood() && ark.getFood()==110 && ark.getMedicine()==5);
    std::cout<<"PASS treatment and resource trade\n";
    bool foundDeath=false;for(unsigned seed=0;seed<100 && !foundDeath;seed++){a=pairs(5);a[0]="cat 0 5 2";loadFixture(ark,"5 100 8 0 0 0",a,seed);ark.advanceMonth();if(ark.getDeaths()){assert(ark.status()==GameStatus::Lost && ark.getBirths()==0);foundDeath=true;}}assert(foundDeath);
    std::cout<<"PASS death triggers immediate loss before reproduction\n";
    int wins=0, idleWins=0;for(unsigned seed=0;seed<100;seed++){Ark active(seed),idle(seed);while(active.status()==GameStatus::Playing){care(active);active.advanceMonth();assert(active.population()<=50);}while(idle.status()==GameStatus::Playing)idle.advanceMonth();if(active.status()==GameStatus::Won){wins++;assert(active.getMonth()==36);active.advanceMonth();assert(active.getMonth()==36);}if(idle.status()==GameStatus::Won)idleWins++;}assert(wins>0);std::cout<<"PASS victory and balance trials: managed "<<wins<<"/100, unattended "<<idleWins<<"/100\n";
}
