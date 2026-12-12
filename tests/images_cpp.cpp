#include "../w95.h"
#include <cassert>
#include <cstring>

#ifndef W95_NO_IMAGES

/*========================================================================*/

static void check_format(e_w95_image_format format, bool encode, bool decode){
    uint8_t rgb[] = {17, 91, 145};
    s_w95_bitmap src = {rgb, 1, 1, 3, 8, 3, 3, {}};
    s_w95_bitmap result = {};
    s_w95_image_buffer buffer = {};
    const char *error = nullptr;
    assert(w95_image_encode(format, &src, &buffer, nullptr, &error) == encode);

    if(!encode){
        assert(error && std::strstr(error, "disabled"));
        return;
    }

    assert(!error && buffer.size);
    assert(w95_image_decode(buffer.data, buffer.size, &result, nullptr, &error) == decode);

    if(decode){
        assert(!error && result.width == 1 && result.channels == 3);

        if(format == W95_IMAGE_PNG){
            assert(!std::memcmp(result.pixels, rgb, sizeof(rgb)));
        }
    }else{
        assert(error && std::strstr(error, "disabled"));
    }

    w95_bitmap_free(&result);
    w95_image_buffer_free(&buffer);
}
#endif

/*========================================================================*/

int main(){
    s_w95 *ctx = w95_create(nullptr);
    assert(ctx);
    w95_destroy(ctx);

#ifndef W95_NO_IMAGES
    bool png_encode = true, png_decode = true, jpeg_encode = true, jpeg_decode = true;
#ifdef W95_NO_PNG_ENCODE
    png_encode = false;
#endif
#ifdef W95_NO_PNG_DECODE
    png_decode = false;
#endif
#ifdef W95_NO_JPEG_ENCODE
    jpeg_encode = false;
#endif
#ifdef W95_NO_JPEG_DECODE
    jpeg_decode = false;
#endif
    check_format(W95_IMAGE_PNG, png_encode, png_decode);
    check_format(W95_IMAGE_JPEG, jpeg_encode, jpeg_decode);
#endif

    return 0;
}
