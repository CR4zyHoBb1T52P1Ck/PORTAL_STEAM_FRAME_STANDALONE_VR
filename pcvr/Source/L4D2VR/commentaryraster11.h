#pragma once
#include "commentary11.h"
#include <vector>
#include <cstdio>
#include <cctype>
namespace Commentary11 {
constexpr int Width=512,Height=112;
inline uint32_t Color(unsigned r,unsigned g,unsigned b,unsigned a=255){return (a<<24)|(b<<16)|(g<<8)|r;}
inline const unsigned char* Glyph(char c) {
 static const char letters[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789:/-.? ";
 static const unsigned char glyphs[][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
 {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},{7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
 {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
 {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
 {14,17,17,14,17,17,14},{14,17,17,15,1,1,14},
 {0,4,4,0,4,4,0},{1,2,2,4,8,8,16},{0,0,0,31,0,0,0},{0,0,0,0,0,12,12},
 {14,17,1,2,4,0,4},{0,0,0,0,0,0,0}};
 c=char(std::toupper(static_cast<unsigned char>(c)));const char* at=strchr(letters,c);
 return glyphs[at?size_t(at-letters):40];
}
inline std::vector<uint32_t> Pixels(const Sample& s) {
 if(!s.known||!s.active||s.finished)return {};
 std::vector<uint32_t> out(Width*Height,Color(11,20,27,238));
 auto rect=[&](int l,int t,int r,int b,uint32_t color){for(int y=std::max(0,t);y<std::min(Height,b);++y)for(int x=std::max(0,l);x<std::min(Width,r);++x)out[y*Width+x]=color;};
 auto text=[&](int x,int y,const char* value,uint32_t color){for(size_t i=0;value[i]&&i<40&&x+10<Width-12;++i,x+=12){const auto* glyph=Glyph(value[i]);for(int row=0;row<7;++row)for(int col=0;col<5;++col)if(glyph[row]&(1<<(4-col)))rect(x+col*2,y+row*2,x+col*2+2,y+row*2+2,color);}};
 rect(0,0,Width,3,Color(71,188,255));
 char title[96]{};std::snprintf(title,sizeof(title),"COMMENTARY %s",s.node);text(16,10,title,Color(104,207,255));
 text(16,33,s.speaker[0]?s.speaker:"AUDIO PLAYBACK",Color(239,245,250));
 char time[96]{};std::snprintf(time,sizeof(time),"%d:%02d / %d:%02d   %d:%02d REMAINING",s.elapsed/60,s.elapsed%60,s.total/60,s.total%60,s.remaining/60,s.remaining%60);text(16,59,time,Color(232,241,248));
 rect(16,87,Width-16,101,Color(43,62,75));rect(16,87,16+int((Width-32)*std::clamp(s.fraction,0.f,1.f)),101,Color(72,185,249));
 return out;
}
}
