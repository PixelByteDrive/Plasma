# ctru

Buttons, circle pad, touch screen and software drawing for the Nintendo 3DS, over devkitPro's libctru. Build with `blood build --target 3ds`. Tested in the Azahar emulator, not yet on a 3DS.

## Example

```blood
pub fn main() {
    provide { ctru.System } {
        let display = ctru.Display.open(.Bottom)
        let frame = ctru.Frame.new(.Bottom)
        while ctru.running() {
            let now = ctru.poll()
            if now.pressed.any(ctru.Keys.START) { break }
            if now.touch is .Some(at) { frame.fill_rect(at.x.to_i32(), at.y.to_i32(), 4, 4, ctru.Color.WHITE) }
            let _ = display.show(frame)
        }
    }
}
```

`paint/` is a complete program: `blood build --target 3ds ctru.paint.main -o paint.3dsx`.

## Limits

- One screen draws at a time, and the text console takes the other. `Display.open` clears the console, so print after it.
- Each `show` copies the whole frame and waits for the next screen refresh. There is no GPU drawing.
- A program without a `Display` shows its text by calling `std.sys.Stdio.open_console()`. One that fails keeps its message on screen until START.
