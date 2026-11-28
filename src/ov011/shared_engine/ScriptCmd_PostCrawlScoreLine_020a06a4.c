extern int QueryActiveStateOrDelegate(void *arg, void *cmd);
extern int Ov022_GetEntryField66();
extern int Ov002_PostCrawlScoreLine();

int ScriptCmd_PostCrawlScoreLine_020a06a4(int arg0, void *arg1) {
    Ov002_PostCrawlScoreLine(Ov022_GetEntryField66(QueryActiveStateOrDelegate(arg0, arg1)));
    return 1;
}
