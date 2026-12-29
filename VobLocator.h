// SPDX-License-Identifier: MPL-2.0
#pragma once

#include "Hud.h"
#include "ItemOutline.h"

namespace adanos {
// A legacy Core does not request the setting and keeps the original artwork.
inline unsigned locatorFrameStyle=0;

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

inline void lightSlot(Gdiplus::Graphics& g,int x,int y,int side,BYTE alpha,Category kind,bool corners) {
    using namespace Gdiplus;
    const int half=side/2+3;
    const COLORREF tint=(kind>=Npc || isChest(kind)) ? styles[kind].color : RGB(232,203,149);
    Pen shadow(Color(BYTE(alpha/2),12,10,8),3);
    Pen line(Color(BYTE(alpha*4/5),GetRValue(tint),GetGValue(tint),GetBValue(tint)));
    if (!corners) {
        SolidBrush fill(Color(BYTE(alpha/4),17,14,12));
        g.FillRectangle(&fill,x-half,y-half,2*half,2*half);
        g.DrawRectangle(&shadow,x-half,y-half,2*half,2*half);
        g.DrawRectangle(&line,x-half,y-half,2*half,2*half);
        return;
    }
    const int span=std::max(4,half/2);
    for (int dx:{-1,1}) for (int dy:{-1,1}) {
        const int u=x+dx*half, v=y+dy*half;
        Point points[]{{u-dx*span,v},{u,v},{u,v-dy*span}};
        g.DrawLines(&shadow,points,3);
        g.DrawLines(&line,points,3);
    }
}

inline int iconGap(int height,int half,bool distance) {
    // Leave room between the icon and the game's own focus label.
    return std::clamp(height/30,24,60)+(distance ? 18 : 0)+half;
}
inline int aboveItemY(int top,int height,int half,bool distance) {
    return std::max(half+2,top-iconGap(height,half,distance));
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
        const bool chest=isChest(m.category);
        if (locatorFrameStyle && (framed || chest))
            lightSlot(paint,half,half,size,alpha,m.category,locatorFrameStyle==2);
        else if (framed) itemSlot(paint,half,half,size,alpha);
        if (!image || !atlas.draw(paint,m.icon,Rect(10,10,size,size),alpha))
            label(paint,*icons,half,half,style.color,style.glyph,alpha);
        if (chest && !locatorFrameStyle) chestFrame(paint,m.category,half,half,size,alpha);
        it=sprites.emplace(std::move(key),std::move(sprite)).first;
    }
    g.DrawImage(it->second.get(),x-half,y-half,half*2,half*2);
}
void Hud::drawLocator(Frame& frame,bool late) {
    auto& [hud,g,world,options,camera,current,count]=frame;
    // The HUD worker owns a single sprite cache shared by both projection modes.
    static thread_local unsigned cachedStyle=0;
    if (cachedStyle!=locatorFrameStyle) {
        sprites.clear();
        cachedStyle=locatorFrameStyle;
    }
    if (iconSize!=options[Size]) {
        iconSize=options[Size];
        icons=std::make_unique<Gdiplus::Font>(L"Segoe UI Symbol",float(iconSize),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);
    }
    const auto eye=camera->eye();
    const float range=options[Range]*.01f;
    auto* batch=late && output && options[CameraSync] ? &output->staging : nullptr;
    std::unique_ptr<Gdiplus::Bitmap> sheet;
    std::unique_ptr<Gdiplus::Graphics> paint;
    static thread_local ItemOutline outline;
    Interactions table{};
    const bool contours=locatorOutlines.enabled && locatorOutlines.lookup && !world.items.empty() &&
        world.get(world.address.objects,table) && table.valid();
    const int limit=contours ? IconBatch::capacity :
        int(std::min<size_t>(IconBatch::capacity,world.items.size()+world.people.size()));
    if (batch && limit) {
        batch->view=world.address.view;
        batch->poses=world.address.app ? world.address.app+profile::app::poses : 0;
        batch->camera=*camera;
        const int sheetHeight=IconBatch::rows(limit);
        batch->atlas.resize(IconBatch::stride*sheetHeight);
        sheet=std::make_unique<Gdiplus::Bitmap>(IconBatch::stride,sheetHeight,IconBatch::stride*4,
            PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(batch->atlas.data()));
        paint=std::make_unique<Gdiplus::Graphics>(sheet.get());
        if (paint->GetLastStatus()!=Gdiplus::Ok) batch=nullptr;
        else paint->SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);
    }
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
            if (contours && group==&world.items && outline.draw(frame,m,point,width,height,alpha,table.visuals,batch)) {
                ++count;
                continue;
            }
            int size=int(iconSize)+4;
            int half=size/2;
            if (framed || (isChest(m.category) && locatorFrameStyle)) half+=locatorFrameStyle ? 3 : 5;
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
            const bool deferred=batch && batch->icons.size()<size_t(limit);
            if (deferred) {
                WorldIcon icon{point};
                if (options[AboveItem] && m.category<Interactive) {
                    icon.rise=m.position.y+m.rise-point.y;
                    icon.gap=float(iconGap(height,half,options[Distance]!=0));
                    icon.minimum=float(half+2);
                }
                if (group==&world.people) {
                    const auto i=size_t(&m-group->data());
                    if (i<world.personPoses.size()) {
                        const auto& pose=world.personPoses[i];
                        icon.pose=pose.slot;
                        icon.id=pose.id;
                        icon.dead=pose.dead;
                        icon.center=pose.center;
                    }
                }
                const int index=int(batch->icons.size());
                x=index%IconBatch::columns*IconBatch::cell+IconBatch::cell/2;
                y=index/IconBatch::columns*IconBatch::cell+IconBatch::centerY;
                batch->icons.push_back(icon);
            }
            auto& canvas=deferred ? *paint : g;
            marker(canvas,m,x,y,size,framed,options[Images]!=0,alpha);
            if (options[Distance]) {
                wchar_t text[24];
                swprintf_s(text,L"%.0f m",distance);
                label(canvas,labels,x,y+half+8,RGB(249,249,249),text,alpha);
            }
            ++count;
            if (deferred) continue;
            int margin=half+12;
            RECT bounds{x-margin,y-margin,x+margin+1,y+margin+(options[Distance] ? 18 : 1)};
            UnionRect(&current,&current,&bounds);
        }
    }
}
} // namespace adanos
