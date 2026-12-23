// game_nrt.c -- the narration: what the commentator says about a point, before a service and at the end
//
// Every phrase has a number, 0 to 367. The four game_nls_index tables give its recordings in Japanese, English, French and
// German: one for a man, one for a woman, where -1 means the same as for a man. The Japanese table is empty. The other tables
// give the phrases for an occasion.
//
// What a point was (point_type has the original's names): 0 an ace with spin, 1 a flat ace, 2 return ace, 3 smash, 4 volley,
// 5 flat, 6 topspin, 7 slice, 8 drop shot, 9 passing shot, 10 lob, 11 on the line, 12 into the net, 13 out, 14 and 15 a long
// rally that team 0 won or lost, 16 a sharp angle.
// Which of its phrases (pattern): 0 to 3 in turn, 4 and 5 when the last point was of the same kind, 6 after a charged shot,
// 7 at the end of a game, 8 to 11 by the winner's play style.
//
// Sound_RequestVagPlay(-30) waits 30 frames

#include "common.h"

static char *point_type[17] = {
    "GAME_NLT_POINT_SERVE", "GAME_NLT_POINT_TOUCH", "GAME_NLT_POINT_RETURN", "GAME_NLT_POINT_SMASH",
    "GAME_NLT_POINT_VOLLEY", "GAME_NLT_POINT_FLAT", "GAME_NLT_POINT_SPIN", "GAME_NLT_POINT_SLICE",
    "GAME_NLT_POINT_DROP", "GAME_NLT_POINT_PASS", "GAME_NLT_POINT_LOB", "GAME_NLT_POINT_LINE",
    "GAME_NLT_POINT_NET", "GAME_NLT_POINT_OUT", "GAME_NLT_POINT_GET", "GAME_NLT_POINT_LOSE",
    "GAME_NLT_POINT_ANGLE"
};
static char *pattern[12] = {
    "GAME_NLT_POINT_PATTERN_NORMAL1", "GAME_NLT_POINT_PATTERN_NORMAL2", "GAME_NLT_POINT_PATTERN_NORMAL3",
    "GAME_NLT_POINT_PATTERN_NORMAL4", "GAME_NLT_POINT_PATTERN_CONT1", "GAME_NLT_POINT_PATTERN_CONT2",
    "GAME_NLT_POINT_PATTERN_CHARGE", "GAME_NLT_POINT_PATTERN_GAME", "GAME_NLT_POINT_PATTERN_NETPLAYER",
    "GAME_NLT_POINT_PATTERN_ALLROUNDER", "GAME_NLT_POINT_PATTERN_HARDHITTER", "GAME_NLT_POINT_PATTERN_STROKER"
};
short game_nls_index_e[213][2] = {
    { 323, -1 },
    { 324, -1 },
    { 325, -1 },
    { 326, -1 },
    { 329, -1 },
    { 331, -1 },
    { 332, -1 },
    { 333, -1 },
    { 407, -1 },
    { 409, -1 },
    { 413, 417 },
    { 420, -1 },
    { 421, 422 },
    { 423, 424 },
    { 425, -1 },
    { 427, -1 },
    { 308, -1 },
    { 309, 310 },
    { 311, -1 },
    { 312, -1 },
    { 315, -1 },
    { 316, -1 },
    { 318, -1 },
    { 320, -1 },
    { 362, 363 },
    { 364, -1 },
    { 367, 370 },
    { 372, -1 },
    { 374, -1 },
    { 376, -1 },
    { 378, -1 },
    { 379, -1 },
    { 428, -1 },
    { 431, 432 },
    { 435, 436 },
    { 437, 438 },
    { 439, 440 },
    { 443, -1 },
    { 444, 445 },
    { -1, -1 },
    { 71, -1 },
    { 69, -1 },
    { 456, -1 },
    { 457, 458 },
    { 93, -1 },
    { 94, -1 },
    { 95, -1 },
    { 96, -1 },
    { 100, 101 },
    { 263, -1 },
    { 104, -1 },
    { 110, 111 },
    { 114, 115 },
    { 118, -1 },
    { 121, -1 },
    { 124, 125 },
    { 382, -1 },
    { 385, -1 },
    { 386, -1 },
    { 387, -1 },
    { 388, -1 },
    { 389, 390 },
    { 391, -1 },
    { 393, -1 },
    { 394, -1 },
    { 395, 396 },
    { 403, 404 },
    { 405, 406 },
    { 336, -1 },
    { 337, -1 },
    { 338, -1 },
    { 339, -1 },
    { 343, -1 },
    { 345, -1 },
    { 347, -1 },
    { 352, -1 },
    { 354, -1 },
    { 356, -1 },
    { 358, -1 },
    { 359, -1 },
    { 44, -1 },
    { 45, -1 },
    { 50, -1 },
    { 51, -1 },
    { 52, -1 },
    { 53, -1 },
    { 55, -1 },
    { 56, -1 },
    { 61, 63 },
    { 64, -1 },
    { 65, 66 },
    { 67, 68 },
    { 270, -1 },
    { 271, 272 },
    { 273, -1 },
    { -1, -1 },
    { 276, -1 },
    { 277, -1 },
    { 280, -1 },
    { 281, 282 },
    { 202, -1 },
    { 203, 204 },
    { 205, -1 },
    { 208, 209 },
    { 212, -1 },
    { 213, -1 },
    { 214, -1 },
    { 215, -1 },
    { 169, -1 },
    { 170, -1 },
    { 171, -1 },
    { 172, -1 },
    { 175, -1 },
    { 176, 177 },
    { 180, -1 },
    { 240, 241 },
    { 242, 243 },
    { 244, -1 },
    { 245, -1 },
    { 246, 247 },
    { 254, 253 },
    { 256, 257 },
    { 258, -1 },
    { 259, 260 },
    { 261, 262 },
    { 263, -1 },
    { 265, -1 },
    { 267, -1 },
    { 268, 269 },
    { 283, 284 },
    { 287, 289 },
    { 290, -1 },
    { 291, -1 },
    { 292, 293 },
    { 294, 295 },
    { 296, -1 },
    { 297, 298 },
    { 299, 300 },
    { 301, 302 },
    { 303, -1 },
    { 306, -1 },
    { 216, 217 },
    { 218, -1 },
    { -1, -1 },
    { 223, 224 },
    { 225, 226 },
    { 227, -1 },
    { 228, 229 },
    { 230, 231 },
    { 232, -1 },
    { 233, -1 },
    { 235, -1 },
    { 239, -1 },
    { 0, -1 },
    { 2, -1 },
    { 5, -1 },
    { 20, 21 },
    { 24, 25 },
    { 28, 29 },
    { 32, 33 },
    { 36, 37 },
    { 40, 41 },
    { 130, -1 },
    { 135, -1 },
    { 136, -1 },
    { 137, -1 },
    { 140, -1 },
    { 141, -1 },
    { 142, -1 },
    { 143, -1 },
    { 144, -1 },
    { 146, -1 },
    { 148, -1 },
    { 149, -1 },
    { 150, -1 },
    { 151, -1 },
    { 152, -1 },
    { 156, 155 },
    { 158, -1 },
    { 159, -1 },
    { 91, 92 },
    { 162, -1 },
    { 163, -1 },
    { 164, -1 },
    { 165, -1 },
    { 69, -1 },
    { -1, -1 },
    { 72, -1 },
    { 73, 74 },
    { 75, 76 },
    { 79, -1 },
    { 82, -1 },
    { 83, -1 },
    { 84, -1 },
    { 86, -1 },
    { 89, -1 },
    { 90, -1 },
    { 91, 92 },
    { 459, 460 },
    { 461, -1 },
    { 462, -1 },
    { 463, 464 },
    { 468, -1 },
    { 471, 473 },
    { 474, 475 },
    { 478, 478 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 479, -1 }
};
short game_nls_index_f[213][2] = {
    { 323, -1 },
    { 324, -1 },
    { 325, -1 },
    { 326, -1 },
    { 327, -1 },
    { 332, -1 },
    { 332, -1 },
    { 333, -1 },
    { 407, -1 },
    { 410, -1 },
    { 411, 412 },
    { 419, -1 },
    { 421, 422 },
    { 423, 424 },
    { 426, -1 },
    { 427, -1 },
    { 308, -1 },
    { 309, 310 },
    { 311, -1 },
    { 312, -1 },
    { 315, -1 },
    { 316, -1 },
    { 318, -1 },
    { 320, -1 },
    { 362, 363 },
    { 364, -1 },
    { 365, 366 },
    { 372, -1 },
    { 373, -1 },
    { 376, -1 },
    { 378, -1 },
    { 379, -1 },
    { 428, -1 },
    { 431, 432 },
    { 435, 436 },
    { 437, 438 },
    { 441, 442 },
    { 443, -1 },
    { 444, 445 },
    { 446, 447 },
    { 448, 449 },
    { 450, 451 },
    { 454, -1 },
    { 457, 458 },
    { 93, -1 },
    { 94, -1 },
    { 95, -1 },
    { 97, -1 },
    { 99, -1 },
    { 102, 103 },
    { 106, -1 },
    { 110, 111 },
    { 116, 117 },
    { 118, -1 },
    { -1, -1 },
    { -1, -1 },
    { 382, -1 },
    { 385, -1 },
    { 386, -1 },
    { 387, -1 },
    { 388, -1 },
    { 389, 390 },
    { 392, -1 },
    { 393, -1 },
    { 394, -1 },
    { 395, 396 },
    { 399, -1 },
    { -1, -1 },
    { 334, -1 },
    { 337, -1 },
    { 338, -1 },
    { 339, -1 },
    { 344, -1 },
    { 346, -1 },
    { 347, -1 },
    { -1, -1 },
    { 355, -1 },
    { 357, -1 },
    { 358, -1 },
    { 359, -1 },
    { 44, -1 },
    { 45, -1 },
    { 50, -1 },
    { 51, -1 },
    { 52, -1 },
    { 54, -1 },
    { 55, -1 },
    { 56, -1 },
    { 57, 58 },
    { 64, -1 },
    { 65, 66 },
    { 67, 68 },
    { 270, -1 },
    { 271, 272 },
    { 273, -1 },
    { 274, 275 },
    { 276, -1 },
    { 277, -1 },
    { 280, -1 },
    { 281, 282 },
    { 202, -1 },
    { 203, 204 },
    { 206, 207 },
    { 208, 209 },
    { 212, -1 },
    { 213, -1 },
    { 214, -1 },
    { 215, -1 },
    { 169, -1 },
    { 170, -1 },
    { 171, -1 },
    { 172, -1 },
    { 175, -1 },
    { 176, 177 },
    { 180, -1 },
    { 240, 241 },
    { 242, 243 },
    { 244, -1 },
    { 245, -1 },
    { 246, 247 },
    { 250, 251 },
    { 256, 257 },
    { 258, -1 },
    { 259, 260 },
    { 261, 262 },
    { 263, -1 },
    { 264, -1 },
    { 267, -1 },
    { 268, 269 },
    { 283, 284 },
    { 285, 286 },
    { 290, -1 },
    { 291, -1 },
    { 292, 293 },
    { 294, 295 },
    { 296, -1 },
    { 297, 298 },
    { 299, 300 },
    { 301, 302 },
    { 303, -1 },
    { 307, -1 },
    { 216, 217 },
    { 218, -1 },
    { 219, 220 },
    { 223, 224 },
    { 225, 226 },
    { 227, -1 },
    { 228, 229 },
    { 230, 231 },
    { 232, -1 },
    { 233, -1 },
    { 234, -1 },
    { 237, -1 },
    { 1, -1 },
    { 4, -1 },
    { 5, -1 },
    { 20, 23 },
    { 24, 25 },
    { 28, 29 },
    { 32, 33 },
    { 36, 37 },
    { 40, 41 },
    { 130, -1 },
    { 133, -1 },
    { 136, -1 },
    { 137, -1 },
    { 140, -1 },
    { 141, -1 },
    { 142, -1 },
    { 143, -1 },
    { 144, -1 },
    { 145, -1 },
    { 148, -1 },
    { 149, -1 },
    { 150, -1 },
    { 151, -1 },
    { 152, -1 },
    { 153, -1 },
    { 158, -1 },
    { 159, -1 },
    { 160, 161 },
    { 162, -1 },
    { 163, -1 },
    { 164, -1 },
    { 166, -1 },
    { 70, -1 },
    { -1, -1 },
    { 72, -1 },
    { 73, 74 },
    { 75, 76 },
    { 79, -1 },
    { 82, -1 },
    { 83, -1 },
    { 85, -1 },
    { 86, -1 },
    { 89, -1 },
    { 90, -1 },
    { 91, 92 },
    { 459, 460 },
    { 461, -1 },
    { 462, -1 },
    { 463, 464 },
    { 468, -1 },
    { 472, 473 },
    { 474, 475 },
    { 478, 478 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 479, -1 }
};
short game_nls_index_g[213][2] = {
    { 323, -1 },
    { 324, -1 },
    { 325, -1 },
    { 326, -1 },
    { 327, -1 },
    { 332, -1 },
    { 332, -1 },
    { 333, -1 },
    { 407, -1 },
    { 408, -1 },
    { 411, 412 },
    { 418, -1 },
    { 421, 422 },
    { 423, 424 },
    { 425, -1 },
    { 427, -1 },
    { 308, -1 },
    { 309, 310 },
    { 311, -1 },
    { 312, -1 },
    { 313, -1 },
    { 316, -1 },
    { 318, -1 },
    { 322, -1 },
    { 362, 363 },
    { 364, -1 },
    { 365, 366 },
    { 372, -1 },
    { 373, -1 },
    { 376, -1 },
    { 378, -1 },
    { 380, 381 },
    { 429, -1 },
    { 431, 432 },
    { 435, 436 },
    { 437, 438 },
    { 439, 440 },
    { 443, -1 },
    { 444, 445 },
    { 446, 447 },
    { 448, 449 },
    { 450, 451 },
    { 454, -1 },
    { 457, 458 },
    { 93, -1 },
    { 94, -1 },
    { 95, -1 },
    { 96, -1 },
    { 100, 101 },
    { 102, 103 },
    { 104, -1 },
    { 110, 111 },
    { 116, 117 },
    { 119, 120 },
    { 121, -1 },
    { 128, 129 },
    { 384, -1 },
    { 385, -1 },
    { 386, -1 },
    { 387, -1 },
    { 388, -1 },
    { 389, 390 },
    { 391, -1 },
    { 393, -1 },
    { 394, -1 },
    { 395, 396 },
    { 400, -1 },
    { 405, 406 },
    { 334, -1 },
    { 337, -1 },
    { 338, -1 },
    { 341, -1 },
    { 343, -1 },
    { 345, -1 },
    { 347, -1 },
    { 350, -1 },
    { 353, -1 },
    { 356, -1 },
    { 358, -1 },
    { 359, -1 },
    { 44, -1 },
    { 48, 49 },
    { 50, -1 },
    { 51, -1 },
    { 52, -1 },
    { 53, -1 },
    { 55, -1 },
    { 56, -1 },
    { 61, 62 },
    { 64, -1 },
    { 65, 66 },
    { 67, 68 },
    { 270, -1 },
    { 271, 272 },
    { 273, -1 },
    { 274, 275 },
    { 276, -1 },
    { 278, 279 },
    { 280, -1 },
    { 281, 282 },
    { 202, -1 },
    { 203, 204 },
    { 205, -1 },
    { 208, 209 },
    { 212, -1 },
    { 213, -1 },
    { 214, -1 },
    { 215, -1 },
    { 169, -1 },
    { 170, -1 },
    { 171, -1 },
    { 174, -1 },
    { 175, -1 },
    { 176, 177 },
    { 180, -1 },
    { 240, 241 },
    { 242, 243 },
    { 244, -1 },
    { 245, -1 },
    { 246, 247 },
    { 250, 251 },
    { 256, 257 },
    { 258, -1 },
    { 259, 260 },
    { 261, 262 },
    { 263, -1 },
    { 264, -1 },
    { 267, -1 },
    { 268, 269 },
    { 283, 284 },
    { 285, 286 },
    { 290, -1 },
    { 291, -1 },
    { 292, 293 },
    { 294, 295 },
    { 296, -1 },
    { 297, 298 },
    { 299, 300 },
    { 301, 302 },
    { 303, -1 },
    { 306, -1 },
    { 181, 182 },
    { 183, -1 },
    { 184, 185 },
    { 186, 187 },
    { 188, 189 },
    { 191, -1 },
    { 192, 193 },
    { 196, 197 },
    { 198, -1 },
    { 199, -1 },
    { 200, -1 },
    { 201, -1 },
    { 0, -1 },
    { 3, -1 },
    { 6, -1 },
    { 8, 9 },
    { 10, 11 },
    { 12, 13 },
    { 14, 15 },
    { 16, 17 },
    { 18, 19 },
    { 130, -1 },
    { 133, -1 },
    { 136, -1 },
    { 139, -1 },
    { 140, -1 },
    { 141, -1 },
    { 142, -1 },
    { 143, -1 },
    { 144, -1 },
    { 145, -1 },
    { 148, -1 },
    { 149, -1 },
    { 150, -1 },
    { 151, -1 },
    { 152, -1 },
    { 154, 155 },
    { 158, -1 },
    { 159, -1 },
    { 160, 161 },
    { 162, -1 },
    { 163, -1 },
    { 164, -1 },
    { 165, -1 },
    { 69, -1 },
    { -1, -1 },
    { 72, -1 },
    { 73, 74 },
    { 75, 76 },
    { 79, -1 },
    { 82, -1 },
    { 83, -1 },
    { 84, -1 },
    { 88, -1 },
    { 89, -1 },
    { 90, -1 },
    { 91, 92 },
    { 459, 460 },
    { 461, -1 },
    { 462, -1 },
    { 463, 464 },
    { 470, -1 },
    { 472, 473 },
    { 474, 475 },
    { 478, 478 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { -1, -1 },
    { 479, -1 }
};
// by point_type and pattern: the phrase, and 1 or 0 for a purpose that is gone
static int game_nls_point[17][12][2] = {
    {
        { 0 },
        { 1 },
        { 2, 1 },
        { 3, 1 },
        { 4, 1 },
        { 5, 1 },
        { 6, 1 },
        { 7, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 8 },
        { 9, 1 },
        { 10, 1 },
        { 11, 1 },
        { 12, 1 },
        { 13, 1 },
        { 14, 1 },
        { 15, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 16, 1 },
        { 17 },
        { 18, 1 },
        { 19, 1 },
        { 20, 1 },
        { 21, 1 },
        { 22 },
        { 23, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 24, 1 },
        { 25 },
        { 26, 1 },
        { 27 },
        { 28, 1 },
        { 29, 1 },
        { 30 },
        { 31, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 32 },
        { 33, 1 },
        { 34 },
        { 35 },
        { 36, 1 },
        { 37, 1 },
        { 38 },
        { 39, 1 },
        { 40 },
        { 41, 1 },
        { 42, 1 },
        { 43, 1 }
    },
    {
        { 44, 1 },
        { 45 },
        { 46 },
        { 47 },
        { 48 },
        { 49, 1 },
        { 50 },
        { 51, 1 },
        { 52 },
        { 53 },
        { 54, 1 },
        { 55, 1 }
    },
    {
        { 56, 1 },
        { 57 },
        { 58, 1 },
        { 59, 1 },
        { 60 },
        { 61, 1 },
        { 62 },
        { 63, 1 },
        { 64 },
        { 65, 1 },
        { 66, 1 },
        { 67, 1 }
    },
    {
        { 68 },
        { 69, 1 },
        { 70, 1 },
        { 71 },
        { 72, 1 },
        { 73, 1 },
        { 74, 1 },
        { 75, 1 },
        { 76 },
        { 77 },
        { 78, 1 },
        { 79, 1 }
    },
    {
        { 80 },
        { 81 },
        { 82 },
        { 83 },
        { 84 },
        { 85 },
        { 86, 1 },
        { 87, 1 },
        { 88 },
        { 89 },
        { 90, 1 },
        { 91 }
    },
    {
        { 92 },
        { 93, 1 },
        { 94 },
        { 95, 1 },
        { 96, 1 },
        { 97, 1 },
        { 98, 1 },
        { 99, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 100 },
        { 101, 1 },
        { 102 },
        { 103, 1 },
        { 104, 1 },
        { 105 },
        { 106, 1 },
        { 107, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 108 },
        { 109 },
        { 110 },
        { 111 },
        { 112 },
        { 113 },
        { 114, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 115, 1 },
        { 116, 1 },
        { 117 },
        { 118, 1 },
        { 119, 1 },
        { 120 },
        { 121 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 122 },
        { 123, 1 },
        { 124, 1 },
        { 125, 1 },
        { 126 },
        { 127, 1 },
        { 128 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    },
    {
        { 129, 1 },
        { 130, 1 },
        { 131, 1 },
        { 132, 1 },
        { 133, 1 },
        { 134, 1 },
        { 135, 1 },
        { 136, 1 },
        { 137, 1 },
        { 138, 1 },
        { 139, 1 },
        { 140, 1 }
    },
    {
        { 141, 1 },
        { 142, 1 },
        { 143, 1 },
        { 144, 1 },
        { 145, 1 },
        { 146 },
        { 147, 1 },
        { 148 },
        { 149, 1 },
        { 150, 1 },
        { 151, 1 },
        { 152, 1 }
    },
    {
        { 153, 1 },
        { 154, 1 },
        { 155, 1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 },
        { -1, -1 }
    }
};
static int game_nls_before[] = { 156, 157, 158, 159, 160, 161 };
// at the start of a game, by the games that both sides have won
static int game_nls_game[7][7] = {
    { 162, 163, 165, 168, 172, 177, -1 },
    { 163, 164, 166, 169, 173, 178, -1 },
    { 165, 166, 167, 170, 174, 179, -1 },
    { 168, 169, 170, 171, 175, 180, -1 },
    { 172, 173, 174, 175, 176, 181, -1 },
    { 177, 178, 179, 180, 181, 182, 183 },
    { -1, -1, -1, -1, -1, 183, 184 }
};
static int game_nls_etc[] = { 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195, 196, 197 };
// at the end of the match, by the games that the loser has won in the last set
static int game_nls_win[] = { 198, 199, 200, 201, 202, 203, 204 };
// ?? static int game_nls_man2wowan[];    not used, and the original has no data for it

/*
================
game_NrtInit

Forgets what has been said, at the start of a match. The first phrase of each kind is left to chance
================
*/
void game_NrtInit(Game *game)
{
    int i;

    for (i = 0; i < 21; i++) {
        game->nlt.normal_cnt[i] = RANDOM() % 3;
        game->nlt.cont_cnt[i] = RANDOM() % 1;
        game->nlt.last_pattern[i] = -1;
    }
    game->nlt.last_point_type = -1;
    game->nlt.info.shot_type = 0;
    game->nlt.info.spin_type = 0;
    game->nlt.info.drop_shot = 0;
    game->nlt.info.lob_shot = 0;
    game->nlt.info.fore_sgn = 0;
    game->nlt.info.shot_cnt = 0;
    game->nlt.info.get_cont = 0;
    game->nlt.info.serve_ace_num = 0;
    game->nlt.info.last_emotion_index = 0;
    game->nlt.info.last_before_index = 0;
    game->nlt.info.last_game_index = 0;
    game->nlt.info.keep = 0;
}

/*
================
game_NrtPlay

Says phrase index about a player. In English, phrase 13 is about the opponent, and it is left out when that is a man and a
woman
================
*/
void game_NrtPlay(Game *game, int plyr_no, int index)
{
    PLYR *plyr;
    int woman = 0;
    int tmp_index;
    short *nls_index;

    plyr = &game->plyr[plyr_no];
    if (game->language == 0 && index == 13) {
        plyr = plyr->opp_plyr;
        if (!game->is_singles) {
            if (((plyr->save.face == 7 || plyr->save.face == 8) ^ (plyr->pair->save.face == 7
                    || plyr->pair->save.face == 8)) != 0) {
                return;
            }
        }
    }
    woman = plyr->save.face == 7 || plyr->save.face == 8;
    switch (game->language) {
    case 0:
        nls_index = game_nls_index_e[index];
        break;
    case 1:
        nls_index = game_nls_index_f[index];
        break;
    case 2:
        nls_index = game_nls_index_g[index];
        break;
    }
    tmp_index = nls_index[woman];
    if (tmp_index < 0) {
        tmp_index = *nls_index;
    }
    if (tmp_index >= 0 && tmp_index < 480) {
        printf("game_nrt > tmp_index[%d] index [%d]\n", tmp_index, index);
        Sound_RequestVagPlay(tmp_index);
    } else {
        printf("WARRNING !!!\n");
    }
}

/*
================
game_NrtGameStart

Says how many games each side has won
================
*/
void game_NrtGameStart(Game *game)
{
    static int i;
    int game_cnt_1;
    int game_cnt_2;
    int big_cnt;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    int small_cnt;    // unused as well
    int cur_set;
    int index;

    printf("game_nrt > game_NrtGameStart\n");

    cur_set = (&game->score)->set_cnt[0] + (&game->score)->set_cnt[1];
    game->nlt.last_point_type = -1;

    game_cnt_1 = game->score.game_cnt[cur_set][0];
    game_cnt_2 = game->score.game_cnt[cur_set][1];

    if (game_cnt_1 == 0 && game_cnt_2 == 0 && cur_set) {
        return;
    }
    index = game_nls_game[game_cnt_1][game_cnt_2];
    if (index == 174) {
        return;
    }
    if (index == 163 && game->score.set_compo) {
        if (game->record[0].break_pnt_won + game->record[1].break_pnt_won != 1) {
            return;
        }
    }
    if (index == 166 && game->score.set_compo) {
        if (game->record[0].break_pnt_won + game->record[1].break_pnt_won != 1) {
            return;
        }
    }
    if (index == 163 && game->nlt.info.keep) {
        index = game_nls_etc[0];
    }

    game_NrtPlay(game, 0, index);
}

/*
================
game_NrtSetInfo

Notes how a player hit the ball, in case the shot wins or loses the point
================
*/
void game_NrtSetInfo(Game *game, int plyr_no)
{
    PLYR *plyr;
    PANM *panm;

    panm = &game->panm[plyr_no];
    plyr = &game->plyr[plyr_no];

    game->nlt.info.plyr_no = plyr_no;
    game->nlt.info.shot_type = plyr->shot_type;
    game->nlt.info.spin_type = plyr->spin_type;
    game->nlt.info.drop_shot = plyr->drop_shot;
    game->nlt.info.lob_shot = plyr->lob_shot;
    game->nlt.info.fore_sgn = plyr->fore_sgn;
    game->nlt.info.charge_cnt = plyr->charge_cnt_rec;
    game->nlt.info.power = plyr->power;
    game->nlt.info.shot_cnt = game->shot_cnt;
    game->nlt.info.out = 0;
    game->nlt.info.net = 0;
    game->nlt.info.fault = 0;
    if (plyr->opp_plyr->pair) {
        game->nlt.info.passing = 0;
    } else {
        if (fabsf(plyr->opp_plyr->p.z) <= 7.4f) {
            game->nlt.info.passing = 1;
        } else {
            game->nlt.info.passing = 0;
        }
    }
    game->nlt.info.is_line = CORT_IsGiriGiriIn(game->ball.drop_p.x, game->ball.drop_p.z, 0.2f);

    if (fabsf(game->ball.v.x) >= fabsf(game->ball.v.z)) {
        game->nlt.info.sharp_angle = 1;
    } else {
        game->nlt.info.sharp_angle = 0;
    }
    if (panm->index == 184) {
        game->nlt.info.dunk_smash = 1;
    } else {
        game->nlt.info.dunk_smash = 0;
    }

    if (panm->index == 171 || panm->index == 178) {
        game->nlt.info.jumping_volley = 1;
    } else {
        game->nlt.info.jumping_volley = 0;
    }
}

/*
================
game_NrtSetInfoOut

Notes how the ball went wrong. plyr_no is not used
================
*/
void game_NrtSetInfoOut(Game *game, int plyr_no, int out, int net, int fault)
{
    game->nlt.info.out = out;
    game->nlt.info.net = net;
    game->nlt.info.fault = fault;
}

/*
================
game_NrtGetPointPattern

Chooses among the phrases for a kind of point, and moves on to the next one
================
*/
int game_NrtGetPointPattern(Game *game, int plyr_no, int point_type)
{
    int index;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    int pattern;
    int num;    // unused as well
    PLYR *plyr;

    plyr = &game->plyr[plyr_no];

    if (point_type == 16) {
        pattern = game->nlt.normal_cnt[point_type];
        game->nlt.normal_cnt[point_type] = (game->nlt.normal_cnt[point_type] + 1) % 3;
    } else if ((game->nlt.last_pattern[point_type] == 1 || game->nlt.last_pattern[point_type] == 3
            || game->nlt.last_pattern[point_type] == 5)
            && (game->nlt.info.charge_cnt == 20 || (game->nlt.info.charge_cnt >= 10 && point_type == 10)
            || (game->nlt.info.charge_cnt >= 15 && point_type == 4))) {
        pattern = 6;
    } else if (game->nlt.last_point_type == point_type) {
        pattern = game->nlt.cont_cnt[point_type] + 4;
        game->nlt.cont_cnt[point_type] = (game->nlt.cont_cnt[point_type] + 1) % 2;
    } else {
        switch (point_type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            pattern = game->nlt.normal_cnt[point_type];
            game->nlt.normal_cnt[point_type] = (game->nlt.normal_cnt[point_type] + 1) % 4;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 14:
        case 15:
            pattern = game->nlt.normal_cnt[point_type];
            game->nlt.normal_cnt[point_type] = (game->nlt.normal_cnt[point_type] + 1) % 5;
            if (pattern >= 4) {
                pattern = plyr->save.type + 8;
            }
            break;
        case 16:
            break;
        }
    }

    if (point_type != 13 && point_type != 12) {
        if (game->phase_after_replay == 23 && game->nlt.last_pattern[point_type] != 7) {
            pattern = 7;
        }
    }

    return pattern;
}

/*
================
game_NrtGetPointType

Returns what kind of point it was, or -1 for a fault
================
*/
int game_NrtGetPointType(Game *game, int plyr_no)
{
    int type;

    if (game->nlt.info.fault) {
        type = -1;
    } else if (game->nlt.info.net) {
        type = 12;
    } else if (game->nlt.info.out) {
        type = 13;
    } else if (game->nlt.info.shot_type == 3) {
        if (game->nlt.info.spin_type == 0) {
            type = 1;
        } else {
            type = 0;
        }
        game->nlt.info.serve_ace_num++;
    } else if (game->nlt.info.shot_cnt == 1) {
        type = 2;
    } else if (game->nlt.info.shot_cnt >= 10) {
        if (game->get_team == 0) {
            type = 14;
        } else {
            type = 15;
        }
    } else if (game->nlt.info.lob_shot) {
        type = 10;
    } else if (game->nlt.info.drop_shot) {
        type = 8;
    } else {
        switch (game->nlt.info.shot_type) {
        case 2:
            type = 3;
            break;
        case 1:
            type = 4;
            break;
        case 0:
            if (game->nlt.info.passing) {
                type = 9;
            } else {
                switch (game->nlt.info.spin_type) {
                case 0:
                    type = 5;
                    break;
                case 2:
                    type = 6;
                    break;
                case 1:
                    type = 7;
                    break;
                }
            }
        }
    }
    if (game->nlt.info.is_line) {
        type = 11;
    }

    switch (type) {
    case 12:
    case 13:
    case 15:
        break;
    default:
        if (game->nlt.info.sharp_angle) {
            type = 16;
        }
    }
    return type;
}

/*
================
game_NrtGetGameIndex

Returns the phrase for the end of a game, or -1. info.keep is set when the server has won it
================
*/
int game_NrtGetGameIndex(Game *game)
{
    int index = -1;
    int server;
    int reciever;
    int point_1;
    int point_2;
    int game_cnt_1;
    int game_cnt_2;
    int cur_set;
    PLYR *plyr;    // only set

    if (game->is_singles) {
        server = game->score.server;
    } else {
        if (game->score.server & 2) {
            server = 1;
        } else {
            server = 0;
        }
    }
    reciever = server ^ 1;
    plyr = &game->plyr[server];

    cur_set = CURRENT_SET(&game->score);
    point_1 = game->score.point[server];
    point_2 = game->score.point[reciever];
    game_cnt_1 = game->score.game_cnt[cur_set][0];
    game_cnt_2 = game->score.game_cnt[cur_set][1];
    if (point_1 == 0 || point_2 == 0) {
        if (game->get_team == server && game_cnt_1 + game_cnt_2 == 0) {
            index = game_nls_etc[6];
        } else {
            index = game_nls_etc[7];
        }
    } else if (game->get_team == server) {
        game->nlt.info.keep = 1;
        if (point_2 < 2) {
            index = game_nls_etc[12];
        }
    } else {
        game->nlt.info.keep = 0;
        if (point_1 < 2) {
            index = game_nls_etc[12];
        }
    }

    return index;
}

/*
================
game_NrtWin

The last words of a match. In the world tour they are about player 0, who may have lost

BUG: total_set is the greatest number of sets. When the match is over before that, the set after the last one is looked
at, with no games in it
================
*/
void game_NrtWin(Game *game, int status)
{
    int index;
    int game_cnt;
    int game_cnt_0;
    int game_cnt_1;
    int plyr_no;

    printf("game_nrt > game_NrtWin\n");

    game_cnt_0 = game->score.game_cnt[game->score.total_set - 1][0];
    game_cnt_1 = game->score.game_cnt[game->score.total_set - 1][1];
    game_cnt = MIN(game_cnt_0, game_cnt_1);

    if (game_cnt == game_cnt_1) {
        plyr_no = 0;
    } else {
        plyr_no = 1;
    }
    game_cnt = MIN(6, game_cnt);

    index = game_nls_win[game_cnt];

    if (game->game_mode == 1) {
        if (game_cnt_0 < game_cnt_1) {
            game_PlayBgm(game, 2);
            while (Sound_IsCdReading()) {
            }
            index = 205;
        } else if (game->round_no == 5) {
            index = game_nls_etc[8];
        }
        plyr_no = 0;
    }

    Sound_RequestVagPlay(-30);
    game_NrtPlay(game, plyr_no, index);

    printf("game_nrt > game_NrtWin...End\n");
}

/*
================
game_NrtPoint

Comments on the point that has just been played: a phrase for the kind of point, or for the game that it has decided. With
timing 1, half a second later
================
*/
void game_NrtPoint(Game *game, int timing)
{
    int pattern;
    int type;
    int tmp_timing;    // only set
    int index;
    int tmp_index;
    int plyr_no;

    printf("game_nrt > game_NrtPoint\n");

    plyr_no = game->nlt.info.plyr_no;

    if (game->phase_after_replay == 30) {
        game_NrtWin(game, 0);
    } else {
        type = game_NrtGetPointType(game, plyr_no);
        pattern = game_NrtGetPointPattern(game, plyr_no, type);
        if (type < 0 || pattern < 0) {
            return;
        }

        tmp_timing = game_nls_point[type][pattern][1];
        index = game_nls_point[type][pattern][0];

        switch (type) {
        case 12:
        case 13:
        case 15:
            break;
        default:
            if (game->nlt.info.dunk_smash) {
                index = game_nls_etc[10];
            }
            if (game->nlt.info.jumping_volley && pattern < 6) {
                index = game_nls_etc[9];
            }
        }
        if (pattern == 7 || game->phase_after_replay == 23) {
            tmp_index = game_NrtGetGameIndex(game);
            if (tmp_index >= 0 && tmp_index != game->nlt.info.last_game_index) {
                index = tmp_index;
            }
            game->nlt.info.last_game_index = index;
        }

        if (timing == 1) {
            Sound_RequestVagPlay(-30);
        }
        game_NrtPlay(game, plyr_no, 212);
        game_NrtPlay(game, plyr_no, index);

        if (game->nlt.info.last_get_team == game->get_team) {
            game->nlt.info.get_cont++;
        } else {
            game->nlt.info.get_cont = 0;
        }
        game->nlt.info.last_get_team = game->get_team;

        game->nlt.last_point_type = type;
        game->nlt.last_pattern[type] = pattern;

        printf("game_nrt > game_NrtPoint...End\n");
    }
}

/*
================
game_NrtEmotion

Comments on what a player does after a point. Only after an even number of points in the game
================
*/
void game_NrtEmotion(Game *game, int plyr_no)
{
    int index = -1;
    int point_1;
    int point_2;

    point_1 = game->score.point[0];
    point_2 = game->score.point[1];

    if ((point_1 + point_2) % 2 == 1) {
        return;
    }

    switch (game->emotion_anm_no[plyr_no]) {
    case 231:
    case 232:
    case 233:
        index = game_nls_etc[1];
        break;
    case 235:
    case 237:
        index = game_nls_etc[2];
        break;
    case 236:
    case 238:
    case 251:
    case 267:
        index = game_nls_etc[3];
        break;
    }

    if (index >= 0 && game->nlt.info.last_emotion_index != index) {
        game->nlt.info.last_emotion_index = index;

        game_NrtPlay(game, plyr_no, index);
    }
}

/*
================
game_NrtBeforeServe

Comments on the situation before a service: 158 a concentrated server; 159 and 160 a second service under pressure; 157 two
points in a row against the server, only if all players are of one sex; 161 after every second ace while the server
leads; 156 a set point against the server.

BUG: in doubles, server is a team, but plyr[1] belongs to team 0
================
*/
void game_NrtBeforeServe(Game *game, int dummy)
{
    int game_cnt_1;
    int game_cnt_2;
    int cur_set;
    int index;
    int server;
    int reciever;
    PLYR *plyr;
    int i;
    int j;

    index = -1;

    if (game->is_singles) {
        server = game->score.server;
    } else {
        if (game->score.server & 2) {
            server = 1;
        } else {
            server = 0;
        }
    }
    reciever = server ^ 1;

    plyr = &game->plyr[server];

    cur_set = CURRENT_SET(&game->score);

    game_cnt_1 = game->score.point[server];
    game_cnt_2 = game->score.point[reciever];

    if (game_cnt_1 + game_cnt_2 == 0) {
        return;
    }

    printf("CONCENT [%f]\n", plyr->concentration);

    if (plyr->concentration > 0.8) {
        Sound_RequestVagPlay(-100);
        index = game_nls_before[2];
    } else if (game->score.second_service) {
        if (Score_WhoseGamePoint(&game->score) == reciever) {
            index = game_nls_before[3];
        } else if (game_cnt_2 >= 3 && game_cnt_1 == 0) {
            index = game_nls_before[4];
        }
    } else {
        if (game->nlt.info.last_get_team != server && game->nlt.info.get_cont == 1) {
            for (i = j = 0; i < game->plyr_num; i++) {
                if (game->plyr[i].save.face == 7 || game->plyr[i].save.face == 8) {
                    j++;
                }
            }
            if (j == 0 || j == game->plyr_num) {
                index = game_nls_before[1];
            }
        }
        if ((game->nlt.last_point_type == 1 || game->nlt.last_point_type == 0)
                && (game_cnt_1 > game_cnt_2 && !(game->nlt.info.serve_ace_num & 1))) {
            index = game_nls_before[5];
        }
        if (Score_WhoseSetPoint(&game->score) == reciever) {
            index = game_nls_before[0];
        }
    }

    if (index >= 0 && game->nlt.info.last_before_index != index) {
        game->nlt.info.last_before_index = index;
        game_NrtPlay(game, plyr->no, index);
    }
}

/*
================
game_NrtEtc
================
*/
void game_NrtEtc(Game *game, int status)
{
}
