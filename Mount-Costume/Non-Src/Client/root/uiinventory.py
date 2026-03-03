[...]

class InventoryWindow(ui.ScriptWindow):

	[...]

	def UseItemSlot(self, slotIndex):
		
		[...]

		slotIndex = self.__InventoryLocalSlotPosToGlobalSlotPos(slotIndex)
		
		if app.ENABLE_MOUNT_COSTUME:
			itemVnum = player.GetItemIndex(slotIndex)
			if itemVnum == 50051 or itemVnum == 50052 or itemVnum == 50053:
				if app.IsPressed(app.DIK_LCONTROL) or app.IsPressed(app.DIK_RCONTROL):
					net.CallMountCostumePacket()
					return

		[...]

	
	[...]