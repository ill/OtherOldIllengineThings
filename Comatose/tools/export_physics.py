bl_info = {
    "name": "Export illPhys Ascii (.txt)",
    "author": "Ilya Seletsky, (Originally Stuart Denman)",
    "version": (1, 0),
    "blender": (2, 6, 8),
    "location": "File > Export",
    "description": "Export physics shapes to an illPhys Ascii file.",
    "warning": "",
    "wiki_url": "",
    "tracker_url": "",
    "category": "Import-Export"}
'''
(Based on an exporter written by Stuart Denman: https://code.google.com/p/blender-scripts/wiki/ExportPhysicsShapes)

Usage Notes:
To create a compound physics collision shape for a mesh in blender:

Create objects and place them in the scene.
Ideally they should look somewhat similar to their original shape, but that's only to help visually.

To create a box:
    It must have a property with the name PHYS_BOX
    The 3 x,y,z scaling components determine the x,y,z halfextents.

To create a sphere:
    It must have a property with the name PHYS_SPHERE
    The x scale determines the radius.
    
To create a capsule:
    It must have a property with the name PHYS_CAPSULE
    The x scale determines the radius.
    The z scale determines the height.
    
To create a convex mesh:
    It must have a property with the name PHYS_CONVEX
    The geometry of the object should be a convex mesh.
    Its vertices will be used for the convex hull making up the mesh.
    
To create a triangle mesh:
    It must have a property with the name PHYS_TRI
    Object will be converted to a triangle mesh and exported that way.
    Triangle mesh can have per triangle materials, unlike other shapes.

9. Click File > Export > Physics Shapes (.txt)
'''

import bpy
from bpy.props import *
import mathutils, math, struct
from mathutils import *
import os
from os import remove
import time
import bpy_extras
from bpy_extras.io_utils import ExportHelper 
import time
import shutil

#convert vector so it's output into a y up coord system
def yUpVec3(vec):
    return mathutils.Vector((vec.x, vec.z, -vec.y))
    
def yUpScale3(vec):
    return mathutils.Vector((vec.x, vec.z, vec.y))
    
#convert quaternion so it's output into a y up coord system
def yUpQuat(quat):
    #return quat * mathutils.Quaternion((1.0, 0.0, 0.0), math.radians(-90.0))
    return mathutils.Quaternion((quat.w, quat.x, quat.z, -quat.y))

#physX capsules are rotated sideways 90 degrees
def pxCapsuleQuat(quat):
    return quat * mathutils.Quaternion((0.0, 0.0, 1.0), math.radians(90.0))
    
def vecOut(vec):
    return "%g %g %g" % (vec.x, vec.y, vec.z)
    
def quatOut(quat):
    return "%g %g %g %g" % (quat.x, quat.y, quat.z, quat.w)


def isPhysShape(obj):
    return 'PhysShape' in obj
    
def isPhysBox(obj):
    return isPhysShape(obj) and obj['PhysShape'] == 'Box'
    
def isPhysSphere(obj):
    return isPhysShape(obj) and obj['PhysShape'] == 'Sphere'
    
def isPhysCapsule(obj):
    return isPhysShape(obj) and obj['PhysShape'] == 'Capsule'
    
def isPhysConvex(obj):
    return isPhysShape(obj) and obj['PhysShape'] == 'Convex'
    
def isPhysTriMesh(obj):
    return isPhysShape(obj) and obj['PhysShape'] == 'TriMesh'

###### EXPORT OPERATOR #######
class ExportPhysicsShape(bpy.types.Operator, ExportHelper):
    '''Export physics shapes.'''
    bl_idname = "ill.phys_ascii_export"
    bl_label = "Export Physics Shapes to illPhysAscii"

    filename_file = ""
    filename_ext = ".txt"
    
    filter_glob = StringProperty(default="*.txt", options={'HIDDEN'})
    
    @classmethod
    def poll(cls, context):        
        return context.active_object.children
    
    def execute(self, context):
        filepath = self.filepath
        filepath = bpy.path.ensure_ext(filepath, self.filename_ext)
        
        out = open(filepath, "w")
        
        #map of data to data index
        convexDatas = {}
        meshDatas = {}
        
        currConvexIndex = 0
        currMeshIndex = 0       
        
        #Go over all instances to get instanceable mesh data
        #insert them into the map, but for now index them as 0, when they get output, they get indexes later
        for obj in context.active_object.children:
            if isPhysConvex(obj):              
                if obj.data not in convexDatas:
                    convexDatas[obj.data] = 0
                    currConvexIndex += 1
            elif isPhysTriMesh(obj):
                if obj.data not in meshDatas:
                    obj.data.calc_tessface()
                    meshDatas[obj.data] = 0
                    currMeshIndex += 1
                
        #Output how many mesh data objects there are
        out.write("ConvexMeshes %s\n" % currConvexIndex)
        currConvexIndex = 0     
        
        #Output convex mesh datas
        for data in convexDatas:
            convexDatas[data] = currConvexIndex
                
            out.write("ConvexData\n")
                    
            #number of vertices
            out.write("\tnumVerts %s\n" % len(data.vertices))
            
            #vertices
            for vertex in data.vertices:
                out.write("\t%s %s %s\n" % (vertex.co[0], vertex.co[2], -vertex.co[1]))
            
            currConvexIndex += 1
        
        out.write("Meshes %s\n" % currMeshIndex)
        currMeshIndex = 0
        
        #In blender, for tessfaces that are quads:
        #Take vertex 0, 1, 2 of a quad and make it a triangle, and 2, 3, 0 for the second
        
        #Output triangle mesh datas
        for data in meshDatas:
            numTris = 0;
        
            #compute number of indices, find all tessfaces with 4 indices instead of 3, that makes for 2 tris from a quad
            for face in data.tessfaces:
                if len(face.vertices) == 4:
                    numTris += 2
                elif len(face.vertices) == 3:
                    numTris += 1
                else:
                    pass    #TODO: error?  Degenerate triangle?
        
            meshDatas[data] = currMeshIndex
                
            out.write("MeshData\n")
            
            #number of vertices
            out.write("\tnumVerts %s\n" % len(data.vertices))
            
            #number of indices
            out.write("\tnumInd %s\n" % (numTris * 3))
            
            #number of material groups
            out.write("\tnumMat %s\n" % len(data.materials))
            
            #vertices
            for vertex in data.vertices:
                out.write("\t%s %s %s\n" % (vertex.co[0], vertex.co[2], -vertex.co[1]))
            
            #indices
            for face in data.tessfaces:            
                if len(face.vertices) == 4:
                    out.write("\t%s %s %s\n" % (face.vertices[0], face.vertices[1], face.vertices[2]))
                    out.write("\t%s %s %s\n" % (face.vertices[2], face.vertices[3], face.vertices[0]))
                elif len(face.vertices) == 3:
                    out.write("\t%s %s %s\n" % (face.vertices[0], face.vertices[1], face.vertices[2]))
                else:
                    pass    #TODO: error?  Degenerate triangle?
            
            #per face material index
            if len(data.materials) > 0:
                for face in data.tessfaces:
                    if len(face.vertices) == 4:
                        out.write("\t%s\n" % face.material_index)
                        out.write("\t%s\n" % face.material_index)
                    elif len(face.vertices) == 3:
                        out.write("\t%s\n" % face.material_index)
                    else:
                        pass    #TODO: error?  Degenerate triangle?
            
            currMeshIndex += 1
            
        #Output the transforms of objects relative to their bones and their data
        for obj in context.active_object.children:                    
            xformPosition = vecOut(yUpVec3(obj.location))
        
            if obj.rotation_mode == 'QUATERNION':
                qrot = yUpQuat(obj.rotation_quaternion)
            else:
                qrot = yUpQuat(obj.matrix_local.to_quaternion())
                
            xformRotation = quatOut(qrot)
            
            xformScale = vecOut(yUpScale3(obj.scale))
        
            #used for shape dims
            absScale = Vector((abs(obj.scale.x), abs(obj.scale.y), abs(obj.scale.z)))
                
            # BOX
            if isPhysBox(obj):
                out.write("Box\n")
                
                out.write("\tposition %s\n" % xformPosition)
                out.write("\trotation %s\n" % xformRotation)
                
                out.write("\thalfExtents %s\n" % vecOut(yUpScale3(absScale)))
            # SPHERE
            elif isPhysSphere(obj):
                out.write("Sphere\n")
                
                out.write("\tposition %s\n" % xformPosition)
                
                out.write("\tradius %s\n" % absScale.x)
            # CAPSULE
            elif isPhysCapsule(obj):
                out.write("Capsule\n")
                                    
                xformRotation = quatOut(pxCapsuleQuat(qrot))
                                
                out.write("\tposition %s\n" % xformPosition)
                out.write("\trotation %s\n" % xformRotation)
                
                out.write("\tradius %s\n" % absScale.x)
                out.write("\thalfHeight %s\n" % (absScale.z - absScale.x))                
            # CONVEX-HULL
            elif isPhysConvex(obj):
                out.write("ConvexHull\n")
                
                out.write("\tposition %s\n" % xformPosition)
                out.write("\trotation %s\n" % xformRotation)
                out.write("\tscale %s\n" % xformScale)
                
                out.write("\tdataIndex %s\n" % convexDatas[obj.data])
            # MESH
            elif isPhysTriMesh(obj):
                out.write("Mesh\n")
                
                out.write("\tposition %s\n" % xformPosition)
                out.write("\trotation %s\n" % xformRotation)
                out.write("\tscale %s\n" % xformScale)
                
                out.write("\tdataIndex %s\n" % meshDatas[obj.data])
            
            #Parent Name (This should correspond to bone names in a skeleton for hitboxes)
            #TODO: properly figure out relative transform relative to the parent name
            if isPhysShape(obj):
                if obj.parent:
                    out.write("\tparent %s\n" % obj.parent.name)
            
                #get the object groups
                numGroups = 0
                
                #first count them
                '''
                SOLID,                  ///< solid wall, or solid moving platform
                GENERIC,                ///< a generic object, like a box
                ITEM,                   ///< an item, like a weapon or a box of ammo
                RAGDOLL,                ///< a dead character's ragdoll
                CHARACTER,              ///< a living character
                PROJECTILE,             ///< a bullet, rocket, fireball, etc...
                DEBRIS                  ///< debris like tiny inconsequential garbage or other things used only for decoration
                
                pi prefix means physics is (groups this object belongs to)
                pc prefix means physics collides (groups this object collides with)
                '''
                
                if 'pi_solid' in obj:
                    numGroups += 1
                
                if 'pi_generic' in obj:
                    numGroups += 1
                    
                if 'pi_item' in obj:
                    numGroups += 1
                    
                if 'pi_ragdoll' in obj:
                    numGroups += 1
                    
                if 'pi_character' in obj:
                    numGroups += 1
                    
                if 'pi_projectile' in obj:
                    numGroups += 1
                    
                if 'pi_debris' in obj:
                    numGroups += 1
                    
                if 'pi_room' in obj:
                    numGroups += 1
                    
                if 'pi_decoration' in obj:
                    numGroups += 1
                    
                
                if 'pc_solid' in obj:
                    numGroups += 1
                
                if 'pc_generic' in obj:
                    numGroups += 1
                    
                if 'pc_item' in obj:
                    numGroups += 1
                    
                if 'pc_ragdoll' in obj:
                    numGroups += 1
                    
                if 'pc_character' in obj:
                    numGroups += 1
                    
                if 'pc_projectile' in obj:
                    numGroups += 1
                    
                if 'pc_debris' in obj:
                    numGroups += 1
                    
                if 'pc_room' in obj:
                    numGroups += 1
                    
                if 'pc_decoration' in obj:
                    numGroups += 1
                   
                #now output them
                out.write("\tgroups %s\n" % numGroups)
                
                if 'pi_solid' in obj:
                    out.write("\tpi_solid\n")
                
                if 'pi_generic' in obj:
                    out.write("\tpi_generic\n")
                    
                if 'pi_item' in obj:
                    out.write("\tpi_item\n")
                    
                if 'pi_ragdoll' in obj:
                    out.write("\tpi_ragdoll\n")
                    
                if 'pi_character' in obj:
                    out.write("\tpi_character\n")
                    
                if 'pi_projectile' in obj:
                    out.write("\tpi_projectile\n")
                    
                if 'pi_debris' in obj:
                    out.write("\tpi_debris\n")
                    
                if 'pi_room' in obj:
                    out.write("\tpi_room\n")
                    
                if 'pi_decoration' in obj:
                    out.write("\tpi_decoration\n")
                    
                    
                if 'pc_solid' in obj:
                    out.write("\tpc_solid\n")
                
                if 'pc_generic' in obj:
                    out.write("\tpc_generic\n")
                    
                if 'pc_item' in obj:
                    out.write("\tpc_item\n")
                    
                if 'pc_ragdoll' in obj:
                    out.write("\tpc_ragdoll\n")
                    
                if 'pc_character' in obj:
                    out.write("\tpc_character\n")
                    
                if 'pc_projectile' in obj:
                    out.write("\tpc_projectile\n")
                    
                if 'pc_debris' in obj:
                    out.write("\tpc_debris\n")
                    
                if 'pc_room' in obj:
                    out.write("\tpc_room\n")
                    
                if 'pc_decoration' in obj:
                    out.write("\tpc_decoration\n")
                
        out.close();    
        self.report( {'INFO'}, "Export succeeded!" )
        return {'FINISHED'}

    def invoke(self, context, event):
        wm = context.window_manager

        # change the default object name to use the current .blend filename
        name = bpy.path.display_name_from_filepath(bpy.data.filepath)
        self.filepath = name

        if True:
            # File selector
            wm.fileselect_add(self) # will run self.execute()
            return {'RUNNING_MODAL'}
        elif True:
            # search the enum
            wm.invoke_search_popup(self)
            return {'RUNNING_MODAL'}
        elif False:
            # Redo popup
            return wm.invoke_props_popup(self, event) #
        elif False:
            return self.execute(context)


### REGISTER ###

def menu_export_physics(self, context):
    self.layout.operator(ExportPhysicsShape.bl_idname, text="illPhys Ascii (.txt)")

def register():
    bpy.utils.register_module(__name__)

    bpy.types.INFO_MT_file_export.remove(menu_export_physics) # remove any prior instances of this script
    bpy.types.INFO_MT_file_export.prepend(menu_export_physics)

def unregister():
    bpy.utils.unregister_module(__name__)

    bpy.types.INFO_MT_file_export.remove(menu_export_physics)

if __name__ == "__main__":
    register()