bl_info = {
    "name": "Export objDat Ascii (.objDat)",
    "author": "Ilya Seletsky",
    "version": (1, 0),
    "blender": (2, 6, 8),
    "location": "File > Export",
    "description": "Export selected objects as entities and their properties to an objDat file.",
    "warning": "",
    "wiki_url": "",
    "tracker_url": "",
    "category": "Import-Export"}
'''
Usage Notes:

9. Click File > Export > objDat (.objDat)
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
    
#convert a rotation only matrix so it's output into a y up coord system
#use this on things like lights as opposed to objects
def yUpRotMat(mat):
    yzSwap = mathutils.Matrix.Identity(4)
    yzSwap[0].xyzw = 1.0, 0.0, 0.0, 0.0
    yzSwap[1].xyzw = 0.0, 0.0, -1.0, 0.0
    yzSwap[2].xyzw = 0.0, 1.0, 0.0, 0.0
    yzSwap[3].xyzw = 0.0, 0.0, 0.0, 1.0
    
    return mat * yzSwap
    
#convert matrix so it's output into a y up coord system
def yUpMat(mat):
    yzSwap = mathutils.Matrix.Identity(4)
    yzSwap[0].xyzw = 1.0, 0.0, 0.0, 0.0
    yzSwap[1].xyzw = 0.0, 0.0, 1.0, 0.0
    yzSwap[2].xyzw = 0.0, -1.0, 0.0, 0.0
    yzSwap[3].xyzw = 0.0, 0.0, 0.0, 1.0
    
    return yzSwap * yUpRotMat(mat)

#physX capsules are rotated sideways 90 degrees
def vecOut(vec):
    return "%g %g %g" % (vec.x, vec.y, vec.z)
    
def quatOut(quat):
    return "%g %g %g %g" % (quat.x, quat.y, quat.z, quat.w)
    
def matOut(mat):
    return "%g %g %g %g\n%g %g %g %g\n%g %g %g %g\n%g %g %g %g\n" % (
        mat[0][0], mat[0][1], mat[0][2], mat[0][3],
        mat[1][0], mat[1][1], mat[1][2], mat[1][3],
        mat[2][0], mat[2][1], mat[2][2], mat[2][3],
        mat[3][0], mat[3][1], mat[3][2], mat[3][3])

#Cuts off anything after the first period in the string
#I'd rather it not be periods, but that's what blender uses by default for duplicate names
def cutoffPeriods(str):
    dotPos = str.find('.')
            
    if dotPos == -1:
        return str
    else:
        return str[:dotPos]
        
#Converts the ` character to . so that file names can be exported after calling cutoffPeriods on a string
def convertGrave(str):
    return str.replace('`', '.')
    
################
#Entities
################

#If an object is an entity, its name is the entity name
def isEntity(obj):
    return 'Entity' in obj

#If an object is a door, its name is the door size
def isDoorSlot(obj):
    return 'Door' in obj
    
#If an object is a door jamb end, keep note
def isDoorJambEnd(obj):
    return 'JambEnd' in obj
        
#If an object is a slot, it's simply a random object slot entity
def isObjectSlot(obj):
    return 'Slot' in obj
    
def isMesh(obj):
    return 'Mesh' in obj
 
#TODO: check if lamp object 
#def isLight(obj):
    
        
################
#Phys Container
################

#If an object is a physics container, its name is a reference to a physics geometry file
def isPhysContainer(obj):
    return 'PhysContainer' in obj
    
def isGenIntersectionContainer(obj):
    return 'IntersectionContainer' in obj
    
################
#Phys Shapes
################

#If an object is a physics shape, its material is exported
def isPhysShape(obj):
    return 'PhysShape' in obj
    
#If an objects is a physics triangle mesh, its per triangle materials are exported
def isPhysTriMesh(obj):
    return isPhysShape(obj) and obj['PhysShape'] == 'TriMesh'

###### EXPORT OPERATOR #######
class ExportObjDat(bpy.types.Operator, ExportHelper):
    '''Export physics shapes.'''
    bl_idname = "ill.obj_dat"
    bl_label = "Export ObjDat"

    filename_file = ""
    filename_ext = ".objDat"
    
    filter_glob = StringProperty(default="*.objDat", options={'HIDDEN'})
    
    @classmethod
    def poll(cls, context):        
        return context.selected_objects
    
    def execute(self, context):
        filepath = self.filepath
        filepath = bpy.path.ensure_ext(filepath, self.filename_ext)
        
        out = open(filepath, "w")
        
        for obj in context.selected_objects:
            #out.write("\n\nObject name %s\n\n" % obj.name)
        
            if isMesh(obj):
                out.write("mesh\n")
                out.write(matOut(yUpMat(obj.matrix_world)))     #transform
                #out.write(matOut(obj.matrix_world))     #transform
                out.write(convertGrave(cutoffPeriods(obj.name))) #mesh name
                out.write("\n")
                
                #number of materials
                out.write("%s\n" % len(obj.material_slots))
                
                #the material names in the slots
                for material in obj.material_slots:
                    out.write(material.name)
                    out.write("\n")
                
            elif isObjectSlot(obj):
                out.write("slot\n")
                out.write(matOut(yUpMat(obj.matrix_world)))                     #transform
                out.write(convertGrave(cutoffPeriods(obj.name)))                #path to objDef or objDat
                out.write("\n")
                
                if('similarity' in obj):
                    out.write("%s\n" % obj['similarity'])
                else:
                    out.write("0\n")
                    
                if('symmetry' in obj):
                    out.write("%s\n" % obj['symmetry'])
                else:
                    out.write("0\n")
                
            elif isDoorSlot(obj):
                out.write("door\n")
                out.write(matOut(yUpMat(obj.matrix_world)))                     #transform
                out.write(obj['Door'])                                          #output the door data
                
                if('needJamb' in obj):
                    out.write("needJamb\n")
                else:
                    out.write("noJamb\n")
                
                if('similarity' in obj):
                    out.write("%s\n" % obj['similarity'])
                else:
                    out.write("0\n")
                
                if('symmetry' in obj):
                    out.write("%s\n" % obj['symmetry'])
                else:
                    out.write("0\n")
                    
            elif isDoorJambEnd(obj):
                out.write("jambEnd\n")
                out.write(matOut(yUpMat(obj.matrix_world)))                     #transform
                
            elif isGenIntersectionContainer(obj):
                out.write("intersect\n")
                out.write(matOut(yUpMat(obj.matrix_world)))                     #transform
                out.write(convertGrave(cutoffPeriods(obj.name)))                #path to illPhys file
                out.write("\n")
                
            elif isPhysContainer(obj):
                out.write("physics\n")
                out.write(matOut(yUpMat(obj.matrix_world)))                     #transform
                out.write(convertGrave(cutoffPeriods(obj.name)))                #path to illPhys file
                out.write("\n")
                
                #number of materials
                numMat = 0
                
                for child in obj.children:
                    if(isPhysShape(child)):
                        if(isPhysTriMesh(child)):
                            numMat += len(child.material_slots)
                        else:
                            numMat += 1
                            
                out.write("%s\n" % numMat)
                
                for child in obj.children:
                    if(isPhysShape(child)):
                        if(isPhysTriMesh(child)):
                            for material in child.material_slots:
                                out.write(material.name)
                                out.write("\n")
                        else:
                            out.write(child.material_slots[0].name)
                            out.write("\n")
                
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

def menu_export_objDat(self, context):
    self.layout.operator(ExportObjDat.bl_idname, text="objDat (.objDat)")

def register():
    bpy.utils.register_module(__name__)

    bpy.types.INFO_MT_file_export.remove(menu_export_objDat) # remove any prior instances of this script
    bpy.types.INFO_MT_file_export.prepend(menu_export_objDat)

def unregister():
    bpy.utils.unregister_module(__name__)

    bpy.types.INFO_MT_file_export.remove(menu_export_objDat)

if __name__ == "__main__":
    register()