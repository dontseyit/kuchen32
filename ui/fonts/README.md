# Fonts

Place your `.ttf` (or `.woff`) files in this folder, then register the specific
fonts and sizes you need in the `<fonts>` block of `globals.xml`. Fonts are
external resources: each entry gets a name that you reference later in styles and
`api` properties. Three engines are available — `<bin>` (glyphs baked to bitmaps
at the requested size), `<tiny_ttf>` (renders TTF glyphs at runtime, MCU-friendly),
and `<freetype>` (TTF rendering for MPUs).

Use `as_file="false"` to embed the font as a C array compiled into the firmware,
or `as_file="true"` to load it from the filesystem at runtime. Once registered, a
font is referenced by name, e.g. `style_text_font="title_large"`.

```xml
<!-- in globals.xml -->
<fonts>
  <bin name="title_large" src_path="fonts/Montserrat-Medium.ttf"
       size="32" bpp="4" as_file="false"/>
  <tiny_ttf name="body" src_path="fonts/Montserrat-Regular.ttf" size="18"/>
</fonts>
```

Docs: https://lvgl.io/docs/pro/syntax/fonts

## In this project

- `Montserrat-Medium.ttf`: SIL Open Font License 1.1, the face of LVGL's built-in fonts. Copied from LVGL Pro's `templates/basic`.
- `FontAwesome5.ttf`: Font Awesome Free, fonts under SIL Open Font License 1.1. Only the bolt (U+F0E7) is used. Copied from the same template.
- `Inter-Regular.ttf`, `Inter-SemiBold.ttf`: SIL Open Font License 1.1 (`Inter-OFL.txt`), by The Inter Project Authors. Used on the Settings screen in place of Apple's SF Pro, which may only be used on Apple products. Latin subset from fontsource.
