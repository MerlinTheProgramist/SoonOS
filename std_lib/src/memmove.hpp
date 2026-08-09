#include <stdint.h>
#include <stddef.h>

template<typename T>
T *memmove(T *dest, const T *src, size_t len){
    unsigned char *b_dst = reinterpret_cast<unsigned char*>(dest);
    const unsigned char *b_src = reinterpret_cast<const unsigned char*>(src);
    size_t b_len = len * sizeof(T);


    /* Need to check if memory regions overlaps. Then if the dest address is
     * larger than source, we need to copy backwards (or else source regions
     * ending will be overwritten by writes to dest, before they are read).
     *
     * In other cases it works identically as memcpy(). Same considerations
     * about address alignment applies here.
     */
    if ( b_dst < b_src + b_len && b_dst > b_src){
        b_src += b_len;
        b_dst += b_len;

        /* Byte-by-byte down to word-aligned. */
        for (;((size_t)b_dst & (sizeof(unsigned long)-1)) && b_len > 0;){
            b_src--, b_dst--, b_len--;
            *b_dst = *b_src;
        }

        /* Then all word-aligned */
        const uint32_t *w_src  = reinterpret_cast<const uint32_t*>(b_src);
        uint32_t *w_dst = reinterpret_cast<uint32_t*>(b_dst);
        for (;b_len >= sizeof(unsigned long);){
            w_src--, w_dst--, b_len -= sizeof(unsigned long);
            *w_dst = *w_src;
        }

        /* And byte-by-byte the rest */
        b_src = (unsigned char *)w_src;
        b_dst = (unsigned char *)w_dst;
        for (;b_len > 0;){
            b_src--, b_dst--, b_len--;
            *b_dst = *b_src;
        }
    } else {
        /* Byte-by-byte up to word-aligned. */
        for (;((size_t)b_dst & (sizeof(unsigned long)-1)) && b_len > 0; b_src++, b_dst++, b_len--){
            *b_dst = *b_src;
        }

        /* Then all word-aligned */
        unsigned long *w_src  = (unsigned long *)b_src;
        unsigned long *w_dst = (unsigned long *)b_dst;
        for (;b_len >= sizeof(unsigned long); w_src++, w_dst++, b_len -= sizeof(unsigned long)){
            *w_dst = *w_src;
        }

        /* And byte-by-byte the rest */
        b_src  = (unsigned char *)w_src;
        b_dst = (unsigned char *)w_dst;
        for (; b_len > 0; b_src++, b_dst++, b_len--){
            *b_dst = *b_src;
        }
    }
    return dest;
}
