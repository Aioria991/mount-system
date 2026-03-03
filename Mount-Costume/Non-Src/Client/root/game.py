[...]
	
if app.ENABLE_MOUNT_COSTUME:
	import uimountcostume

[...]

class GameWindow(ui.ScriptWindow):
	def __init__(self, stream):
		ui.ScriptWindow.__init__(self, "GAME")
		
		[...]
			
		if app.ENABLE_MOUNT_COSTUME:
			self.wndMountCostume = uimountcostume.MountCostume()

		
		[...]

	[...]
		
	if app.ENABLE_MOUNT_COSTUME:
		def BINARY_MountCostume(self):
			self.wndMountCostume.Open()
			
		def BINARY_MountCostumeInfo(self, mount=0, bon=0, bon_val=0):
			constInfo.CURRENT_MOUNT_VNUM = mount
			constInfo.CURRENT_MOUNT_BONUS_VNUM = bon
			constInfo.CURRENT_MOUNT_BONUS_VALUE = bon_val
			
	[...]

	def Close(self):
		[...]
				
		if app.ENABLE_MOUNT_COSTUME:
			if self.wndMountCostume:
				self.wndMountCostume.Close()
				
		[...]

	
	[...]