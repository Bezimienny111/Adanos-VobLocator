#pragma once

#include "Hud.h"

namespace adanos {
inline void itemSlot(Gdiplus::Graphics& g,int x,int y,int side,BYTE alpha) {
    using namespace Gdiplus;
    int half=side/2+5, left=x-half, top=y-half, right=x+half, bottom=y+half;
    SolidBrush fill(Color(alpha,26,13,9));
    g.FillRectangle(&fill,left,top,2*half,2*half);
    Pen shadow(Color(alpha,12,9,7),2),light(Color(alpha,244,218,162),2);
    Pen bronze(Color(alpha,140,109,66),2),inset(Color(alpha,74,55,35));
    g.DrawRectangle(&shadow,left-1,top-1,2*half+2,2*half+2);
    g.DrawRectangle(&bronze,left+1,top+1,2*half-2,2*half-2);
    g.DrawLine(&light,left+1,top+1,right-1,top+1);
    g.DrawLine(&light,left+1,top+1,left+1,bottom-1);
    g.DrawRectangle(&inset,left+3,top+3,2*half-6,2*half-6);
}

inline int aboveItemY(int top,int height,int half,bool distance) {
    // Leave room between the icon and the game's own focus label.
    int gap=std::clamp(height/30,24,60)+(distance ? 18 : 0);
    return std::max(half+2,top-gap-half);
}
void Hud::marker(Gdiplus::Graphics& g,const Marker& m,int x,int y,int size,bool framed,bool images,BYTE alpha) {
    using namespace Gdiplus;
    // A small number of fade levels keeps moving objects from filling the cache.
    if (!framed) alpha=BYTE(std::min(255,(alpha+2)/4*4));
    const auto& style=styles[m.category];
    bool image=images && !m.icon.empty() && scenery.tiles.contains(m.icon);
    SpriteKey key{m.category,image ? m.icon : "",size,framed,alpha};
    const int half=size/2+10;
    auto it=sprites.find(key);
    if (it==sprites.end()) {
        if (sprites.size()>=512) sprites.clear();
        auto sprite=std::make_unique<Bitmap>(half*2,half*2,PixelFormat32bppPARGB);
        Graphics paint(sprite.get());
        paint.Clear(Color(0,0,0,0));
        paint.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
        if (framed) itemSlot(paint,half,half,size,alpha);
        if (!image || !atlas.draw(paint,m.icon,Rect(10,10,size,size),alpha))
            label(paint,*icons,half,half,style.color,style.glyph,alpha);
        else if (isChest(m.category)) chestFrame(paint,m.category,half,half,size,alpha);
        it=sprites.emplace(std::move(key),std::move(sprite)).first;
    }
    g.DrawImage(it->second.get(),x-half,y-half,half*2,half*2);
}
void Hud::drawLocator(Frame& frame) {
    auto& [hud,g,world,options,camera,current,count]=frame;
    if (iconSize!=options[Size]) {
        iconSize=options[Size];
        icons=std::make_unique<Gdiplus::Font>(L"Segoe UI Symbol",float(iconSize),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);
    }
    const auto eye=camera->eye();
    const float range=options[Range]*.01f;
    for (const auto* group:{&world.people,&world.items}) {
        for (const auto& m:*group) {
            if (!options[Filters+int(m.category)] || (m.used && options[UsedWheels]) ||
                (m.empty && options[m.category==Corpse ? Empty : EmptyChests])) continue;
            const float d2=(m.position-eye).squared();
            if (!(d2<range*range)) continue;
            auto point=m.position;
            if (m.category<Interactive) point.y+=isLoose(m.category) ? .18f : .85f;
            int x,y;
            if (!camera->project(point,width,height,x,y)) continue;
            const float distance=std::sqrt(d2);
            if (options[Hero] && world.player && behindPerson(eye,point,*world.player)) continue;
            if (options[Characters] && std::any_of(world.blockers.begin(),world.blockers.end(),
                [&](const Vec3& feet){return size_t(&feet-world.blockers.data())!=m.blocker &&
                    behindPerson(eye,point,feet);})) continue;
            if (options[Buildings] && scenery.blocked(eye,point,distance)) continue;
            bool framed=options.framed(m.category);
            const BYTE alpha=iconAlpha(options[Opacity],framed ? 0.f : distance,range);
            int size=int(iconSize)+4;
            int half=size/2+(framed ? 5 : 0);
            // Occlusion always uses the object, independent of the icon's screen offset.
            if (options[AboveItem] && m.category<Interactive) {
                auto tip=m.position;
                tip.y+=m.rise;
                int tx,ty;
                if (camera->project(tip,width,height,tx,ty)) {
                    x=tx;
                    y=std::min(y,ty);
                }
                y=aboveItemY(y,height,half,options[Distance]!=0);
            }
            marker(g,m,x,y,size,framed,options[Images]!=0,alpha);
            if (options[Distance]) {
                wchar_t text[24];
                swprintf_s(text,L"%.0f m",distance);
                label(g,labels,x,y+half+8,RGB(249,249,249),text,alpha);
            }
            int margin=half+12;
            RECT bounds{x-margin,y-margin,x+margin+1,y+margin+(options[Distance] ? 18 : 1)};
            UnionRect(&current,&current,&bounds);
            ++count;
        }
    }
}
} // namespace adanos
