"""Build a small original OBJ fixture. Existing output files are kept."""
from math import sin,cos,pi,sqrt
from pathlib import Path
import argparse
p=argparse.ArgumentParser()
p.add_argument("output",type=Path)
p.add_argument("--level",type=int,choices=range(7),default=2)
args=p.parse_args()
V=[]; F=[]
def add(vertices,faces):
    offset=len(V)+1
    V.extend(vertices)
    F.extend(tuple(offset+i for i in face) for face in faces)
def unit(v):
    l=sqrt(sum(x*x for x in v))
    return tuple(x/l for x in v)
def sphere(center,r,level):
    t=(1+sqrt(5))/2
    vertices=list(map(unit,[(-1,t,0),(1,t,0),(-1,-t,0),(1,-t,0),(0,-1,t),(0,1,t),
        (0,-1,-t),(0,1,-t),(t,0,-1),(t,0,1),(-t,0,-1),(-t,0,1)]))
    faces=[(0,11,5),(0,5,1),(0,1,7),(0,7,10),(0,10,11),(1,5,9),(5,11,4),(11,10,2),
        (10,7,6),(7,1,8),(3,9,4),(3,4,2),(3,2,6),(3,6,8),(3,8,9),(4,9,5),
        (2,4,11),(6,2,10),(8,6,7),(9,8,1)]
    for _ in range(level):
        new=[]; cache={}
        def mid(a,b):
            key=tuple(sorted((a,b)))
            if key not in cache:
                cache[key]=len(vertices)
                vertices.append(unit([x+y for x,y in zip(vertices[a],vertices[b])]))
            return cache[key]
        for a,b,c in faces:
            u,v,w=mid(a,b),mid(b,c),mid(c,a)
            new.extend([(a,u,w),(b,v,u),(c,w,v),(u,v,w)])
        faces=new
    add([tuple(x*r+y for x,y in zip(v,center)) for v in vertices],faces)
def ring():
    vertices=[]; faces=[]
    for i in range(64):
        a=2*pi*i/64
        for r,h in [(1.26,.042),(1.72,.042),(1.72,-.042),(1.26,-.042)]:
            x,y,z=r*cos(a),h,r*sin(a)
            vertices.append((x*cos(.3)-y*sin(.3),y*cos(.3)+x*sin(.3),z))
        for j in range(4):
            a=i*4+j; b=i*4+(j+1)%4; c=(b+4)%256; d=(a+4)%256
            faces.extend([(a,d,c),(a,c,b)])
    add(vertices,faces)
def shard(pos):
    add([tuple(x*.066+y for x,y in zip(v,pos)) for v in [(1,1,1),(1,-1,-1),(-1,1,-1),(-1,-1,1)]],
        [(0,1,2),(0,3,1),(0,2,3),(1,3,2)])
sphere((0,0,0),1,args.level)
ring()
sphere((1.26,1.06,.1),.23,0)
shard((-1.31,.86,.15));shard((1.34,-.88,.0))
with args.output.open("x",encoding="ascii",newline="\n") as f:
    f.write("# OrbitLab synthetic scene\n")
    for v in V:f.write("v %.8f %.8f %.8f\n"%v)
    for a in F:f.write("f %d %d %d\n"%a)
print(len(V),"vertices /",len(F),"triangles")
