#include <vector>
#include <iostream>
#define pb push_back
#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <cmath>
#include <memory>
int WIDTH=1000;
int HEIGHT=1000;
float GRAVITY=1;
int raodenoba=100;
struct nawilaki{
   Vector2 pos,vel,acc;
   float radius,mass;
   Color color;
   bool active=true;
    void draw(){
    if(active){
     DrawCircleV(pos,radius,color);
    }
   }
    virtual void apply_vel(){
      if(active){
        pos=Vector2Add(pos,vel);
      }
   }
   virtual ~nawilaki(){}
};
struct Sun:public nawilaki{
    void apply_vel() override{
    };
};
void apply_grav(nawilaki &a,nawilaki &b){
    //f=g*m1*m2/r*r
    if(!a.active || !b.active){
        return;
    }
    Vector2 dir=Vector2Subtract(b.pos,a.pos); 
    float dist=Vector2LengthSqr(dir);
     if(dist<100.0f){
        dist+=100.0f;
    }
    float FORCE=GRAVITY*a.mass*b.mass/dist;
   
    Vector2 force=Vector2Scale(Vector2Normalize(dir),FORCE);
    Vector2 accelaration=Vector2Scale(force,1.0f/a.mass);
    a.vel=Vector2Add(a.vel,accelaration);
    
}
bool is_colliding(nawilaki &a,nawilaki &b){
    return CheckCollisionCircles(a.pos,a.radius,b.pos,b.radius);
    
}
void combine(nawilaki &a,nawilaki &b){
    nawilaki* didi=nullptr;
    nawilaki* patara=nullptr;
    if(a.radius>=b.radius){
      didi=&a;
      patara=&b;
    }
    else{
       didi=&b;
       patara=&a;
    }
    Vector2 m1=Vector2Scale(a.vel,a.mass);
    Vector2 m2=Vector2Scale(b.vel,b.mass);
    didi->mass=a.mass+b.mass;
    float new_radius=sqrtf((a.radius*a.radius)+(b.radius*b.radius));
    didi->vel=Vector2Scale(Vector2Add(m1,m2),1.0f/didi->mass);
    didi->radius=new_radius;
    patara->active=false;
}

int main(){
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(WIDTH,HEIGHT,"Planets");
    SetWindowPosition(100, 100);
    SetTargetFPS(60);
    
    std::vector<std::unique_ptr<nawilaki>> particles;
    for(int i=0;i<raodenoba;i++){
        auto p=std::make_unique<nawilaki> ();
        p->pos={(float)GetRandomValue(0,WIDTH), (float)GetRandomValue(0,HEIGHT)};
        p->vel={(float)GetRandomValue(-1,1), (float)GetRandomValue(-1,1)};
        p->mass=1.0f;
        p->radius=2.0f;
        p->color=RED;
        particles.pb(std::move(p));
       
    }
    auto s=std::make_unique<Sun>();
    s->pos = {(float)(WIDTH/2), (float)(HEIGHT/2)};
    s->mass=500.0f;
    s->radius=20.0f;
    s->color=YELLOW;
    particles.pb(std::move(s));

    while(!WindowShouldClose()){
        for(int i=0;i<particles.size();++i){
            if (!particles[i]->active) continue;
            for(int j=i+1;j<particles.size();++j){
                if(is_colliding(*particles[i],*particles[j])){
                   combine(*particles[i],*particles[j]);
                   if (!particles[i]->active) break; 
                }
                else{
                   apply_grav(*particles[i],*particles[j]);
                     apply_grav(*particles[j],*particles[i]);
                }
            }
        }
        for(auto& particle:particles){
             particle->apply_vel();
        }
        particles.erase(
            std::remove_if(particles.begin(), particles.end(), 
                [](const std::unique_ptr<nawilaki>& p) { return !p->active; }), 
            particles.end()
        );
        BeginDrawing();
        ClearBackground(BLACK);
        DrawFPS(0,0);
        for(auto& particle:particles){
             particle->draw();
             particle->apply_vel();
        }
        EndDrawing();
    }
  CloseWindow();

}