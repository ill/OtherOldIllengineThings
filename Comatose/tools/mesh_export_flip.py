bl_info = {
    "name": "Prepare Mesh For Export",
    "author": "Ilya Seletsky",
    "version": (1, 0),
    "blender": (2, 6, 8),
    "description": "Moves the selected object to the origin. Rotates the selected object by -90 degrees along the x axis. Then applies the transforms. The mesh is now ready to be exported.",
    "warning": "",
    "wiki_url": "",
    "tracker_url": ""}
'''
Add custom text property to selected objects
'''

import bpy
from bpy.props import *
import mathutils, math, struct
from mathutils import *

class AddTextProperty(bpy.types.Operator):
    '''Moves the selected object to the origin. Rotates the selected object by -90 degrees along the x axis. Then applies the transforms. The mesh is now ready to be exported.'''
    bl_idname = "ill.prepare_mesh_export"
    bl_label = "Prepare Mesh For Export"
    
    @classmethod
    def poll(cls, context):
        #make sure there are selected objects
        return context.selected_objects
    
    def execute(self, context):
        for obj in context.selected_objects:
            obj.location.xyz = (0.0, 0.0, 0.0)
            
            if(obj.rotation_mode == 'QUATERNION'):
                obj.rotation_quaternion.rotate(mathutils.Euler((math.radians(-90.0), 0.0, 0.0), 'XYZ'))
            elif(obj.rotation_mode == 'AXIS_ANGLE'):
                pass
                #TODO: handle this if needed
                #obj.rotation_axis_angle.rotate(mathutils.Euler((math.radians(-90.0), 0.0, 0.0), 'XYZ'))
            else:            
                obj.rotation_euler.rotate(mathutils.Euler((math.radians(-90.0), 0.0, 0.0), 'XYZ'))
        
        bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
        
        return {'FINISHED'}

    def invoke(self, context, event):        
            return self.execute(context)


### REGISTER ###

def register():
    bpy.utils.register_module(__name__)

def unregister():
    bpy.utils.unregister_module(__name__)

if __name__ == "__main__":
    register()