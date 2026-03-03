[...]

class ItemToolTip(ToolTip):

	[...]

	def AddItemData(self, itemVnum, metinSlot, attrSlot = 0, flags = 0, unbindTime = 0, window_type = player.INVENTORY, slotIndex = -1):
		
		[...]
		
		if item.ITEM_TYPE_WEAPON == itemType:

			[...]

		elif item.ITEM_TYPE_QUEST == itemType:
			if app.ENABLE_MOUNT_COSTUME:
				if itemVnum == 50051 or itemVnum == 50052 or itemVnum == 50053:
					self.AppendSpace(5)
					self.AppendTextLine(localeInfo.MOUNT_COSTUME_SUMMON_ITEM_TOOLTIP, self.HIGH_PRICE_COLOR)
			for i in xrange(item.LIMIT_MAX_NUM):
				(limitType, limitValue) = item.GetLimit(i)

				if item.LIMIT_REAL_TIME == limitType:
					self.AppendMallItemLastTime(metinSlot[0])
					
		[...]

	[...]
	
	if app.ENABLE_MOUNT_COSTUME:
		def GetAffectString(self, affectType, affectValue):
			if 0 == affectType:
				return None

			if 0 == affectValue:
				return None	
				
			try:
				return self.AFFECT_DICT[affectType](affectValue)
			except TypeError:
				return "UNKNOWN_VALUE[%s] %s" % (affectType, affectValue)
			except KeyError:
				return "UNKNOWN_TYPE[%s] %s" % (affectType, affectValue)
				
	
	[...]