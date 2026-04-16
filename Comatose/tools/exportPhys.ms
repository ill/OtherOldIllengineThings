if selection.count > 0 then (
	 output_name = getSaveFileName caption:"illEditor Object Transforms" types:"illPhys Human Readable (*.txt)|*.txt|All Files (*.*)|*.*|"
	
	 if output_name != undefined then (
		output_file = createfile output_name
		
		--output number of objects
		--format "%\n" selection.count to:output_file
		
		--get all instances
		for i in selection do (
			InstanceMgr.GetInstances i &instances
		)
		
		for i in selection do (
			parentTransform = matrix3 [1, 0, 0] [0, 1, 0] [0, 0, 1] [0, 0, 0]	--for now is just world
			
			--TODO: get parent transform from bone
			rootBoneName = getUserProp i "bone"
			
			if rootBoneName == undefined then (
				rootBoneName = "__NONE__"
			)
			
			thisTransform = i.objectTransform	--TODO: get relative transform between object transform and parent transform
			
			--convert to right handed coord sys where y is up, x is right, z is facing towards you
			yzSwap =  matrix3 [1,0,0] [0,0,-1] [0,1,0] [0,0,0]
			yzSwap2 =  matrix3 [1,0,0] [0,0,1] [0,-1,0] [0,0,0]
			thisTransform = yzSwap2 * thisTransform * yzSwap
			
			--output shape type
			if classof i == Box then (
				format "box\n" to:output_file
				
				--output transform
				format "transform\n" to:output_file
				format "% % % %\n" thisTransform.row1[1] thisTransform.row2[1] thisTransform.row3[1] thisTransform.row4[1] to:output_file
				format "% % % %\n" thisTransform.row1[2] thisTransform.row2[2] thisTransform.row3[2] thisTransform.row4[2] to:output_file
				format "% % % %\n" thisTransform.row1[3] thisTransform.row2[3] thisTransform.row3[3] thisTransform.row4[3] to:output_file
				
				format "halfExtents % % %\n" (i.width / 2) (i.height / 2) (i.length / 2) to:output_file
			)
			else if classof i == Sphere then (
				format "sphere\n" to:output_file
				
				--output transform
				format "transform\n" to:output_file
				format "% % % %\n" thisTransform.row1[1] thisTransform.row2[1] thisTransform.row3[1] thisTransform.row4[1] to:output_file
				format "% % % %\n" thisTransform.row1[2] thisTransform.row2[2] thisTransform.row3[2] thisTransform.row4[2] to:output_file
				format "% % % %\n" thisTransform.row1[3] thisTransform.row2[3] thisTransform.row3[3] thisTransform.row4[3] to:output_file
				
				format "radius %\n" (i.radius) to:output_file
			)
			else if classof i == Capsule then (
				format "capsule\n" to:output_file
				
				--output transform
				format "transform\n" to:output_file
				format "% % % %\n" thisTransform.row1[1] thisTransform.row2[1] thisTransform.row3[1] thisTransform.row4[1] to:output_file
				format "% % % %\n" thisTransform.row1[2] thisTransform.row2[2] thisTransform.row3[2] thisTransform.row4[2] to:output_file
				format "% % % %\n" thisTransform.row1[3] thisTransform.row2[3] thisTransform.row3[3] thisTransform.row4[3] to:output_file
				
				format "radius %\n" (i.radius) to:output_file
				
				if i.heighttype == 0 then (
					format "halfHeight %\n" (i.radius / 2) to:output_file
				)
				else (
					format "halfHeight %\n" (i.radius / 4) to:output_file
				)
			)
			else (
				meshObj = i.mesh
				
				convexMesh = getUserProp i "convex"
				isTriangleMesh = false
				
				if convexMesh == false or convexMesh == undefined then (
					isTriangleMesh = true
				)
				
				if isTriangleMesh then (
					format "triangleMesh\n" to:output_file
					
					--output transform
					format "transform\n" to:output_file
					format "% % % %\n" thisTransform.row1[1] thisTransform.row2[1] thisTransform.row3[1] thisTransform.row4[1] to:output_file
					format "% % % %\n" thisTransform.row1[2] thisTransform.row2[2] thisTransform.row3[2] thisTransform.row4[2] to:output_file
					format "% % % %\n" thisTransform.row1[3] thisTransform.row2[3] thisTransform.row3[3] thisTransform.row4[3] to:output_file
					
					--num verts
					format "%\n" (meshObj.numVerts) to:output_file
					
					--num indices
					format "%\n" ((meshObj.numFaces) * 3)	 to:output_file									
				)
				else (	--convex mesh points
					format "convexMesh\n" to:output_file
					
					--output transform
					format "transform\n" to:output_file
					format "% % % %\n" thisTransform.row1[1] thisTransform.row2[1] thisTransform.row3[1] thisTransform.row4[1] to:output_file
					format "% % % %\n" thisTransform.row1[2] thisTransform.row2[2] thisTransform.row3[2] thisTransform.row4[2] to:output_file
					format "% % % %\n" thisTransform.row1[3] thisTransform.row2[3] thisTransform.row3[3] thisTransform.row4[3] to:output_file
					
					--num verts
					format "%\n" (meshObj.numVerts)	 to:output_file
				)
								
				--the verts
				for vert = 1 to (meshObj.numVerts) do (
					pos = (getVert meshObj vert)
					
					--convert to right handed coord sys where y is up, x is right, z is facing towards you
					swap pos.y pos.z
					pos.z = -pos.z
					
					format "% % %\n" pos.x pos.y pos.z to:output_file
				)
				
				if isTriangleMesh then (
					--the indices					
					for face = 1 to (meshObj.numFaces) do (
						format "% % %\n" ((getFace meshObj face)[1] - 1) ((getFace meshObj face)[2] - 1) ((getFace meshObj face)[3] - 1) to:output_file						
					)
				)
			)
			
			--output shape bone name
			if rootBoneName != "__NONE__" then (
				format "bone %\n" (rootBoneName) to:output_file
			)
			
			format "\n" to:output_file
		)
		 
		close output_file
		edit output_name
	)
)
else (
	messagebox thing "You have no objects selected. Only the selections are exported." ( )
)