// SPDX-License-Identifier: MPL-2.0
#pragma once
#include "Hud.h"

namespace adanos {
inline ItemOutlinesV1 locatorOutlines{};

// Prefix of a 232-byte visual in the same slot as the WorldInteraction object.
// The matrix includes the centimetre-to-metre conversion.
struct ItemVisual {
    uint8_t reserved[8],model[24],padding[40];
    float matrix[16];
    Vec3 origin() const { return {matrix[12],matrix[13],matrix[14]}; }
    Vec3 transform(Vec3 p) const {
        auto axis=[&](int i) { return Vec3{matrix[i],matrix[i+1],matrix[i+2]}; };
        return origin()+axis(0)*p.x+axis(4)*p.y+axis(8)*p.z;
    }
};
static_assert(offsetof(ItemVisual,matrix)==72 && sizeof(ItemVisual)==136);

class ItemOutline {
    struct Point { float x,y,u,v; };
    std::vector<Point> points;
    std::vector<uint8_t> mask,coverage;
    std::vector<uint32_t> pixels;
    std::vector<uint8_t> occupied;
    static constexpr int cell=IconBatch::cell;
    int scale{},stride{};

    void triangle(Point a,Point b,Point c,const OutlineMesh::Mask* texture) {
        const float ax=b.x-a.x,ay=b.y-a.y,bx=c.x-a.x,by=c.y-a.y;
        const float det=ax*by-ay*bx;
        if (std::abs(det)<.00001f) return;
        const int x0=int(std::min({a.x,b.x,c.x})),x1=int(std::max({a.x,b.x,c.x}));
        const int y0=int(std::min({a.y,b.y,c.y})),y1=int(std::max({a.y,b.y,c.y}));
        for (int y=y0;y<=y1;++y) for (int x=x0;x<=x1;++x) {
            auto& out=mask[y*stride+x];
            if (out) continue;
            const float dx=x+.5f-a.x,dy=y+.5f-a.y;
            const float s=(dx*by-dy*bx)/det,t=(dy*ax-dx*ay)/det;
            if (s<0 || t<0 || s+t>1) continue;
            if (texture) {
                auto coord=[&](float p,float q,float r,unsigned n) {
                    const float uv=p+s*(q-p)+t*(r-p);
                    return std::min(n-1,unsigned((uv-std::floor(uv))*n));
                };
                unsigned u=coord(a.u,b.u,c.u,texture->width),v=coord(a.v,b.v,c.v,texture->height);
                if (texture->alpha[v*texture->width+u]<128) continue;
            }
            out=1;
        }
    }

    // Subtract the silhouette from a soft dilation. The model itself stays transparent.
    bool edge(unsigned opacity) {
        coverage.assign(w*h,0);
        pixels.assign(w*h,0);
        const int columns=(w+cell-1)/cell;
        occupied.assign(columns*((h+cell-1)/cell),0);
        for (int y=2;y<h-2;++y) for (int x=2;x<w-2;++x) {
            int p=(y*stride+x)*scale;
            int n=mask[p];
            if (scale==2) n+=mask[p+1]+mask[p+stride]+mask[p+stride+1];
            coverage[y*w+x]=uint8_t(n*255/(scale*scale));
        }
        // Only silhouette samples can light a neighbouring pixel. Skip solid interiors.
        for (int y=2;y<h-2;++y) for (int x=2;x<w-2;++x) {
            int p=y*w+x;
            const unsigned v=coverage[p];
            if (!v || (coverage[p-1]==255 && coverage[p+1]==255 &&
                       coverage[p-w]==255 && coverage[p+w]==255)) continue;
            for (int j=-1;j<=1;++j) for (int i=-1;i<=1;++i) {
                const int d=j*w+i;
                pixels[p+d]=std::max(pixels[p+d],i && j ? v*9/16 : v*3/4);
                pixels[p+2*d]=std::max(pixels[p+2*d],v/4);
            }
        }
        for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
            int p=y*w+x;
            if (!pixels[p]) continue;
            unsigned a=pixels[p]*(255-coverage[p])*opacity/(255*255);
            pixels[p]=0;
            if (!a) continue;
            pixels[p]=(a<<24)|(a<<16)|((a*205/255)<<8)|(a*80/255);
            occupied[y/cell*columns+x/cell]=1;
        }
        return std::find(occupied.begin(),occupied.end(),1)!=occupied.end();
    }
public:
    int left{},top{},w{},h{};
    const auto& image() const { return pixels; }
    bool project(const OutlineMesh& mesh,const ItemVisual& visual,const Camera& camera,
                 int width,int height,unsigned opacity) {
        points.clear();
        float x0=float(width),x1=0,y0=float(height),y1=0;
        for (auto& part:mesh.parts) for (auto& v:part.vertices) {
            const Vec3 p=visual.transform(v.point);
            const float z=camera.axis(3).dot(p)+camera.m[15];
            if (!(z>.15f)) return false;
            const float x=(1+(camera.axis(0).dot(p)+camera.m[12])/z)*.5f*width;
            const float y=(1-(camera.axis(1).dot(p)+camera.m[13])/z)*.5f*height;
            if (!(x>=-1024 && x<=width+1024 && y>=-1024 && y<=height+1024)) return false;
            x0=std::min(x0,x); x1=std::max(x1,x);
            y0=std::min(y0,y); y1=std::max(y1,y);
            points.push_back({x,y,v.u,v.v});
        }
        if (points.empty() || x1-x0>1024 || y1-y0>1024) return false;
        left=int(std::floor(x0))-3;
        top=int(std::floor(y0))-3;
        w=int(std::ceil(x1))-left+3;
        h=int(std::ceil(y1))-top+3;
        scale=w*h<=65536 ? 2 : 1;
        stride=scale*w;
        mask.assign(stride*h*scale,0);
        for (auto& v:points) {
            v.x=(v.x-left)*scale;
            v.y=(v.y-top)*scale;
        }
        size_t base=0;
        for (auto& part:mesh.parts) {
            const auto& ix=part.indices;
            for (size_t j=0;j<ix.size();j+=3)
                triangle(points[base+ix[j]],points[base+ix[j+1]],points[base+ix[j+2]],part.mask);
            base+=part.vertices.size();
        }
        return edge(opacity);
    }

    bool draw(Frame& frame,const Marker& item,Vec3 anchor,int width,int height,BYTE opacity,
              const Array& visuals,IconBatch* batch) {
        const auto& api=locatorOutlines;
        const auto& world=frame.world;
        if (!api.enabled || !api.lookup || !isLoose(item.category) || item.visualSlot==UINT16_MAX ||
            item.visualSlot>=(visuals.end-visuals.begin)/232) return false;
        ItemVisual v{};
        if (!world.get(visuals.begin+232*item.visualSlot,v) ||
            !((v.origin()-item.position).squared()<.0001f) || v.matrix[15]!=1.f) return false;
        auto name=world.engineString(v.model);
        name.erase(0,name.find_last_of("/\\")+1);
        if (auto end=name.find(':');end!=name.npos) name.resize(end);
        const auto* mesh=api.lookup(api.source,name.c_str(),isPlant(item.category));
        if (!mesh || !project(*mesh,v,*frame.camera,width,height,opacity)) return false;
        // Reuse the icon atlas so Present can follow the latest camera without a full HUD upload.
        const auto tiles=std::count(occupied.begin(),occupied.end(),1);
        float px,py;
        if (batch && batch->icons.size()+tiles<=IconBatch::capacity &&
            frame.camera->project(anchor,width,height,px,py)) {
            int tile=0;
            for (int y=0;y<h;y+=cell) for (int x=0;x<w;x+=cell) {
                if (!occupied[tile++]) continue;
                int slot=int(batch->icons.size());
                int offset=((slot/IconBatch::columns)*IconBatch::stride+slot%IconBatch::columns)*cell;
                for (int j=0;j<std::min(cell,h-y);++j)
                    std::copy_n(&pixels[(y+j)*w+x],std::min(cell,w-x),&batch->atlas[offset+j*IconBatch::stride]);
                batch->icons.push_back({anchor,left+x+cell/2-px,-1.f,top+y+IconBatch::centerY-py});
            }
        } else {
            Gdiplus::Bitmap image(w,h,4*w,PixelFormat32bppPARGB,reinterpret_cast<BYTE*>(pixels.data()));
            if (frame.g.DrawImage(&image,left,top,w,h)!=Gdiplus::Ok) return false;
            RECT bounds{left,top,left+w,top+h};
            UnionRect(&frame.current,&frame.current,&bounds);
        }
        return true;
    }
};
} // namespace adanos
