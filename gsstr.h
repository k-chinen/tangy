

int est_linestr(char *src, int *rwd, int *rht);

int est_sstrbb(FILE *fp, int xoid, int x, int y, int wd, int ht,
        int pos, int exhof, int exvof, int ro, int qhof, int qvof,
        int bgshape, int qbgmargin, int fgcolor, int bgcolor,
        varray_t *ssar, int ugjust, qbb_t *obb);

int sstr_heightdepth(FILE *fp, int x, int y, int wd, int ht,
        int al, int exof, int ro, int qof,
        int bgshape, int qbgmargin, int fgcolor, int bgcolor,
        varray_t *ssar, int ugjust, int opt, int *rht, int *rdp);



