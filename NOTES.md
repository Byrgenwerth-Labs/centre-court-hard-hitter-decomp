# Centre Court - Hard Hitter, Europe (SLES-50636, February 2002)

The European version of the first game, [Hard Hitter (Japan)](https://github.com/lemiur/hard-hitter-japan-decomp). All 1,484 functions have the original's bytes, and `rules` has no [match] finding.

## Compared with the Japanese version

1,477 functions are in both, 1,379 of them at the same size.

- **50 frames a second** in place of 60 (see below), and a picture of 512 lines in place of 448: what stands on the screen is moved down by 32.
- **Languages:** English, French and German. `game_PhaseSlctLanguage` asks at the start, so the phases from 3 on have a number one higher.
- **Buttons:** cross (0x40) is yes and triangle (0x10) no; in Japan circle and cross.
- **Memory card:** one more step, 52: a card that isn't formatted, with the offer to format it. The table of texts calls it FOCUS_ERR_NOFORMAT, like step 20, so its real name isn't known.
- `game_SetShotAnim` lacks two statements that the Japanese version has where the player runs to the net (`j--; value = 0;`).

## The frame rate

The counts and speeds of the Japanese version went through two macros, whose names here are ours:

    #define PAL_FRAMES(n) ((n) / 1.2f)
    #define PAL_SPEED(x) ((x) * 1.2f)

- 60 became `49.999996f` in the cameras, and 49 in the tables of whole numbers. Only the division by 1.2 gives that: `n * 50 / 60` would be 50.
- The 700 or so whole numbers of `game_anm_shot_data` and `game_anm_shot_data_2`, `game_toss_up_info`, `emotion_anm_tbl` and `game_anim_serve_step_time` fit, and so do
  the speeds in `game_shot_param` and in the 30 training tables. One value doesn't: 0.65 became 0.715.
- Whole numbers that the code compares were typed anew: 60 is 50 there, 120 is 100.
- `game_CalgMinamitaniD` and `game_CalgService2` put the timer itself through `PAL_FRAMES`, although it counts 50 frames a second already. guess: a mistake, the camera moves
  more slowly than in the Japanese version.
- Animations run at 52.08 steps a second (`1000.0f / 52.08f`), not 50. The reason isn't known.
- `0.3f * 50.0f` in `game_DrwBallShadow` keeps its rounding (15.000001), so a time in seconds stood there.
- Hard Hitter 2 in Europe fits `n * 50 / 60` everywhere and this form in all but three places (18 is 15 there). European Tennis Pro fits both.

## Not checked

- The game was not run. What the comments say about screens and rules comes from reading the code.
