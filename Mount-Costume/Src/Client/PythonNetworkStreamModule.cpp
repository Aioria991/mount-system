[...]

#ifdef ENABLE_MOUNT_COSTUME
PyObject* netCallMountCostumePacket(PyObject* poSelf, PyObject* poArgs)
{
	CPythonNetworkStream& rns = CPythonNetworkStream::Instance();
	rns.CallMountCostumePacket();

	return Py_BuildNone();
}
#endif

[...]

void initnet()
{
	static PyMethodDef s_methods[] =
	{
		[...]

#ifdef ENABLE_MOUNT_COSTUME
		{ "CallMountCostumePacket",			netCallMountCostumePacket,			METH_VARARGS },
#endif
		[...]

		{ NULL,										NULL,										NULL },
	};

	[...]
}
