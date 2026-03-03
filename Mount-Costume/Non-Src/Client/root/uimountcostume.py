import ui
import app
import chat
import net
import wndMgr
import math
import event
import uiScriptLocale
import uiToolTip
import item
import constInfo
import chr
import player
import nonplayer
import localeInfo
import wndMgr
import renderTarget

MOUNTCOSTUMES_COUNT = 7
MOUNTBONUSES_COUNT = 8
BOARD_COUNT = 6	

RENDER_TARGET_INDEX = 1
	
class MountCostume(ui.ScriptWindow):
	def __init__(self):
		ui.ScriptWindow.__init__(self)
		self.tooltipItem = uiToolTip.ItemToolTip()
		self.tooltipItem.HideToolTip()
		self.current_page = 0
		self.selected_mount_idx = -1
		self.selected_mount_bonus_idx = -1
		self.item = {}
		self.tab = {}
		self.text = {}
		
		self.MountCostumeData = [
			#mount_vnum, price_vnum, price_count
			[20201, 50056, 5],
			[20202, 50056, 10],
			[20204, 50056, 20],
			[20208, 50056, 50],
			[20212, 50056, 120],
			[20207, 50056, 150],
			[20211, 50056, 200],
		]
		
		self.MountCostumeBonusesData = [
			#bonus_vnum, bonus_value
			[1, 500, 50056, 1],
			[2, 500, 50056, 1],
			[3, 10, 50056, 1],
			[4, 10, 50056, 1],
			[5, 10, 50056, 1],
			[6, 10, 50056, 1],
			[7, 10, 50056, 1],
			[8, 10, 50056, 1],
		]
		
		self.LoadWindow()

	def __del__(self):
		ui.ScriptWindow.__del__(self)
		
	def LoadPage(self):
		if self.current_page == 0:
			self.ScrollBar.SetMiddleBarSize(float(BOARD_COUNT) / MOUNTCOSTUMES_COUNT)
		elif self.current_page == 1:
			self.ScrollBar.SetMiddleBarSize(float(BOARD_COUNT) / MOUNTBONUSES_COUNT)

		for i in range(BOARD_COUNT):
			self.MakeButton(
				i,\
				self.board,\
				13, 33 + (41 * i)
			)
			
		ui.ScriptWindow.Show(self)		
		
	def Open(self):
		self.LoadWindow()	
		
		if self.current_page == 0:
			self.ScrollBar.SetMiddleBarSize(float(BOARD_COUNT) / MOUNTCOSTUMES_COUNT)
		elif self.current_page == 1:
			self.ScrollBar.SetMiddleBarSize(float(BOARD_COUNT) / MOUNTBONUSES_COUNT)

		for i in range(BOARD_COUNT):
			self.MakeButton(
				i,\
				self.board,\
				13, 33 + (41 * i)
			)
			
		self.SetCenterPosition()
		renderTarget.SelectModel(RENDER_TARGET_INDEX, self.GetCurrentMountCostume())
		ui.ScriptWindow.Show(self)
		
	def LoadWindow(self):	
		try:
			PythonScriptLoader = ui.PythonScriptLoader()
			PythonScriptLoader.LoadScriptFile(self, "UIScript/MountCostumeWindow.py")
		except:
			import exception
			exception.Abort("MountCostumeWindow.LoadWindow.LoadObject")
		try:
			self.titleBar = self.GetChild("TitleBar")
			self.board = self.GetChild("board")
			self.apply_btn = self.GetChild("ApplyBtn")	
			self.bonuses_btn = self.GetChild("BonusesBtn")
			self.costumes_btn = self.GetChild("CostumesBtn")
			self.ScrollBar = self.GetChild("ScrollBar")
			self.ScrollBar.SetScrollEvent(ui.__mem_func__(self.OnScroll))	
		except:
			import exception
			exception.Abort("MountCostumeWindow.__LoadWindow.BindObject")
	
		self.chrRenderer =  ui.RenderTarget()
		self.chrRenderer.SetParent(self.board)
		self.chrRenderer.SetSize(190,210)
		self.chrRenderer.SetPosition(325, 33)
		self.chrRenderer.SetRenderTarget(RENDER_TARGET_INDEX)
		renderTarget.SetBackground(RENDER_TARGET_INDEX, "d:/ymir work/ui/game/myshop_deco/model_view_bg.sub")
		renderTarget.SetVisibility(RENDER_TARGET_INDEX, True)	
		
		self.apply_btn.SetEvent(ui.__mem_func__(self.OnClickApplyButton))
		self.bonuses_btn.SetEvent(ui.__mem_func__(self.OnClickBonusesButton))
		self.costumes_btn.SetEvent(ui.__mem_func__(self.OnClickCostumesButton))
		self.titleBar.SetCloseEvent(ui.__mem_func__(self.Close))
		
		self.apply_btn.Show()
		self.bonuses_btn.Show()
		self.costumes_btn.Show()
		self.chrRenderer.Show()
		
	def GetCurrentMountCostume(self):
		return constInfo.CURRENT_MOUNT_VNUM
		
	def OnClickMountCostume(self, costume_idx):
		renderTarget.SelectModel(RENDER_TARGET_INDEX, self.MountCostumeData[costume_idx][0])
		self.selected_mount_idx = costume_idx
		chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.MOUNT_COSTUME_SELECTED_MOUNT % str(nonplayer.GetMonsterName(self.MountCostumeData[costume_idx][0])))
		
	def OnClickMountBonus(self, bonus_idx):
		self.selected_mount_bonus_idx = bonus_idx
		chat.AppendChat(chat.CHAT_TYPE_INFO, localeInfo.MOUNT_COSTUME_SELECTED_BONUS % str(self.tooltipItem.GetAffectString(self.MountCostumeBonusesData[bonus_idx][0], self.MountCostumeBonusesData[bonus_idx][1])))
		
	def OnClickBonusesButton(self):
		self.current_page = 1
		self.item = {}
		self.tab = {}
		self.text = {}		
		self.LoadPage()
		
	def OnClickCostumesButton(self):
		self.current_page = 0
		self.item = {}
		self.tab = {}
		self.text = {}		
		self.LoadPage()		
		
	def OnClickApplyButton(self):
		if self.selected_mount_idx >= 0:
			net.SendChatPacket("/mountcostume %i" % int(self.selected_mount_idx))
		if self.selected_mount_bonus_idx >= 0:
			net.SendChatPacket("/mountbonus %i" % int(self.selected_mount_bonus_idx))	
		
	def OnScroll(self):
		global BOARD_COUNT
		
		if self.current_page == 0:
			pos = int(self.ScrollBar.GetPos() * (MOUNTCOSTUMES_COUNT - BOARD_COUNT))
		elif self.current_page == 1:
			pos = int(self.ScrollBar.GetPos() * (MOUNTBONUSES_COUNT - BOARD_COUNT))
		
		for i in xrange(BOARD_COUNT):
			realPos = i + pos
			self.MakeButton(
				realPos,\
				self.board,\
				13, 33 + (41 * i)
			)

	def MakeButton(self, index, parent, x, y):
		self.tab[index] = ui.MakeButton(parent, x, y, False, "d:/ymir work/mountcostume/", "tab_normal.tga", "tab_select.tga", "tab_normal.tga")

		self.text[index] = ui.TextLine()
		self.text[index].SetParent(self.tab[index])
		self.text[index].SetPosition(15, 10)
		self.text[index].SetFontName("Tahoma:16")
		
		if self.current_page == 0:
			self.tab[index].SetEvent(ui.__mem_func__(self.OnClickMountCostume), index)
			self.text[index].SetText(nonplayer.GetMonsterName(self.MountCostumeData[index][0]))
			
			self.item[index] = ui.MakeGridSlot(self.tab[index], 217+28+7, 2+4, self.MountCostumeData[index][1], self.MountCostumeData[index][2])
		
		elif self.current_page == 1:
			self.tab[index].SetEvent(ui.__mem_func__(self.OnClickMountBonus), index)
			self.text[index].SetText("%s" % self.tooltipItem.GetAffectString(self.MountCostumeBonusesData[index][0], self.MountCostumeBonusesData[index][1]))
			
			self.item[index] = ui.MakeGridSlot(self.tab[index], 217+28+7, 2+4, self.MountCostumeBonusesData[index][2], self.MountCostumeBonusesData[index][3])
		
		self.item[index].SetOverInItemEvent(lambda slotindex = index : self.OverInItem(index))
		self.item[index].SetOverOutItemEvent(ui.__mem_func__(self.OverOutItem))		
		self.text[index].Show()
		
	def OnUpdate(self):
		if self.current_page == 0:
			self.costumes_btn.Hide()
			self.bonuses_btn.Show()
		elif self.current_page == 1:
			self.costumes_btn.Show()
			self.bonuses_btn.Hide()
		
		
	def SetItemToolTip(self, tooltipItem):
		self.tooltipItem = tooltipItem
		
	def OverInItem(self, index):
		if 0 != self.tooltipItem:
			self.tooltipItem.SetItemToolTip(self.MountCostumeData[index][1])

	def OverOutItem(self):
		if self.tooltipItem:
			self.tooltipItem.HideToolTip()
		
	def OnPressEscapeKey(self):
		self.Close()
		return True

	def Close(self):
		if self.tooltipItem:
			self.tooltipItem.HideToolTip()
		renderTarget.SetVisibility(RENDER_TARGET_INDEX, False)
		self.selected_mount_idx = -1
		self.selected_mount_bonus_idx = -1
		self.current_page = 0
		self.Hide()
		return True
		

	def Destroy(self):
		self.ClearDictionary()
		self.tooltipItem = None	