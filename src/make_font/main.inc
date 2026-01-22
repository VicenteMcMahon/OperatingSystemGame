struc INT8 {
    . db ?
}
struc INT16 {
    align 2
    . dw ?
}
struc INT32 {
    align 4
    . dd ?
}
struc INT64 {
    align 8
    . dq ?
}
struc INTN {
    align 8
    . dq ?
}
struc PTR {
    align 8
    . dq ?
}

macro struct name {
    virtual at 0
        name name
    end virtual
}

struc STAT {
    .st_dev          INT64
    .st_ino          INT64
    .st_nlink        INT64
    .st_mode         INT32
    .st_uid          INT32
    .st_gid          INT32
    .__pad0          INT32
    .st_rdev         INT64
    .st_size         INT64
    .st_blksize      INT64
    .st_blocks       INT64
    .st_atime        INT64
    .st_atime_nsec   INT64
    .st_mtime        INT64
    .st_mtime_nsec   INT64
    .st_ctime        INT64
    .st_ctime_nsec   INT64
    .__unused1       INT64
    .__unused2       INT64
    .__unused3       INT64
    .size_of_struct  db ?
}
struct STAT

ARGUMENT_COUNT = 3
FONT_PIXELS = 5*9*26*2