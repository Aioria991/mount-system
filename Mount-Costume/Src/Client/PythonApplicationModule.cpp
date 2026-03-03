[...]

#ifdef ENABLE_COSTUME_SYSTEM
	PyModule_AddIntConstant(poModule, "ENABLE_COSTUME_SYSTEM",	1);
#else
	PyModule_AddIntConstant(poModule, "ENABLE_COSTUME_SYSTEM",	0);
#endif

#ifdef ENABLE_MOUNT_COSTUME
	PyModule_AddIntConstant(poModule, "ENABLE_MOUNT_COSTUME",	1);
#else
	PyModule_AddIntConstant(poModule, "ENABLE_MOUNT_COSTUME",	0);
#endif

[...]