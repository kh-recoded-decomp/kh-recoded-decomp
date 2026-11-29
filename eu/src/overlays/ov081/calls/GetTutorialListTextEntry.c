extern const void *GetPackedFileEntry();
extern int gTutorialMenuGlobalStorage;

const void *GetTutorialListTextEntry(int arg0) {
    return GetPackedFileEntry(gTutorialMenuGlobalStorage + 20, arg0);
}
