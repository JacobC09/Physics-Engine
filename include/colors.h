#pragma once

#include "raylib.h"

// Tailwind CSS v4 default palette (26 families, 11 shades each).
// Source: https://github.com/tailwindlabs/tailwindcss/blob/main/packages/tailwindcss/theme.css
// OKLCH converted to 8-bit sRGB with out-of-gamut channels clipped.
// C++17 or newer. Usage: DrawCircle(x, y, radius, tw::blue_500);

namespace colors {

// Red
inline constexpr Color red_50       = { 254, 242, 242, 255 }; // #FEF2F2
inline constexpr Color red_100      = { 255, 226, 226, 255 }; // #FFE2E2
inline constexpr Color red_200      = { 255, 201, 201, 255 }; // #FFC9C9
inline constexpr Color red_300      = { 255, 162, 162, 255 }; // #FFA2A2
inline constexpr Color red_400      = { 255, 100, 103, 255 }; // #FF6467
inline constexpr Color red_500      = { 251,  44,  54, 255 }; // #FB2C36
inline constexpr Color red_600      = { 231,   0,  11, 255 }; // #E7000B
inline constexpr Color red_700      = { 193,   0,   7, 255 }; // #C10007
inline constexpr Color red_800      = { 159,   7,  18, 255 }; // #9F0712
inline constexpr Color red_900      = { 130,  24,  26, 255 }; // #82181A
inline constexpr Color red_950      = {  70,   8,   9, 255 }; // #460809

// Orange
inline constexpr Color orange_50    = { 255, 247, 237, 255 }; // #FFF7ED
inline constexpr Color orange_100   = { 255, 237, 212, 255 }; // #FFEDD4
inline constexpr Color orange_200   = { 255, 214, 167, 255 }; // #FFD6A7
inline constexpr Color orange_300   = { 255, 184, 106, 255 }; // #FFB86A
inline constexpr Color orange_400   = { 255, 137,   4, 255 }; // #FF8904
inline constexpr Color orange_500   = { 255, 105,   0, 255 }; // #FF6900
inline constexpr Color orange_600   = { 245,  73,   0, 255 }; // #F54900
inline constexpr Color orange_700   = { 202,  53,   0, 255 }; // #CA3500
inline constexpr Color orange_800   = { 159,  45,   0, 255 }; // #9F2D00
inline constexpr Color orange_900   = { 126,  42,  12, 255 }; // #7E2A0C
inline constexpr Color orange_950   = {  68,  19,   6, 255 }; // #441306

// Amber
inline constexpr Color amber_50     = { 255, 251, 235, 255 }; // #FFFBEB
inline constexpr Color amber_100    = { 254, 243, 198, 255 }; // #FEF3C6
inline constexpr Color amber_200    = { 254, 230, 133, 255 }; // #FEE685
inline constexpr Color amber_300    = { 255, 210,  48, 255 }; // #FFD230
inline constexpr Color amber_400    = { 255, 185,   0, 255 }; // #FFB900
inline constexpr Color amber_500    = { 254, 154,   0, 255 }; // #FE9A00
inline constexpr Color amber_600    = { 225, 113,   0, 255 }; // #E17100
inline constexpr Color amber_700    = { 187,  77,   0, 255 }; // #BB4D00
inline constexpr Color amber_800    = { 151,  60,   0, 255 }; // #973C00
inline constexpr Color amber_900    = { 123,  51,   6, 255 }; // #7B3306
inline constexpr Color amber_950    = {  70,  25,   1, 255 }; // #461901

// Yellow
inline constexpr Color yellow_50    = { 254, 252, 232, 255 }; // #FEFCE8
inline constexpr Color yellow_100   = { 254, 249, 194, 255 }; // #FEF9C2
inline constexpr Color yellow_200   = { 255, 240, 133, 255 }; // #FFF085
inline constexpr Color yellow_300   = { 255, 223,  32, 255 }; // #FFDF20
inline constexpr Color yellow_400   = { 253, 199,   0, 255 }; // #FDC700
inline constexpr Color yellow_500   = { 240, 177,   0, 255 }; // #F0B100
inline constexpr Color yellow_600   = { 208, 135,   0, 255 }; // #D08700
inline constexpr Color yellow_700   = { 166,  95,   0, 255 }; // #A65F00
inline constexpr Color yellow_800   = { 137,  75,   0, 255 }; // #894B00
inline constexpr Color yellow_900   = { 115,  62,  10, 255 }; // #733E0A
inline constexpr Color yellow_950   = {  67,  32,   4, 255 }; // #432004

// Lime
inline constexpr Color lime_50      = { 247, 254, 231, 255 }; // #F7FEE7
inline constexpr Color lime_100     = { 236, 252, 202, 255 }; // #ECFCCA
inline constexpr Color lime_200     = { 216, 249, 153, 255 }; // #D8F999
inline constexpr Color lime_300     = { 187, 244,  81, 255 }; // #BBF451
inline constexpr Color lime_400     = { 154, 230,   0, 255 }; // #9AE600
inline constexpr Color lime_500     = { 124, 207,   0, 255 }; // #7CCF00
inline constexpr Color lime_600     = {  94, 165,   0, 255 }; // #5EA500
inline constexpr Color lime_700     = {  73, 125,   0, 255 }; // #497D00
inline constexpr Color lime_800     = {  60,  99,   0, 255 }; // #3C6300
inline constexpr Color lime_900     = {  53,  83,  14, 255 }; // #35530E
inline constexpr Color lime_950     = {  25,  46,   3, 255 }; // #192E03

// Green
inline constexpr Color green_50     = { 240, 253, 244, 255 }; // #F0FDF4
inline constexpr Color green_100    = { 220, 252, 231, 255 }; // #DCFCE7
inline constexpr Color green_200    = { 185, 248, 207, 255 }; // #B9F8CF
inline constexpr Color green_300    = { 123, 241, 168, 255 }; // #7BF1A8
inline constexpr Color green_400    = {   5, 223, 114, 255 }; // #05DF72
inline constexpr Color green_500    = {   0, 201,  80, 255 }; // #00C950
inline constexpr Color green_600    = {   0, 166,  62, 255 }; // #00A63E
inline constexpr Color green_700    = {   0, 130,  54, 255 }; // #008236
inline constexpr Color green_800    = {   1, 102,  48, 255 }; // #016630
inline constexpr Color green_900    = {  13,  84,  43, 255 }; // #0D542B
inline constexpr Color green_950    = {   3,  46,  21, 255 }; // #032E15

// Emerald
inline constexpr Color emerald_50   = { 236, 253, 245, 255 }; // #ECFDF5
inline constexpr Color emerald_100  = { 208, 250, 229, 255 }; // #D0FAE5
inline constexpr Color emerald_200  = { 164, 244, 207, 255 }; // #A4F4CF
inline constexpr Color emerald_300  = {  94, 233, 181, 255 }; // #5EE9B5
inline constexpr Color emerald_400  = {   0, 212, 146, 255 }; // #00D492
inline constexpr Color emerald_500  = {   0, 188, 125, 255 }; // #00BC7D
inline constexpr Color emerald_600  = {   0, 153, 102, 255 }; // #009966
inline constexpr Color emerald_700  = {   0, 122,  85, 255 }; // #007A55
inline constexpr Color emerald_800  = {   0,  96,  69, 255 }; // #006045
inline constexpr Color emerald_900  = {   0,  79,  59, 255 }; // #004F3B
inline constexpr Color emerald_950  = {   0,  44,  34, 255 }; // #002C22

// Teal
inline constexpr Color teal_50      = { 240, 253, 250, 255 }; // #F0FDFA
inline constexpr Color teal_100     = { 203, 251, 241, 255 }; // #CBFBF1
inline constexpr Color teal_200     = { 150, 247, 228, 255 }; // #96F7E4
inline constexpr Color teal_300     = {  70, 236, 213, 255 }; // #46ECD5
inline constexpr Color teal_400     = {   0, 213, 190, 255 }; // #00D5BE
inline constexpr Color teal_500     = {   0, 187, 167, 255 }; // #00BBA7
inline constexpr Color teal_600     = {   0, 150, 137, 255 }; // #009689
inline constexpr Color teal_700     = {   0, 120, 111, 255 }; // #00786F
inline constexpr Color teal_800     = {   0,  95,  90, 255 }; // #005F5A
inline constexpr Color teal_900     = {  11,  79,  74, 255 }; // #0B4F4A
inline constexpr Color teal_950     = {   2,  47,  46, 255 }; // #022F2E

// Cyan
inline constexpr Color cyan_50      = { 236, 254, 255, 255 }; // #ECFEFF
inline constexpr Color cyan_100     = { 206, 250, 254, 255 }; // #CEFAFE
inline constexpr Color cyan_200     = { 162, 244, 253, 255 }; // #A2F4FD
inline constexpr Color cyan_300     = {  83, 234, 253, 255 }; // #53EAFD
inline constexpr Color cyan_400     = {   0, 211, 242, 255 }; // #00D3F2
inline constexpr Color cyan_500     = {   0, 184, 219, 255 }; // #00B8DB
inline constexpr Color cyan_600     = {   0, 146, 184, 255 }; // #0092B8
inline constexpr Color cyan_700     = {   0, 117, 149, 255 }; // #007595
inline constexpr Color cyan_800     = {   0,  95, 120, 255 }; // #005F78
inline constexpr Color cyan_900     = {  16,  78, 100, 255 }; // #104E64
inline constexpr Color cyan_950     = {   5,  51,  69, 255 }; // #053345

// Sky
inline constexpr Color sky_50       = { 240, 249, 255, 255 }; // #F0F9FF
inline constexpr Color sky_100      = { 223, 242, 254, 255 }; // #DFF2FE
inline constexpr Color sky_200      = { 184, 230, 254, 255 }; // #B8E6FE
inline constexpr Color sky_300      = { 116, 212, 255, 255 }; // #74D4FF
inline constexpr Color sky_400      = {   0, 188, 255, 255 }; // #00BCFF
inline constexpr Color sky_500      = {   0, 166, 244, 255 }; // #00A6F4
inline constexpr Color sky_600      = {   0, 132, 209, 255 }; // #0084D1
inline constexpr Color sky_700      = {   0, 105, 168, 255 }; // #0069A8
inline constexpr Color sky_800      = {   0,  89, 138, 255 }; // #00598A
inline constexpr Color sky_900      = {   2,  74, 112, 255 }; // #024A70
inline constexpr Color sky_950      = {   5,  47,  74, 255 }; // #052F4A

// Blue
inline constexpr Color blue_50      = { 239, 246, 255, 255 }; // #EFF6FF
inline constexpr Color blue_100     = { 219, 234, 254, 255 }; // #DBEAFE
inline constexpr Color blue_200     = { 190, 219, 255, 255 }; // #BEDBFF
inline constexpr Color blue_300     = { 142, 197, 255, 255 }; // #8EC5FF
inline constexpr Color blue_400     = {  81, 162, 255, 255 }; // #51A2FF
inline constexpr Color blue_500     = {  43, 127, 255, 255 }; // #2B7FFF
inline constexpr Color blue_600     = {  21,  93, 252, 255 }; // #155DFC
inline constexpr Color blue_700     = {  20,  71, 230, 255 }; // #1447E6
inline constexpr Color blue_800     = {  25,  60, 184, 255 }; // #193CB8
inline constexpr Color blue_900     = {  28,  57, 142, 255 }; // #1C398E
inline constexpr Color blue_950     = {  22,  36,  86, 255 }; // #162456

// Indigo
inline constexpr Color indigo_50    = { 238, 242, 255, 255 }; // #EEF2FF
inline constexpr Color indigo_100   = { 224, 231, 255, 255 }; // #E0E7FF
inline constexpr Color indigo_200   = { 198, 210, 255, 255 }; // #C6D2FF
inline constexpr Color indigo_300   = { 163, 179, 255, 255 }; // #A3B3FF
inline constexpr Color indigo_400   = { 124, 134, 255, 255 }; // #7C86FF
inline constexpr Color indigo_500   = {  97,  95, 255, 255 }; // #615FFF
inline constexpr Color indigo_600   = {  79,  57, 246, 255 }; // #4F39F6
inline constexpr Color indigo_700   = {  67,  45, 215, 255 }; // #432DD7
inline constexpr Color indigo_800   = {  55,  42, 172, 255 }; // #372AAC
inline constexpr Color indigo_900   = {  49,  44, 133, 255 }; // #312C85
inline constexpr Color indigo_950   = {  30,  26,  77, 255 }; // #1E1A4D

// Violet
inline constexpr Color violet_50    = { 245, 243, 255, 255 }; // #F5F3FF
inline constexpr Color violet_100   = { 237, 233, 254, 255 }; // #EDE9FE
inline constexpr Color violet_200   = { 221, 214, 255, 255 }; // #DDD6FF
inline constexpr Color violet_300   = { 196, 180, 255, 255 }; // #C4B4FF
inline constexpr Color violet_400   = { 166, 132, 255, 255 }; // #A684FF
inline constexpr Color violet_500   = { 142,  81, 255, 255 }; // #8E51FF
inline constexpr Color violet_600   = { 127,  34, 254, 255 }; // #7F22FE
inline constexpr Color violet_700   = { 112,   8, 231, 255 }; // #7008E7
inline constexpr Color violet_800   = {  93,  14, 192, 255 }; // #5D0EC0
inline constexpr Color violet_900   = {  77,  23, 154, 255 }; // #4D179A
inline constexpr Color violet_950   = {  47,  13, 104, 255 }; // #2F0D68

// Purple
inline constexpr Color purple_50    = { 250, 245, 255, 255 }; // #FAF5FF
inline constexpr Color purple_100   = { 243, 232, 255, 255 }; // #F3E8FF
inline constexpr Color purple_200   = { 233, 212, 255, 255 }; // #E9D4FF
inline constexpr Color purple_300   = { 218, 178, 255, 255 }; // #DAB2FF
inline constexpr Color purple_400   = { 194, 122, 255, 255 }; // #C27AFF
inline constexpr Color purple_500   = { 173,  70, 255, 255 }; // #AD46FF
inline constexpr Color purple_600   = { 152,  16, 250, 255 }; // #9810FA
inline constexpr Color purple_700   = { 130,   0, 219, 255 }; // #8200DB
inline constexpr Color purple_800   = { 110,  17, 176, 255 }; // #6E11B0
inline constexpr Color purple_900   = {  89,  22, 139, 255 }; // #59168B
inline constexpr Color purple_950   = {  60,   3, 102, 255 }; // #3C0366

// Fuchsia
inline constexpr Color fuchsia_50   = { 253, 244, 255, 255 }; // #FDF4FF
inline constexpr Color fuchsia_100  = { 250, 232, 255, 255 }; // #FAE8FF
inline constexpr Color fuchsia_200  = { 246, 207, 255, 255 }; // #F6CFFF
inline constexpr Color fuchsia_300  = { 244, 168, 255, 255 }; // #F4A8FF
inline constexpr Color fuchsia_400  = { 237, 106, 255, 255 }; // #ED6AFF
inline constexpr Color fuchsia_500  = { 225,  42, 251, 255 }; // #E12AFB
inline constexpr Color fuchsia_600  = { 200,   0, 222, 255 }; // #C800DE
inline constexpr Color fuchsia_700  = { 168,   0, 183, 255 }; // #A800B7
inline constexpr Color fuchsia_800  = { 138,   1, 148, 255 }; // #8A0194
inline constexpr Color fuchsia_900  = { 114,  19, 120, 255 }; // #721378
inline constexpr Color fuchsia_950  = {  75,   0,  79, 255 }; // #4B004F

// Pink
inline constexpr Color pink_50      = { 253, 242, 248, 255 }; // #FDF2F8
inline constexpr Color pink_100     = { 252, 231, 243, 255 }; // #FCE7F3
inline constexpr Color pink_200     = { 252, 206, 232, 255 }; // #FCCEE8
inline constexpr Color pink_300     = { 253, 165, 213, 255 }; // #FDA5D5
inline constexpr Color pink_400     = { 251, 100, 182, 255 }; // #FB64B6
inline constexpr Color pink_500     = { 246,  51, 154, 255 }; // #F6339A
inline constexpr Color pink_600     = { 230,   0, 118, 255 }; // #E60076
inline constexpr Color pink_700     = { 198,   0,  92, 255 }; // #C6005C
inline constexpr Color pink_800     = { 163,   0,  76, 255 }; // #A3004C
inline constexpr Color pink_900     = { 134,  16,  67, 255 }; // #861043
inline constexpr Color pink_950     = {  81,   4,  36, 255 }; // #510424

// Rose
inline constexpr Color rose_50      = { 255, 241, 242, 255 }; // #FFF1F2
inline constexpr Color rose_100     = { 255, 228, 230, 255 }; // #FFE4E6
inline constexpr Color rose_200     = { 255, 204, 211, 255 }; // #FFCCD3
inline constexpr Color rose_300     = { 255, 161, 173, 255 }; // #FFA1AD
inline constexpr Color rose_400     = { 255,  99, 126, 255 }; // #FF637E
inline constexpr Color rose_500     = { 255,  32,  86, 255 }; // #FF2056
inline constexpr Color rose_600     = { 236,   0,  63, 255 }; // #EC003F
inline constexpr Color rose_700     = { 199,   0,  54, 255 }; // #C70036
inline constexpr Color rose_800     = { 165,   0,  54, 255 }; // #A50036
inline constexpr Color rose_900     = { 139,   8,  54, 255 }; // #8B0836
inline constexpr Color rose_950     = {  77,   2,  24, 255 }; // #4D0218

// Slate
inline constexpr Color slate_50     = { 248, 250, 252, 255 }; // #F8FAFC
inline constexpr Color slate_100    = { 241, 245, 249, 255 }; // #F1F5F9
inline constexpr Color slate_200    = { 226, 232, 240, 255 }; // #E2E8F0
inline constexpr Color slate_300    = { 202, 213, 226, 255 }; // #CAD5E2
inline constexpr Color slate_400    = { 144, 161, 185, 255 }; // #90A1B9
inline constexpr Color slate_500    = {  98, 116, 142, 255 }; // #62748E
inline constexpr Color slate_600    = {  69,  85, 108, 255 }; // #45556C
inline constexpr Color slate_700    = {  49,  65,  88, 255 }; // #314158
inline constexpr Color slate_800    = {  29,  41,  61, 255 }; // #1D293D
inline constexpr Color slate_900    = {  15,  23,  43, 255 }; // #0F172B
inline constexpr Color slate_950    = {   2,   6,  24, 255 }; // #020618

// Gray
inline constexpr Color gray_50      = { 249, 250, 251, 255 }; // #F9FAFB
inline constexpr Color gray_100     = { 243, 244, 246, 255 }; // #F3F4F6
inline constexpr Color gray_200     = { 229, 231, 235, 255 }; // #E5E7EB
inline constexpr Color gray_300     = { 209, 213, 220, 255 }; // #D1D5DC
inline constexpr Color gray_400     = { 153, 161, 175, 255 }; // #99A1AF
inline constexpr Color gray_500     = { 106, 114, 130, 255 }; // #6A7282
inline constexpr Color gray_600     = {  74,  85, 101, 255 }; // #4A5565
inline constexpr Color gray_700     = {  54,  65,  83, 255 }; // #364153
inline constexpr Color gray_800     = {  30,  41,  57, 255 }; // #1E2939
inline constexpr Color gray_900     = {  16,  24,  40, 255 }; // #101828
inline constexpr Color gray_950     = {   3,   7,  18, 255 }; // #030712

// Zinc
inline constexpr Color zinc_50      = { 250, 250, 250, 255 }; // #FAFAFA
inline constexpr Color zinc_100     = { 244, 244, 245, 255 }; // #F4F4F5
inline constexpr Color zinc_200     = { 228, 228, 231, 255 }; // #E4E4E7
inline constexpr Color zinc_300     = { 212, 212, 216, 255 }; // #D4D4D8
inline constexpr Color zinc_400     = { 159, 159, 169, 255 }; // #9F9FA9
inline constexpr Color zinc_500     = { 113, 113, 123, 255 }; // #71717B
inline constexpr Color zinc_600     = {  82,  82,  92, 255 }; // #52525C
inline constexpr Color zinc_700     = {  63,  63,  70, 255 }; // #3F3F46
inline constexpr Color zinc_800     = {  39,  39,  42, 255 }; // #27272A
inline constexpr Color zinc_900     = {  24,  24,  27, 255 }; // #18181B
inline constexpr Color zinc_950     = {   9,   9,  11, 255 }; // #09090B

// Neutral
inline constexpr Color neutral_50   = { 250, 250, 250, 255 }; // #FAFAFA
inline constexpr Color neutral_100  = { 245, 245, 245, 255 }; // #F5F5F5
inline constexpr Color neutral_200  = { 229, 229, 229, 255 }; // #E5E5E5
inline constexpr Color neutral_300  = { 212, 212, 212, 255 }; // #D4D4D4
inline constexpr Color neutral_400  = { 161, 161, 161, 255 }; // #A1A1A1
inline constexpr Color neutral_500  = { 115, 115, 115, 255 }; // #737373
inline constexpr Color neutral_600  = {  82,  82,  82, 255 }; // #525252
inline constexpr Color neutral_700  = {  64,  64,  64, 255 }; // #404040
inline constexpr Color neutral_800  = {  38,  38,  38, 255 }; // #262626
inline constexpr Color neutral_900  = {  23,  23,  23, 255 }; // #171717
inline constexpr Color neutral_950  = {  10,  10,  10, 255 }; // #0A0A0A

// Stone
inline constexpr Color stone_50     = { 250, 250, 249, 255 }; // #FAFAF9
inline constexpr Color stone_100    = { 245, 245, 244, 255 }; // #F5F5F4
inline constexpr Color stone_200    = { 231, 229, 228, 255 }; // #E7E5E4
inline constexpr Color stone_300    = { 214, 211, 209, 255 }; // #D6D3D1
inline constexpr Color stone_400    = { 166, 160, 155, 255 }; // #A6A09B
inline constexpr Color stone_500    = { 121, 113, 107, 255 }; // #79716B
inline constexpr Color stone_600    = {  87,  83,  77, 255 }; // #57534D
inline constexpr Color stone_700    = {  68,  64,  59, 255 }; // #44403B
inline constexpr Color stone_800    = {  41,  37,  36, 255 }; // #292524
inline constexpr Color stone_900    = {  28,  25,  23, 255 }; // #1C1917
inline constexpr Color stone_950    = {  12,  10,   9, 255 }; // #0C0A09

// Mauve
inline constexpr Color mauve_50     = { 250, 250, 250, 255 }; // #FAFAFA
inline constexpr Color mauve_100    = { 243, 241, 243, 255 }; // #F3F1F3
inline constexpr Color mauve_200    = { 231, 228, 231, 255 }; // #E7E4E7
inline constexpr Color mauve_300    = { 215, 208, 215, 255 }; // #D7D0D7
inline constexpr Color mauve_400    = { 168, 158, 169, 255 }; // #A89EA9
inline constexpr Color mauve_500    = { 121, 105, 123, 255 }; // #79697B
inline constexpr Color mauve_600    = {  89,  76,  91, 255 }; // #594C5B
inline constexpr Color mauve_700    = {  70,  57,  71, 255 }; // #463947
inline constexpr Color mauve_800    = {  42,  33,  44, 255 }; // #2A212C
inline constexpr Color mauve_900    = {  29,  22,  30, 255 }; // #1D161E
inline constexpr Color mauve_950    = {  12,   9,  12, 255 }; // #0C090C

// Olive
inline constexpr Color olive_50     = { 251, 251, 249, 255 }; // #FBFBF9
inline constexpr Color olive_100    = { 244, 244, 240, 255 }; // #F4F4F0
inline constexpr Color olive_200    = { 232, 232, 227, 255 }; // #E8E8E3
inline constexpr Color olive_300    = { 216, 216, 208, 255 }; // #D8D8D0
inline constexpr Color olive_400    = { 171, 171, 156, 255 }; // #ABAB9C
inline constexpr Color olive_500    = { 124, 124, 103, 255 }; // #7C7C67
inline constexpr Color olive_600    = {  91,  91,  75, 255 }; // #5B5B4B
inline constexpr Color olive_700    = {  71,  71,  57, 255 }; // #474739
inline constexpr Color olive_800    = {  43,  43,  34, 255 }; // #2B2B22
inline constexpr Color olive_900    = {  29,  29,  22, 255 }; // #1D1D16
inline constexpr Color olive_950    = {  12,  12,   9, 255 }; // #0C0C09

// Mist
inline constexpr Color mist_50      = { 249, 251, 251, 255 }; // #F9FBFB
inline constexpr Color mist_100     = { 241, 243, 243, 255 }; // #F1F3F3
inline constexpr Color mist_200     = { 227, 231, 232, 255 }; // #E3E7E8
inline constexpr Color mist_300     = { 208, 214, 216, 255 }; // #D0D6D8
inline constexpr Color mist_400     = { 156, 168, 171, 255 }; // #9CA8AB
inline constexpr Color mist_500     = { 103, 120, 124, 255 }; // #67787C
inline constexpr Color mist_600     = {  75,  88,  91, 255 }; // #4B585B
inline constexpr Color mist_700     = {  57,  68,  71, 255 }; // #394447
inline constexpr Color mist_800     = {  34,  41,  43, 255 }; // #22292B
inline constexpr Color mist_900     = {  22,  27,  29, 255 }; // #161B1D
inline constexpr Color mist_950     = {   9,  11,  12, 255 }; // #090B0C

// Taupe
inline constexpr Color taupe_50     = { 251, 250, 249, 255 }; // #FBFAF9
inline constexpr Color taupe_100    = { 243, 241, 241, 255 }; // #F3F1F1
inline constexpr Color taupe_200    = { 232, 228, 227, 255 }; // #E8E4E3
inline constexpr Color taupe_300    = { 216, 210, 208, 255 }; // #D8D2D0
inline constexpr Color taupe_400    = { 171, 160, 156, 255 }; // #ABA09C
inline constexpr Color taupe_500    = { 124, 109, 103, 255 }; // #7C6D67
inline constexpr Color taupe_600    = {  91,  79,  75, 255 }; // #5B4F4B
inline constexpr Color taupe_700    = {  71,  60,  57, 255 }; // #473C39
inline constexpr Color taupe_800    = {  43,  36,  34, 255 }; // #2B2422
inline constexpr Color taupe_900    = {  29,  24,  22, 255 }; // #1D1816
inline constexpr Color taupe_950    = {  12,  10,   9, 255 }; // #0C0A09

// Base colors
inline constexpr Color black        = {   0,   0,   0, 255 }; // #000000
inline constexpr Color white        = { 255, 255, 255, 255 }; // #FFFFFF

// Convenience color (CSS transparent)
inline constexpr Color transparent  = {   0,   0,   0,   0 }; // #00000000

} // namespace tw
