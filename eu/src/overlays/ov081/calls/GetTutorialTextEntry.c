extern void *GetPackedFileEntry();
extern int gTutorialMenuGlobalStorage;

void *GetTutorialTextEntry(int arg0) {
    return GetPackedFileEntry(gTutorialMenuGlobalStorage + 8, arg0);
}
