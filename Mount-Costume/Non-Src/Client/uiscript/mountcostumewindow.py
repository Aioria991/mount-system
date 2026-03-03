import uiScriptLocale

window = {
	"name" : "MountCostumeWindow",
	"x" : 0,
	"y" : 0,

	"style" : ("movable", "float",),

	"width" : 520+6,
	"height" : 297,

	"children" :
	(
		## Board and buttons
		{
			"name" : "board",
			"type" : "board",
			"style" : ("attach",),

			"x" : 0,
			"y" : 0,

			"width" : 520+6,
			"height" : 297,

			"children" :
			(
				{
					"name" : "shop_board","type" : "image","style" : ("attach",),"x" : 10,"y" : 30,"image" : "d:/ymir work/mountcostume/shop_board.tga"
				},
				{
					"name" : "ScrollBar","type" : "scrollbar","x" : 303+5,"y" : 33,"size" : 253,
				},
				{
					"name" : "ApplyBtn","type" : "button","x" : 430,"y" : 254,"default_image" : "d:/ymir work/mountcostume/apply_normal.tga","over_image" : "d:/ymir work/mountcostume/apply_over.tga","down_image" : "d:/ymir work/mountcostume/apply_down.tga",
				},
				{
					"name" : "BonusesBtn","type" : "button","x" : 330,"y" : 254,"default_image" : "d:/ymir work/mountcostume/switch_to_bonus_normal.tga","over_image" : "d:/ymir work/mountcostume/switch_to_bonus_over.tga","down_image" : "d:/ymir work/mountcostume/switch_to_bonus_down.tga",
				},
				{
					"name" : "CostumesBtn","type" : "button","x" : 330,"y" : 254,"default_image" : "d:/ymir work/mountcostume/switch_to_costumes_normal.tga","over_image" : "d:/ymir work/mountcostume/switch_to_costumes_over.tga","down_image" : "d:/ymir work/mountcostume/switch_to_costumes_down.tga",
				},
				## TitleBar
				{"name" : "TitleBar","type" : "titlebar","style" : ("attach",),"x" : 8,"y" : 8,"width" : 520 - 15+6,"color" : "gray",
					"children" :
					(
						{ 
							"name":"TitleName", "type":"text", "x" : (520 - 15+6) / 2, "y":4, "text":uiScriptLocale.MOUNT_COSTUME_TITLE, "text_horizontal_align":"center" 
						},
					),
				},
				
			),
		},
	),
}