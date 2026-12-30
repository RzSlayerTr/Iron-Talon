"""Iron Talon, original flight-test art. Run in a fresh Blender background session."""
import json
import math
from pathlib import Path

import bpy
from mathutils import Vector

out = Path(__file__).resolve().parent
if not bpy.app.background or bpy.data.filepath:
    raise RuntimeError("Use blender --background --factory-startup --python build_f16.py")
for ext in ('blend','glb','json'):
    if (out / ('F16.'+ext)).exists():
        raise FileExistsError('Use an empty output folder to preserve earlier exports')
for obj in list(bpy.context.scene.objects):
    bpy.data.objects.remove(obj, do_unlink=True)
scene = bpy.context.scene
scene.unit_settings.system = 'METRIC'
palette = []


def material(name, rgb, metal=0.0, rough=.45, alpha=1.0):
    mat = bpy.data.materials.new(name)
    mat.diffuse_color = (*rgb, alpha)
    mat.metallic = metal
    mat.roughness = rough
    mat.use_nodes = True
    shader = mat.node_tree.nodes.get('Principled BSDF')
    for key, val in [('Base Color', mat.diffuse_color), ('Metallic', metal),
                     ('Roughness', rough), ('Alpha', alpha)]:
        shader.inputs[key].default_value = val
    if alpha < 1:
        mat.surface_render_method = 'DITHERED'
    palette.append(mat)
    return len(palette) - 1


skin = material("Airframe", (.247, .308, .37), .31)
belly = material("Mist", (.46, .536, .595), .22)
dark = material("Slate", (.095, .137, .186), .35)
metal = material("Titanium", (.16, .167, .162), .77, .28)
trim = material("Intake", (.021, .028, .035), .24)
glass = material("Canopy", (.109, .32, .466), .48, .13, .36)
rubber = material("Tire", (.014, .017, .023), 0, .8)
orange = material("Signal", (.92, .201, .028), .17)
white = material("Chalk", (.78, .817, .85), .23)
panel = material("Display", (.021, .256, .222), .21)
groups = {}


def begin(name, pivot):
    global verts, faces, mats, smooth
    verts, faces, mats, smooth = [], [], [], []
    groups[name] = (Vector(pivot), verts, faces, mats, smooth)


def surface(points, polygons, color, soft=False):
    start = len(verts)
    verts.extend(points)
    for i, face in enumerate(polygons):
        faces.append(tuple(start + j for j in face))
        mats.append(color[i] if isinstance(color, list) else color)
        smooth.append(soft and len(face) == 4)


def rod(a, b, r, color, n=10, end=None):
    axis = (Vector(b) - Vector(a)).normalized()
    p = axis.orthogonal().normalized()
    q = axis.cross(p)
    circle = [math.cos(math.tau*i/n)*p + math.sin(math.tau*i/n)*q for i in range(n)]
    pts = [Vector(pos) + size*v for pos, size in ((a, r), (b, end if end else r)) for v in circle]
    sides = [(i, (i+1)%n, (i+1)%n+n, i+n) for i in range(n)]
    surface(pts, sides+[tuple(reversed(range(n))), tuple(range(n,2*n))], color, True)


def hull(rows, paint, n=36, bottom=None, arch=False):
    # Stations run from tail to nose. Canopy stations describe an upper half ellipse.
    pts = []
    for x, ry, z, rz in rows:
        for i in range(n):
            angle = math.pi*i/(n-1) if arch else math.tau*i/n
            pts.append((x,ry*math.cos(angle),z+rz*math.sin(angle)))
    quads, colors = [], []
    for h in range(len(rows)-1):
        for i in range(n):
            a = h*n+i
            b = h*n+(i+1)%n
            quads.append((a,b,b+n,a+n))
            colors.append(bottom if bottom is not None and i>=n//2 else paint)
    surface(pts,quads+[tuple(reversed(range(n))),tuple(range(len(pts)-n,len(pts)))],
            colors+[paint,paint],True)


def slab(poly, depth, color, vertical=False):
    # CCW in XY, or XZ for fin. Independent cap and edge normals.
    area = sum(a[0]*b[1]-b[0]*a[1] for a,b in zip(poly,poly[1:]+poly[:1]))
    if (area < 0) != vertical:
        poly = list(reversed(poly))
    axis = Vector((0,1,0) if vertical else (0,0,1))
    n = len(poly)
    pts = [Vector(pt)+axis*(sign*depth/2) for sign in (-1,1) for pt in poly]
    sides = [(i,(i+1)%n,(i+1)%n+n,i+n) for i in range(n)]
    surface(pts,sides+[tuple(reversed(range(n))),tuple(range(n,2*n))],color)


def box(center, size, color):
    x,y,z = center
    a,b,c = size
    slab([(x+i*a/2,y+j*b/2,z) for i,j in [(-1,-1),(1,-1),(1,1),(-1,1)]],c,color)


begin('Body',(0,0,0))
hull([(-6.36,.65,1.78,.66),(-5.15,.82,1.79,.8),(-3.48,.89,1.81,.86),
      (-1.8,.91,1.82,.88),(.35,.905,1.78,.84),(1.9,.845,1.79,.756),
      (3.04,.725,1.82,.59),(4.48,.603,1.82,.48),(5.64,.526,1.805,.467)],skin,44,belly)
hull([(5.63,.528,1.805,.47),(6.11,.463,1.783,.41),(6.9,.315,1.758,.289),
      (7.61,.153,1.744,.147),(8.12,.026,1.73,.029)],dark)
rod((8.05,0,1.73),(8.36,0,1.726),.019,metal,8,.005)
# Dorsal spine, intake lip and recessed dark duct
hull([(-5.8,.195,2.375,.15),(-3.45,.44,2.521,.23),(-1.7,.37,2.54,.23),
      (1.45,.41,2.426,.26),(2.70,.525,2.321,.29)],skin)
hull([(-2.87,.321,1.155,.32),(-1,.719,1.209,.594),(1.48,.72,1.251,.618),
      (3.26,.68,1.342,.52)],belly)
hull([(3.24,.682,1.342,.52),(3.32,.69,1.342,.528),(3.375,.671,1.342,.505)],metal)
rod((3.37,0,1.34),(3.4,0,1.34),.475,trim,32)
hull([(3.386,.646,1.342,.472),(3.409,.634,1.342,.467)],trim)
box((3.397,0,1.61),(.044,1.13,.06),metal)
# Variable nozzle ring, individual petals and recessed center
rod((-6.65,0,1.78),(-6.29,0,1.78),.632,metal,36,.683)
rod((-6.691,0,1.78),(-6.647,0,1.78),.575,trim,36)
rod((-6.70,0,1.78),(-6.69,0,1.78),.381,rubber,36)
for i in range(20):
    points = [(x,r*math.cos(a),1.78+r*math.sin(a))
              for x,r in [(-6.706,.61),(-6.37,.702)]
              for a in [math.tau*i/20,math.tau*(i+.95)/20]]
    surface(points,[(0,1,3,2)],dark if i%2 else metal)
for x in (-5.13,-3.47,-1.81,.36):
    radius = {-5.13:.824,-3.47:.897,-1.81:.915,.36:.91}[x]
    hull([(x-.008,radius,1.81,radius-.046),(x+.008,radius,1.81,radius-.046)],dark,32)
# Fin with a contrasting cap
def fin(points, thick, color):
    slab([(x,0,z) for x,z in points],thick,color,True)
fin([(-6.28,2.39),(-6.12,2.98),(-5.9,3.07),(-5.74,4.96),(-4.79,4.96),
     (-2.24,2.59),(-.92,2.45)],.135,skin)
fin([(-6.03,4.93),(-6.025,5.03),(-4.74,5.03),(-4.64,4.93)],.152,dark)
fin([(-5.785,4.68),(-5.798,4.822),(-4.646,4.822),(-4.494,4.68)],.139,orange)
fin([(-5.85,4.51),(-5.857,4.56),(-4.38,4.56),(-4.32,4.51)],.143,white)
rod((-6.41,0,2.68),(-3.31,0,2.537),.199,skin,12,.24)
# Swept wings, roots, flaperon cut-outs and anti-collision stripe
for s in (-1,1):
    def wing(points,h,d,c):
        slab([(x,s*y,h) for x,y in points],d,c)
    wing([(3.63,.53),(2.54,.928),(1.32,1.42),(-2.019,4.853),
          (-3.073,4.853),(-2.95,4.47),(-2.861,1.139),(-3.30,.66)],1.905,.122,skin)
    wing([(2.78,.52),(1.22,1.40),(-1.08,1.756),(-4.89,1.075),
          (-5.83,.715),(-3.21,.642)],1.891,.264,skin)
    wing([(1.18,1.58),(-2.01,4.861),(-2.14,4.834),(.889,1.66)],1.971,.013,dark)
    wing([(-1.742,4.55),(-2.03,4.85),(-3.059,4.85),(-2.965,4.55)],1.977,.013,dark)
    wing([(-1.825,4.64),(-1.95,4.77),(-3.038,4.77),(-2.99,4.64)],1.99,.011,orange)
    wing([(-2.732,1.503),(-2.833,4.412),(-2.854,4.423),(-2.755,1.501)],1.969,.008,dark)
    rod((-3.38,s*4.88,1.91),(-1.667,s*4.88,1.91),.063,dark,12,.048)
    rod((-1.667,s*4.88,1.91),(-1.47,s*4.88,1.91),.048,orange if s>0 else panel,10,.02)
    slab([(-5.54,s*.629,1.336),(-3.17,s*.592,1.17),(-4.98,s*.984,.646),
          (-5.48,s*.965,.688)],.066,dark,True)
    for i in range(3):
        x=-2.44+i*.19
        wing([(x,1.62),(x+.058,1.62),(x-.68,2.41),(x-.74,2.41)],1.974,.008,white)
# Canopy bed, instrument hood and seat behind pilot eye
arch=[(1.84,.055,2.48,.065),(2.165,.394,2.456,.39),(2.79,.553,2.363,.677),
      (3.48,.578,2.283,.825),(4.05,.541,2.241,.838),(4.589,.455,2.22,.714),
      (5.114,.323,2.192,.479),(5.525,.09,2.162,.122)]
box((3.768,0,2.31),(1.76,.755,.09),trim)
box((3.175,0,2.59),(.244,.638,.683),trim)
box((3.29,0,2.795),(.177,.384,.353),rubber)
box((4.46,0,2.405),(.37,.66,.313),trim)
box((4.469,0,2.563),(.409,.69,.038),dark)
for s in (-1,1):
    box((3.831,s*.364,2.351),(.91,.097,.124),dark)
    box((4.267,s*.195,2.409),(.032,.182,.171),metal)
    box((4.246,s*.195,2.409),(.017,.153,.133),panel)
    for j in range(6):
        box((3.514+j*.117,s*.366,2.42),(.043,.031,.023),white if j%3 else orange)
    for p,q in zip(arch,arch[1:]):
        rod((p[0],s*p[1],p[2]),(q[0],s*q[1],q[2]),.037,trim,8)
    for j in range(3):
        rod((2.04-j*.25,s*.784,2.013),(1.98-j*.25,s*.864,2.19),.025,dark,6)
for x,w,z,h in (arch[1],arch[-1]):
    arc=[(x,w*math.cos(math.pi*i/16),z+h*math.sin(math.pi*i/16)) for i in range(17)]
    for p,q in zip(arc,arc[1:]):
        rod(p,q,.029,dark,8)
begin('Glass',(0,0,0))
hull(arch,glass,32,arch=True)
begin('Rudder',(-5.9,0,3.08))
fin([(-6.33,3.08),(-5.93,3.08),(-5.785,4.917),(-6.109,4.917)],.101,dark)
for sign,side in ((1,'L'),(-1,'R')):
    begin('Flaperon_'+side,(-2.91,2.8*sign,1.905))
    slab([(x,y*sign,1.905) for x,y in [(-2.9,1.28),(-2.998,4.438),(-3.335,4.423),(-3.515,1.28)]],.092,dark)
    begin('Tail_'+side,(-5.58,1.6*sign,1.83))
    slab([(x,y*sign,1.83) for x,y in [(-4.015,.73),(-5.51,2.96),(-6.367,2.962),(-6.81,.693)]],.096,skin)
    slab([(x,y*sign,1.884) for x,y in [(-5.997,.97),(-6.068,.97),(-6.19,2.8),(-6.11,2.8)]],.01,dark)
for side,sg in [('L',1),('R',-1),('N',0)]:
    front=side=='N'
    pivot=(2.589,0,1.112) if front else (-1.38,.617*sg,1.406)
    radius=.245 if front else .347
    axle=(2.882,0,radius) if front else (-1.681,1.186*sg,radius)
    begin('Gear_'+side,pivot)
    rod(pivot,axle,.072,belly,12,.052)
    rod(pivot,Vector(pivot).lerp(Vector(axle),.58),.084,white)
    rod((pivot[0]+(.637 if not front else -.49),pivot[1],pivot[2]),Vector(pivot).lerp(Vector(axle),.71),.037,metal)
    x,y,z=axle
    rod((x,y-.122,z),(x,y+.122,z),.067,metal)
    begin('Wheel_'+side,axle)
    wide=.087 if front else .11
    rod((x,y-wide,z),(x,y+wide,z),radius,rubber,28)
    for s in (-1,1):
        rod((x,y+s*wide,z),(x,y+s*(wide+.016),z),radius*.597,belly,24)
        rod((x,y+s*(wide+.016),z),(x,y+s*(wide+.022),z),radius*.268,metal,16)


def pack(v):
    return [round(n,6) for n in v]


record = dict(units='m', pilot=[3.8,0,2.73], materials=[], meshes=[])
for mat in palette:
    record['materials'].append(dict(name=mat.name,color=pack(mat.diffuse_color),
                                    metallic=round(mat.metallic,4),roughness=round(mat.roughness,4)))
for name,(pivot,coords,polygons,material_ids,shading) in groups.items():
    mesh=bpy.data.meshes.new(name)
    mesh.from_pydata([Vector(v)-pivot for v in coords],[],polygons)
    for m in palette:
        mesh.materials.append(m)
    for f,idx,soft in zip(mesh.polygons,material_ids,shading):
        f.material_index=idx
        f.use_smooth=soft
    assert not mesh.validate(verbose=True),name
    obj=bpy.data.objects.new(name,mesh)
    scene.collection.objects.link(obj)
    obj.location=pivot
    mesh.update()
    mesh.calc_loop_triangles()
    element=dict(name=name,pivot=pack(pivot),vertices=[],normals=[],triangles=[])
    keys={}
    for tri in mesh.loop_triangles:
        triangle=[]
        for i in tri.loops:
            loop=mesh.loops[i]
            key=(loop.vertex_index,tuple(pack(mesh.corner_normals[i].vector)))
            if key not in keys:
                keys[key]=len(keys)
                element['vertices'].append(pack(mesh.vertices[key[0]].co+pivot))
                element['normals'].append(list(key[1]))
            triangle.append(keys[key])
        triangle.append(tri.material_index)
        element['triangles'].append(triangle)
    record['meshes'].append(element)
    print(name,len(keys),len(element['triangles']),pack(pivot))
    if name.startswith('Wheel_'):
        obj.parent=bpy.data.objects['Gear_'+name[-1]]
        obj.location=pivot-obj.parent.location
scene.render.engine='BLENDER_EEVEE_NEXT' if bpy.app.version<(5,0,0) else 'CYCLES'
scene.render.film_transparent=True
bpy.context.view_layer.update()
for obj in scene.objects:
    assert (obj.matrix_world.translation-groups[obj.name][0]).length<.0001
json_path=out/'F16.json'
json_path.write_text(json.dumps(record,separators=(',',':')),encoding='utf8')
bpy.ops.export_scene.gltf(filepath=str(out/'F16.glb'),export_format='GLB',export_yup=True,export_animations=False)
bpy.ops.wm.save_as_mainfile(filepath=str(out/'F16.blend'),compress=True)
