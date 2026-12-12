//<----- keep the demo usable when the PNG decoder is disabled.

/*========================================================================*/

//<----- original 16 by 16 indexed-color artwork. each icon occupies one atlas subregion.
static const char *const demo_art[ICON_COUNT][16] = {
    {
        "  kkkkkkkkkkk   ", "  kWWWWWWWWWSk  ", "  kWkkkkkkkWSk  ", "  kWkbbbcCkWSk  ",
        "  kWkbbcCCkWSk  ", "  kWkbcCCCkWSk  ", "  kWkcCCCWkWSk  ", "  kWkkkkkkkWSk  ",
        "  kWSSSSSSSWSk  ", "  kSSSSSSSSSSk  ", "   kkkkSSkkkk   ", " kWWWWWWWWWWWk  ",
        " kWSSSSSSSSSSSk ", " kWSSSkkkkkGSsk ", " kssssssssssssk ", "  kkkkkkkkkkkkk "
    },{
        "                ", "                ", "     kkkkkkkkk  ", "    kWWWWWWWSsk ",
        "   kWWWWWWWSssk ", "  kWWWWWWWSSssk ", " kWWWWWWWSSSSsk ", "kWWWWWWWWWWWssk ",
        "kWSSSSSSSSSSSsk ", "kWSkkkkkkkSSGsk ", "kWSSSSSSSSSSssk ", "kssssssssssssk  ",
        " kkkkkkkkkkkk   ", "                ", "                ", "                "
    },{
        "                ", "                ", "  kkkkk         ", " kWYYYWkkkkkk   ",
        " kWYYYYYYYYYsk  ", " kWYYYYYYYYYsk  ", " kWkkkkkkkkkkkk ", " kWkWWWWWWWWWYk ",
        " kkWYYYYYYYYYsk ", " kWYYYYYYYYYsk  ", " kWYYYYYYYYYsk  ", " kYYYYYYYYYsk   ",
        " ksYYYYYYYssk   ", " ksssssssssk    ", "  kkkkkkkkk     ", "                "
    },{
        " kkkkkkkkkkkk   ", " kWWWWWWWWWWsk  ", " kWsssssssssSk  ", " kWskbbbbbcSsk  ",
        " kWskbbcCCCSsk  ", " kWskbbCWWCSsk  ", " kWskbcCWCCSsk  ", " kWskcCCCCCSsk  ",
        " kWsSSSSSSSSsk  ", " kWSSSSSSGSSsk  ", " ksssssssssssk  ", "  kkkkkSskkkk   ",
        "     kWSSsk     ", "    kWWSSssk    ", "    kssssssk    ", "     kkkkkk     "
    },{
        "   kkkkkkkk     ", "   kWWWWWWsk    ", "   kWWWWWWsWk   ", "   kWWWWWWsssk  ",
        "   kWWWWWWWWWk  ", "   kWbbbbbbWWk  ", "   kWWWWWWWWWk  ", "   kWsssssssWk  ",
        "   kWWWWWWWWWk  ", "   kWsssssssWk  ", "   kWWWWWWWWWk  ", "   kWsssssWWWk  ",
        "   kWWWWWWWWWk  ", "   kWWWWWWWWWk  ", "   ksssssssssk  ", "   kkkkkkkkkkk  "
    },{
        " kkkkkkkk       ", " kWWWWWSsk      ", " kWkbbbWsk      ", " kWkbcCWsk      ",
        " kWkCCCWsk      ", " kWSSSSSsk      ", "  kkkkkkk       ", "  kWSSssk       ",
        "   kkkkkskkkkk  ", "      k kWCCWsk ", "      k kWCCWsk ", "      k kWSSSsk ",
        "  kkkkWk kkkkk  ", "  bbbWWWbbkWsk  ", "      W   kkkk  ", "                "
    },{
        "                ", " kkkkkkkkkkkkkk ", " kWWWWWWWWWWWsk ", " kWbbbbbbbbbbsk ",
        " kWbYYbbbbbbbsk ", " kWbYYbbbbCbbsk ", " kWbbbbbbCWCbsk ", " kWbbCbbCWWWCsk ",
        " kWbCWCCGGGGGsk ", " kWCWWCGGGGGGsk ", " kWGGGGGGGGGGsk ", " kWccccccccccsk ",
        " kWsssssssssssk ", " kkkkkkkkkkkkkk ", "                ", "                "
    },{
        "   kkkkkkkkkk   ", "   kWWWWWWWSWk  ", "   kWWWWWWWsSk  ", "   kWWWWWWWkkk  ",
        "   kWWWWWWWWWk  ", "   kWWWWWbbWWk  ", "   kWWWWWbbWWk  ", "   kWWbbWbbWWk  ",
        "   kWWbbWbbWWk  ", "   kWGbbWbbWWk  ", "   kWGbbWbbWWk  ", "   kWkkkkkkWWk  ",
        "   kWWWWWWWWWk  ", "   kWWWWWWWWWk  ", "   ksssssssssk  ", "   kkkkkkkkkkk  "
    }
};

/*========================================================================*/

static s_w95_color demo_pixel(char p){
    switch(p){
        case 'k': return 0x101010ffu;
        case 'W': return 0xffffffffu;
        case 'S': return 0xc0c0c0ffu;
        case 's': return 0x808080ffu;
        case 'Y': return 0xffff80ffu;
        case 'G': return 0x20dd40ffu;
        case 'b': return 0x000080ffu;
        case 'c': return 0x008080ffu;
        case 'C': return 0x55ddddffu;
        default: return 0u;
    }
}

/*========================================================================*/

static s_w95_texture demo_atlas(s_w95_glfw *backend){
    uint8_t pixels[16 * ICON_COUNT * 16 * 4];

    for(int y = 0; y < 16; ++y){
        for(int icon = 0; icon < ICON_COUNT; ++icon){
            for(int x = 0; x < 16; ++x){
                s_w95_color c = demo_pixel(demo_art[icon][y][x]);
                size_t i = (size_t)(y * ICON_COUNT * 16 + icon * 16 + x) * 4u;
                pixels[i] = (uint8_t)(c >> 24);
                pixels[i + 1] = (uint8_t)(c >> 16);
                pixels[i + 2] = (uint8_t)(c >> 8);
                pixels[i + 3] = (uint8_t)c;
            }
        }
    }

    return w95_glfw_texture(backend, ICON_COUNT * 16, 16, pixels);
}

/*========================================================================*/

static s_w95_image demo_icon(const s_demo *app, int index, int size){
    return (s_w95_image){app->icons, size, size, (float)index / ICON_COUNT, 0.0f, (float)(index + 1) / ICON_COUNT, 1.0f};
}
