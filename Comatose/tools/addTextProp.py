bl_info = {
    "name": "Add Text Prop",
    "author": "Ilya Seletsky",
    "version": (1, 0),
    "blender": (2, 6, 8),
    "description": "Simply adds a custom text property to selected objects",
    "warning": "",
    "wiki_url": "",
    "tracker_url": ""}
'''
Add custom text property to selected objects
'''

import bpy
from bpy.props import *

class AddTextProperty(bpy.types.Operator):
    '''Add custom text property to selected objects.'''
    bl_idname = "ill.add_text_prop"
    bl_label = "Add Text Prop"
    
    @classmethod
    def poll(cls, context):
        #make sure there are selected objects
        return context.selected_objects
    
    def execute(self, context):
        for obj in context.selected_objects:
            obj["Door"] = """
None
    randomObjects/TEST/Generic_NoDoor_4x4.objDat
4x4
    Generic_Jamb randomObjects/empty.objDat
    Generic_Arch randomObjects/TEST/Generic_Arch_4x4.objDat
2x2
    Generic_Jamb randomObjects/TEST/Generic_Jamb_Room_2x2to4x4.objDat
    Generic_Arch randomObjects/TEST/Generic_Arch_Room_2x2to4x4.objDat
"""
        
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