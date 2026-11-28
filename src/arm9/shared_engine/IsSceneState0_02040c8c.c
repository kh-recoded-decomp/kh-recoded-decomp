extern int Game_PollSceneAlive(int a, int b);
int IsSceneState0_02040c8c(int a, int b)
{
    return Game_PollSceneAlive(a, b) == 0;
}
