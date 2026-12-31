#include <stdio.h>

#include "varray.h"
#include "word.h"

#define CEcho   printf
#define PASS    printf("%s:%d\n", __FILE__, __LINE__);

#include "sstr.h"

#include "color.h"
#include "gv.h"
#include "obj.h"
#include "font.h"
#include "tx.h"
#include "gstr.h"
#include "gsstr.h"
#include "bez.h"
#include "xcur.h"

#include "put.h"
#include "seg.h"


int
jj(int zx, int zy, int degth, int ir, int iw,
    int *ax, int *ay, int *bx, int *by)
{
    double th;
    double ph;
    double r;
    double w;

    r = ir;
    w = iw;
    th = (M_PI*degth)/180.0;
    th = D2Rf(degth);

    ph = th+M_PI/2;
    *ax = (int)(zx + r*cos(th) + w/2 *cos(ph));
    *ay = (int)(zy + r*sin(th) + w/2 *sin(ph));

    *bx = (int)(zx + r*cos(th) - w/2 *cos(ph));
    *by = (int)(zy + r*sin(th) - w/2 *sin(ph));

#if 0
    fprintf(stderr, "%s: %d,%d %d(%f) %d %d; %f %d,%d %d,%d\n",
        __func__, zx, zy, degth, th, ir, iw, ph, *ax, *ay, *bx, *by);
#endif

    return 0;
}

int
_Y_pbpoint(ns *xns, int xdir, ob *u, int *rpx, int *rpy, int *rag)
{
    int     valid=0;
    int     ik;

    double  tdir;
    double  px, py, a;
    int     ux, uy, vx, vy;
    int     tx1, ty1, tx2, ty2;
    double  mu, mv;
    double  pag, nag;
    int     pgap, bgap;
    char    astr[BUFSIZ];
    int     qsx, qsy, qex, qey;
    varray_t *sar;
    

    if(u->type==CMD_BCURVE||u->type==CMD_BCURVESELF) {
        if(u->type==CMD_BCURVE) {
            ik = solve_curve_points(u, xns,
                &mu, &mv, &ux, &uy, &tx1, &ty1, &tx2, &ty2, &vx, &vy);
        }
        else
        if(u->type==CMD_BCURVESELF) {
            ik = solve_curveself_points(u, xns,
                &mu, &mv, &ux, &uy, &tx1, &ty1, &tx2, &ty2, &vx, &vy);
        }
        else {
            abort();
        }

        Echo("%% %s: %d ik %d\n", __func__, __LINE__, ik);
        Echo("%% mu %f mv %f ux,uy %d,%d tx1,ty1 %d,%d tx2,ty2 %d,%d vx,vy %d,%d\n", mu, mv, ux, uy, tx1, ty1, tx2, ty2, vx, vy);



        ik = _bez_posdir(&px, &py, &a, 0.5,
                ux, uy, tx1, ty1, tx2, ty2, vx, vy);

        Echo("%% %s: %d ik %d\n", __func__, __LINE__, ik);

        tdir = a/rf;
        pag = tdir-90;
        nag = tdir+90;
        Echo("%% a %f, tdir %f, pag %f, nag %f\n", a, tdir, pag, nag);
    }
    else {
        sar = u->cob.segar;
        if(!sar) {
#if 1
            Echo("%% %s: oid %d no segar\n", __func__, u->oid);
#endif
            return -2;
        }
        if(sar->use!=1) {
#if 1
            Echo("%% %s: oid %d many points (%d)\n",
                __func__, u->oid, sar->use);
#endif
            if(u->cob.originalshape==0) {
                return -3;
            }
        }

        if(u->cob.originalshape==0) {
            px = (u->gsx+u->gex)/2;
            py = (u->gsy+u->gey)/2;
            Echo("%% oid %d px %f py %f\n", u->oid, px, py);
        }
        else {
            find_from(u, &qsx, &qsy);
            find_to_last(u, &qex, &qey);

            Echo("%% oid %d ox %d oy %d\n", u->oid, u->ox, u->oy);
            Echo("%% oid %d gsx %d gsy %d\n", u->oid, u->gsx, u->gsy);
            Echo("%% oid %d gex %d gey %d\n", u->oid, u->gex, u->gey);
            Echo("%% oid %d sx %d sy %d\n", u->oid, qsx, qsy);
            Echo("%% oid %d ex %d ey %d\n", u->oid, qex, qey);

            px = u->gsx+(qsx+qex)/2;
            py = u->gsy+(qsy+qey)/2;

            tdir = (180.0*atan2(qey-qsy,qex-qsx)/M_PI);
        }

        pag = tdir-90;
        nag = tdir+90;
        Echo("%% pag %f nag %f\n", pag, nag);
    }
    Echo("%% px %.2f py %.2f tdir %.2f pag %.2f nag %.2f\n",
        px, py, tdir, pag, nag);

    return 0;
}

int
_X_pbpoint(int xdir, int da, ob *u, int *px, int *py)
{
    int    rv;
    double th;
    double ph;
    int    fi;
    int    rr;
    int    kx, ky;
/*
 *     \  2
 *   +--\------+
 *   |   \     |
 * 3 |    x    | 1
 *   |         |
 *   +---------+
 *        4
 *
 *       1 r
 *   fi  2 u
 *       3 l
 *       4 d
 */

    rv = 0;
    fi = 0;
    ph = dirnormalize_positive(xdir + da);
    th = atan2(u->ht/2, u->wd/2)/rf;
    rr = sqrt( (u->ht/2)*(u->ht/2) + (u->wd/2)*(u->wd/2) );

#if 0
    fprintf(stderr, "%s: oid %d; wd x ht %d x %d, glx,rx,by,ty %d,%d,%d,%d\n",
        __func__, u->oid, u->wd, u->ht, u->glx, u->grx, u->gby, u->gty);
    fprintf(stderr, "%s: oid %d; wd x ht %d x %d, lx,rx,by,ty %d,%d,%d,%d\n",
        __func__, u->oid, u->wd, u->ht, u->lx, u->rx, u->by, u->ty);
#endif

#if 0
    kx = ( u->glx + u->grx ) / 2;
    ky = ( u->gby + u->gty ) / 2;
#endif

    if(0<=ph && ph<=th)                 { fi = 1; }
    else if(th<=ph && ph<=180-th)       { fi = 2; }
    else if(180-th<=ph && ph<=180+th)   { fi = 3; }
    else if(180+th<=ph && ph<=360-th)   { fi = 4; }
    else if(360-th<=ph)                 { fi = 1; }
    
    switch(fi) {

#if 1
    case 1: /* right side */
            rv++; *px = u->wd/2;  *py = tan(ph*rf)*(u->wd/2);
            break;
    case 3: /* left side */
            rv++; *px = -u->wd/2; *py = tan(ph*rf)*(-u->wd/2);
            break;
    case 2: /* upper side */
            rv++; *py = u->ht/2;  *px = (u->ht/2)/tan(ph*rf);
            break;
    case 4: /* bottom sude */
            rv++; *py = -u->ht/2; *px = (-u->ht/2)/tan(ph*rf);
            break;
#endif

#if 0
    case 1: /* right side */
            rv++; *px = u->grx; *py = ky + tan(ph*rf)*(*px-kx);
            break;
    case 3: /* left side */
            rv++; *px = u->glx; *py = ky + tan(ph*rf)*(*px-kx);
            break;
    case 2: /* upper side */
            rv++; *py = u->gty; *px = (*py-ky)/tan(ph*rf)+kx;
            break;
    case 4: /* bottom sude */
            rv++; *py = u->gby; *px = (*py-ky)/tan(ph*rf)+kx;
            break;
#endif


    default:
#if 0
        Error("normal line of oid %d does not touch bbox; ph %.2f th %.2f\n",
                u->oid, ph, th);
#endif
            Error("miss cross point oid %d, ph %.2f th %.2f\n",
                u->oid, ph, th);
            break;
    }

#if 0
    fprintf(stderr, "%s: th %.1f, ph %.1f, fi %d, rr %d, kx %d, ky %d; px %d py %d ; rv %d\n",
        __func__, th, ph, fi, rr, kx, ky, *px, *py, rv);
#endif

    return rv;
}


int
_est_portproject(int inag, ob *u, int px, int py,
    int *ax, int *ay, int *bx, int *by,
    int *cx, int *cy, int *dx, int *dy)
{
    double  nag;
    int     ik;
    int     pgap;
    int     psw;
    int     dmyh;

    nag  = (int)inag;

    pgap = def_pbstrgap;
    pgap += u->cob.outlinethick/2;

    if(u->cob.portstr) {
        ik = est_strwh("", FF_SERIF, u->cob.portstr, &psw, &dmyh);
    }
    else {
        psw = 0;
    }
#if 0
    psw = psw*def_textheight/100;
#endif
    psw = (psw+25)*def_textheight/100; /* add 1/4 char margin */

    ik = jj(px, py, nag, pgap, def_textheight,
            ax, ay, bx, by);

    ik = jj(px, py, nag, pgap+psw,   def_textheight,
            cx, cy, dx, dy);

    return 0;
}

int
_est_boardproject(int inag, ob *u, int px, int py,
    int *ax, int *ay, int *bx, int *by,
    int *cx, int *cy, int *dx, int *dy)
{
    double  nag;
    int     ik;
    int     bgap;
    int     bsw;
    int     dmyh;

    nag  = (int)inag;

    bgap = def_pbstrgap;
    bgap += u->cob.outlinethick/2;

    if(u->cob.boardstr) {
        ik = est_strwh("", FF_SERIF, u->cob.boardstr, &bsw, &dmyh);
    }
    else {
        bsw = 0;
    }

#if 0
    bsw = bsw*def_textheight/100;
#endif
    bsw = (bsw+25)*def_textheight/100; /* add 1/4 char margin */

    ik = jj(px, py, nag, bgap, def_textheight,
            ax, ay, bx, by);

    ik = jj(px, py, nag, bgap+bsw,   def_textheight,
            cx, cy, dx, dy);

    return 0;
}


/*
 * solve anchor of port/board on glue which has its own path
 *   - it is middle of the segment (line, arc or curve)
 *     which holds the half of path length
 *   - rx,ry is local; add gsx,gsy to get global one
 *   - rdir is drawing direction at there
 *   - idir is direction before the path
 *   - return 0 and touch nothing when the path has no length
 */
int
solve_gluemid(ob *u, int idir, int *rx, int *ry, double *rdir)
{
    varray_t *sar;
    seg      *e;
    int       i, k, pass;
    int       x, y, nx, ny, ix, iy;     /* current, next and initial */
    int       cdir, sn;
    double    mx, my, md;               /* middle of segment */
    double    len, sum, half;
    double    ax, ay, bx, by;

    sar  = u->cob.segar;
    half = 0;
    if(!sar) {
        return 0;
    }

    /* 1st pass: measure length, 2nd pass: find the segment */
    for(pass=0;pass<2;pass++) {
        x = y = ix = iy = 0;
        cdir = idir;
        sum  = 0;

        for(i=0;i<sar->use;i++) {
            e = (seg*)sar->slot[i];
            if(!e) {
                continue;
            }

            switch(e->ptype) {
            case OA_DIR:    cdir  = e->ang;     continue;
            case OA_INCDIR: cdir += e->ang;     continue;
            case OA_DECDIR: cdir -= e->ang;     continue;

            case OA_MOVETO:
                x = ix = e->x1;
                y = iy = e->y1;
                continue;

            case OA_RLINETO:
            case OA_FORWARD:
            case OA_ENDCLOSE:
                if(e->ptype==OA_ENDCLOSE)       { nx = ix;      ny = iy;      }
                else if(e->coordtype==ABS_COORD){ nx = e->x1;   ny = e->y1;   }
                else                            { nx = x+e->x1; ny = y+e->y1; }
                len = sqrt((double)(nx-x)*(nx-x) + (double)(ny-y)*(ny-y));
                if(len<=0) {
                    continue;
                }
                mx   = (x+nx)/2;
                my   = (y+ny)/2;
                md   = (180.0*atan2(ny-y,nx-x)/M_PI);
                cdir = (int)md;
                break;

            case OA_ARC:
            case OA_ARCN:
                sn   = (e->ptype==OA_ARC) ? 1 : -1;
                len  = e->rad*e->ang*rf;
                ax   = x + e->rad*cos((cdir+90*sn)*rf);
                ay   = y + e->rad*sin((cdir+90*sn)*rf);
                md   = cdir + sn*e->ang/2.0;
                mx   = ax + e->rad*cos((md-90*sn)*rf);
                my   = ay + e->rad*sin((md-90*sn)*rf);
                cdir = cdir + sn*e->ang;
                nx   = ax + e->rad*cos((cdir-90*sn)*rf);
                ny   = ay + e->rad*sin((cdir-90*sn)*rf);
                break;

            case OA_RCURVETO:
                len = 0;
                ax  = x;
                ay  = y;
                for(k=1;k<=10;k++) {
                    _bez_pos(&bx, &by, k/10.0, x, y, x+e->x1, y+e->y1,
                        x+e->x2, y+e->y2, x+e->x3, y+e->y3);
                    len += sqrt((bx-ax)*(bx-ax) + (by-ay)*(by-ay));
                    ax = bx;
                    ay = by;
                }
                _bez_posdir(&mx, &my, &md, 0.5, x, y, x+e->x1, y+e->y1,
                        x+e->x2, y+e->y2, x+e->x3, y+e->y3);
                md   = md/rf;
                nx   = x+e->x3;
                ny   = y+e->y3;
                cdir = (int)(atan2(e->y3-e->y2, e->x3-e->x2)/rf);
                break;

            default:        /* join, skip, marks and so on */
                continue;
            }

            sum += len;
            if(pass==1 && sum>=half-1) {
                *rx   = (int)mx;
                *ry   = (int)my;
                *rdir = md;
                return 1;
            }
            x = nx;
            y = ny;
        }

        half = sum/2;
        if(half<=0) {
            return 0;
        }
    }

    return 0;
}


/*
 * estimate bounding box of port/board string
 *   - obb is relative to center of the object (gx,gy)
 *   - obb is empty (cc==0) when it returns negative value
 *   - keep consistency with epsdraw_portboard()
 */
int
est_portboardbb(ns *xns, int gggtdir, ob *u, int xside, qbb_t *obb)
{
    int     valid=0;
    int     ik;
    
    int     ang;            /* direction from object to string */
    int     srot;           /* additional rotation of string */
    int     cen;            /* distance to center of string */
    int     hlen;           /* half length of string with margin */
    int     sx, sy;         /* center of string */
    int     ax, ay, bx, by;
    int     cx, cy, dx, dy;

    int     gap;
    int     swid;
    int     shei;

    double  tdir;
    double  px, py, a;
    int     ipx, ipy;
    int     ux, uy, vx, vy;
    int     tx1, ty1, tx2, ty2;
    double  mu, mv;
    double  pag, nag;
    char    astr[BUFSIZ];
    int     qsx=0, qsy=0, qex=0, qey=0;
    int     qmx=0, qmy=0;
    varray_t *sar;
    int     old_t_;

#if 0
    old_t_ = _t_;
    _t_ = 1;
#endif

#if 0
    fflush(stdout);
    Echo("%s: dir %d u %p oid %d type %d glue? %d\n",
        __func__, gggtdir, u, u->oid, u->type, ISGLUE(u->type));
#endif

    qbb_reset(obb);

    if(xside==OA_PORT&& !(u->cob.portstr)) {
        Error("%s: null string in port of oid %d\n", __func__, u->oid);
        return -1;
    }
    if(xside==OA_BOARD&& !(u->cob.boardstr)) {
        Error("%s: null string in board of oid %d\n", __func__, u->oid);
        return -1;
    }

    if(!ISGLUE(u->type)) 
        goto not_glue;

its_glue:
    if(u->type==CMD_BCURVE||u->type==CMD_BCURVESELF) {
        if(u->type==CMD_BCURVE) {
            ik = solve_curve_points(u, xns,
                &mu, &mv, &ux, &uy, &tx1, &ty1, &tx2, &ty2, &vx, &vy);
        }
        else
        if(u->type==CMD_BCURVESELF) {
            ik = solve_curveself_points(u, xns,
                &mu, &mv, &ux, &uy, &tx1, &ty1, &tx2, &ty2, &vx, &vy);
        }
        else {
            abort();
        }

        Echo("%% %s: %d ik %d\n", __func__, __LINE__, ik);
        Echo("%% mu %f mv %f ux,uy %d,%d tx1,ty1 %d,%d tx2,ty2 %d,%d vx,vy %d,%d\n", mu, mv, ux, uy, tx1, ty1, tx2, ty2, vx, vy);


        ik = _bez_posdir(&px, &py, &a, 0.5,
                ux, uy, tx1, ty1, tx2, ty2, vx, vy);

        Echo("%% px,py %f,%f a %f\n", px, py, a);

#if 1
 {
        int x1, y1, x2, y2;
        int zx, zy;
        __solve_fandt(xns, u, u->cob.segopar, 1, &x1, &y1, &x2, &y2);
        zx = (x1+x2)/2;
        zy = (y1+y2)/2;
            Echo("%% zx,zy %d,%d\n", zx, zy);
        px = px - zx;
        py = py - zy;
            Echo("%% px,py %f,%f a %f again\n", px, py, a);
 }
#endif


        Echo("%% %s: %d ik %d\n", __func__, __LINE__, ik);

        tdir = a/rf;
        pag = tdir-90;
        nag = tdir+90;
        Echo("%% a %f, tdir %f, pag %f, nag %f\n", a, tdir, pag, nag);
        u->cob._dbginfo |= (1 << (xside-OA_PORT)*4);
    }
    else {
        sar = u->cob.segar;
        if(!sar) {
#if 1
            Echo("%% %s: oid %d no segar\n", __func__, u->oid);
#endif
            return -2;
        }
        Echo("%% %s: oid %d sar %p use %d original? %d\n",
            __func__, u->oid, sar, sar->use, u->cob.originalshape);
#if 0
        if(sar->use!=1) {
            Echo("%% %s: oid %d many points (%d)\n",
                __func__, u->oid, sar->use);
            if(u->cob.originalshape==0) {
                return -3;
            }
        }
#endif

        if(u->cob.originalshape==0) {
            tdir = gggtdir;
#if 0
            px = (u->gsx+u->gex)/2;
            py = (u->gsy+u->gey)/2;
#endif
            px = (u->sx+u->ex)/2;
            py = (u->sy+u->ey)/2;
            Echo("%% oid %d px %f py %f\n", u->oid, px, py);
            u->cob._dbginfo |= (4 << (xside-OA_PORT)*4);
        }
        else {
            find_from(u, &qsx, &qsy);
            find_to_last(u, &qex, &qey);

            Echo("%% oid %d ox %d oy %d\n", u->oid, u->ox, u->oy);
            Echo("%% oid %d gsx %d gsy %d\n", u->oid, u->gsx, u->gsy);
            Echo("%% oid %d gex %d gey %d\n", u->oid, u->gex, u->gey);
            Echo("%% oid %d from sx %d sy %d\n", u->oid, qsx, qsy);
            Echo("%% oid %d to   ex %d ey %d\n", u->oid, qex, qey);

#if 0
            px = u->gsx+(qsx+qex)/2;
            py = u->gsy+(qsy+qey)/2;
#endif
#if 0
            px = (qsx+qex)/2;
            py = (qsy+qey)/2;
#endif
            /* center of object is that of its bounding box */
            tdir = gggtdir;
            solve_gluemid(u, gggtdir, &qmx, &qmy, &tdir);
            px = u->sx + qmx - (u->lx+u->rx)/2;
            py = u->sy + qmy - (u->by+u->ty)/2;

            u->cob._dbginfo |= (5 << (xside-OA_PORT)*4);
        }

        pag = tdir-90;
        nag = tdir+90;
        Echo("%% pag %f nag %f\n", pag, nag);
    }
    goto posfix;


not_glue:
    tdir = gggtdir;
    ik = _X_pbpoint(gggtdir, (xside==OA_BOARD) ? -90 : 90, u, &ipx, &ipy);
    if(!ik) {
        return -4;
    }
#if 0
    fflush(stdout);
    fprintf(stdout,"_X_pbpoint ik %d\n", ik);
#endif
    px = ipx;
    py = ipy;
    if(xside==OA_PORT)  { u->cob.portzx = ipx;  u->cob.portzy = ipy;  }
    if(xside==OA_BOARD) { u->cob.boardzx = ipx; u->cob.boardzy = ipy; }
    u->cob._dbginfo |= (3 << (xside-OA_PORT)*4);

    goto posfix;

posfix:

    Echo("%% posfix oid %d, px %.2f py %.2f tdir %.2f\n",
        u->oid, px, py, tdir);


    gap  = def_pbstrgap;
    swid = 0;
    shei = 100;
    ang  = 0;
    srot = 0;

    /* epsdraw_portboard() uses thickness and offset for glue only */
    if(ISGLUE(u->type)) {
        gap += u->cob.outlinethick/2;
        if(xside==OA_PORT)  { gap += u->cob.portoffset;  }
        if(xside==OA_BOARD) { gap += u->cob.boardoffset; }
    }

    if(xside==OA_PORT) {
        ang  = (int)(tdir+90);
        srot = u->cob.portrotate;
        ik = est_linestr(u->cob.portstr, &swid, &shei);
        Echo(" '%s' -> swid %d\n", u->cob.portstr, swid);
    }
    if(xside==OA_BOARD) {
        ang  = (int)(tdir-90);
        srot = u->cob.boardrotate;
        ik = est_linestr(u->cob.boardstr, &swid, &shei);
        Echo(" '%s' -> swid %d\n", u->cob.boardstr, swid);
    }


    cen  = gap + swid*def_textheight/200;
    hlen = (swid+50)*def_textheight/200; /* add 1/4 char margin to each end */

    /* taller than usual when size or scale is specified */
    shei = (shei>100) ? def_textheight*shei/100 : def_textheight;

    /* same order as xlrshow and xrrshow; shift to center, then rotate */
    sx = (int)(px + cen*cos(ang*rf));
    sy = (int)(py + cen*sin(ang*rf));

    ik = jj(sx, sy, ang+srot, -hlen, shei,
            &ax, &ay, &bx, &by);

    ik = jj(sx, sy, ang+srot,  hlen, shei,
            &cx, &cy, &dx, &dy);

    qbb_mark(obb, ax, ay);
    qbb_mark(obb, bx, by);
    qbb_mark(obb, cx, cy);
    qbb_mark(obb, dx, dy);

    Echo("%s: out oid %d; ik %d dbg %02x ang %d srot %d %d,%d %d,%d %d,%d %d,%d\n",
        __func__, u->oid,
        ik, u->cob._dbginfo, ang, srot, ax, ay, bx, by, cx, cy, dx, dy);

#if 0
    _t_ = old_t_;
#endif

    return 0;
}
