#include "bridge.hpp"
#include "city.hpp"
#include "witness.hpp"
#include "discharge.hpp"
float drive(float x){
    float h=x*4.f;
    return (floorf(h)+1.f-expf(-frac(h)*5.4f))*.25f;
}
#include "district.hpp"
#include "shots.hpp"
#include "gale.hpp"
#include "conductors.hpp"
#include "vortex.hpp"
#include "afterstorm.hpp"
void stageFrame(){
    editAge=editId=travel=rig=0;
    if(b<17)prologue();
    else if(b<32)montage(firstList,0);
    else if(b<49)canal(max(0.f,b-33));
    else if(b<65)windCity(b-49);
    else if(b<77)skyfall(b-65);
    else if(b<81)threshold();
    else if(b<85)turbulent(b-81);
    else if(b<97)montage(crestList,1);
    else if(b<105)collapse(b-97);
    else if(t<156)lull();
    else if(b<129)adrift(b<118?4*sat((t-156.f)/6.84f):b-114);
    else if(b<145)montage(echoList,2);
    else if(b<157)ascent(b-145);
    else coda();
}
