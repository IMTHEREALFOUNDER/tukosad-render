#include <bits/stdc++.h>
using namespace std;
constexpr int W=1280,H=720;
struct RGB{unsigned char r,g,b;};
RGB frame[H][W];
float Z=1,X=640,Y=360,t,u;int ep,k;
float sat(float v){return min(1.f,max(0.f,v));}
float ease(float v){v=sat(v);return v*v*(3-2*v);}
float pulse(float d){return d<0||d>1?0:sin(3.141593*d);}
constexpr int dark=0x34263c,red=0xff4b37,gold=0xffb52e,green=0x69c626,white=0xfffcf0;
void el(float x,float y,float a,float b,int h,float rot=0,float gloss=.18,float opacity=1){
 x=(x-X)*Z+640;y=(y-Y)*Z+360;a*=Z;b*=Z;
 if(a<.1||b<.1)return;
 float c=cosf(rot),s=sinf(rot),rx=abs(a*c)+abs(b*s),ry=abs(b*c)+abs(a*s),R=h>>16,G=h>>8&255,B=h&255;
 int x0=max(0,int(x-rx-1)),x1=min(W,int(x+rx+2)),y0=max(0,int(y-ry-1)),y1=min(H,int(y+ry+2));
 float ca=c/a,sa=s/a,cb=c/b,sb=s/b;
 for(int i=y0;i<y1;i++){
 float p=(x0-x)*ca+(i-y)*sa,q=(i-y)*cb-(x0-x)*sb;
 for(int j=x0;j<x1;j++,p+=ca,q-=sb){
 float f=1-p*p-q*q;if(f<=0)continue;
 float z=sqrtf(f),nx=p*c-q*s,ny=p*s+q*c;
 float light=.82f+.23f*z-.20f*ny-.11f*nx;
 float dot=max(0.f,.92f*z-.32f*ny-.22f*nx);dot*=dot;dot*=dot;dot*=dot;dot*=dot;
 float v=dot*gloss*160+max(0.f,.47f-z)*max(0.f,.72f-ny)*97;
 float alpha=opacity*min(1.f,f*min(a,b)*.62f);
 if(gloss<0){alpha*=f*f;light=1;v=0;}
 RGB &o=frame[i][j];
 auto mix=[&](float old,float value){return (unsigned char)(old+(min(255.f,value)-old)*alpha);};
 o={mix(o.r,R*light+v),mix(o.g,G*light+v),mix(o.b,B*(.87f*light+.13f)+v+8*(1-z))};
 }}}
void dot(float x,float y,float r,int h){el(x,y,r,r,h);}
void stick(float x,float y,float a,float b,float w,int h){
 float len=hypot(a-x,b-y);int n=int(len/max(1.f,w*.7f))+1;
 for(int i=0;i<=n;i++)dot(x+(a-x)*i/n,y+(b-y)*i/n,w,h);}
void flower(float x,float y,float r,int h){
 for(int i=0;i<7;i++){float d=i*.8976+.14*sin(t+x);el(x+cos(d)*r*.58,y+sin(d)*r*.58,r*.49,r*.32,h,d);}
 dot(x,y,r*.4,gold);}
void env(){
 Z=1;X=640;Y=360;
 for(int i=0;i<H;i++){float f=sat(i/510.f);fill(frame[i],frame[i]+W,RGB{(unsigned char)(89+166*f),(unsigned char)(198+49*f),(unsigned char)(247-44*f)});}
 el(988,118,181,181,0xffef99,0,-1,.74);dot(988,118,68,0xffeb83);
 for(int i=0;i<4;i++){float x=124+i*387+34*sin(t*.18+i),y=100+61*sin(i*7.7);for(int j=-1;j<2;j++)el(x+54*j,y+21*abs(j),69,56-16*abs(j),0xfffdf1);}
 for(int i=-1;i<5;i++)el(i*394+32*cos(t*.27),485+60*sin(i*2),360,229,i%2?0x77c998:0x65bcb3);
 for(int i=-1;i<17;i++){
 float x=i*91+23*sin(t*.41),y=411+43*sin(i*2.7);
 el(x,y,78,84,0x479f68);
 el(x+10,y-27,39,47,0x79bc49,.74);}
 el(640,818,1340,427,0x9ddc4f);
 el(620,585,545,115,0xffd681,0,.05);
 for(int i=0;i<19;i++){float x=i*77-40+6*sin(3*t+i);float y=443+24*sin(i*5);flower(x,y,12+4*(i%3),i%2?0xff94ad:white);}
}

int main(){
 for(int i=0;i<1152;i++){t=i/24.f;env();fwrite(frame,1,sizeof frame,stdout);}
}
