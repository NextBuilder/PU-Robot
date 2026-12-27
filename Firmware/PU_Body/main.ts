const TX_PIN = SerialPin.P14
const RX_PIN = SerialPin.P15

const ACTIONS = [
    robotPu.Action.Greet,
    robotPu.Action.Rest,
    robotPu.Action.Explore,
    robotPu.Action.Jump,
    robotPu.Action.Dance,
    robotPu.Action.Kick
]

const DIRECTIONS = [
    robotPu.MoveDirection.Forward,
    robotPu.MoveDirection.Backward,
    robotPu.MoveDirection.SideLeft,
    robotPu.MoveDirection.SideRight,
    robotPu.MoveDirection.LeftTurn,
    robotPu.MoveDirection.RightTurn
]

const LIGHTS = [
    robotPu.LightSelection.All,
    robotPu.LightSelection.Light1,
    robotPu.LightSelection.Light2,
    robotPu.LightSelection.Light3,
    robotPu.LightSelection.Light4
]

const ICONS = [
    IconNames.Heart,
    IconNames.Happy,
    IconNames.Sad,
    IconNames.Surprised,
    IconNames.Asleep,
    IconNames.Confused,
    IconNames.Angry,
    IconNames.Yes,
    IconNames.SmallHeart,
    IconNames.Silly
]

let walking = false
let headOn = false
let tYaw = 90
let tPitch = 90
let tStep = 3
let curYaw = 90
let curPitch = 90
let rx = ""
let outbox: string[] = []
let dist = 0
let misses = 0

function clamp(v: number, lo: number, hi: number): number {
    return Math.max(lo, Math.min(hi, v))
}

function num(parts: string[], i: number, fallback: number): number {
    if (i >= parts.length) return fallback
    const v = parseInt(parts[i])
    return isNaN(v) ? fallback : v
}

function send(line: string) {
    if (outbox.length < 12) outbox.push(line)
}

function toward(cur: number, target: number, step: number): number {
    if (Math.abs(target - cur) <= step) return target
    return cur + (target > cur ? step : -step)
}

function headFree() {
    headOn = false
    curYaw = 90
    curPitch = 90
}

function measure() {
    pins.digitalWritePin(DigitalPin.P2, 0)
    control.waitMicros(5)
    pins.digitalWritePin(DigitalPin.P2, 1)
    control.waitMicros(10)
    pins.digitalWritePin(DigitalPin.P2, 0)
    const us = pins.pulseIn(DigitalPin.P8, PulseValue.High, 12000)
    if (us > 0) {
        dist = Math.round(us * 0.01718)
        misses = 0
    } else if (++misses >= 3) {
        dist = 0
    }
}

function handle(line: string) {
    const p = line.split(",")
    const c = p[0]
    if (c == "A") {
        const a = clamp(num(p, 1, 1), 0, ACTIONS.length - 1)
        headFree()
        robotPu.executeAction(ACTIONS[a])
    } else if (c == "X") {
        headFree()
        robotPu.exitLoop()
    } else if (c == "W") {
        if (walking) return
        const d = DIRECTIONS[clamp(num(p, 1, 0), 0, DIRECTIONS.length - 1)]
        const steps = clamp(num(p, 2, 2), 1, 10)
        const speed = clamp(num(p, 3, 5), 1, 10)
        walking = true
        headFree()
        control.inBackground(function () {
            robotPu.setWalkSpeed(d, steps, speed)
            robotPu.executeAction(robotPu.Action.Rest)
            walking = false
            send("D,WALK")
        })
    } else if (c == "H") {
        tYaw = clamp(num(p, 1, 90), 55, 125)
        tPitch = clamp(num(p, 2, 90), 60, 120)
        tStep = clamp(num(p, 3, 3), 1, 10)
        headOn = true
    } else if (c == "E") {
        robotPu.setLeftEyeBrightness(clamp(num(p, 1, 100), 0, 100))
        robotPu.setRightEyeBrightness(clamp(num(p, 2, 100), 0, 100))
    } else if (c == "L") {
        const i = clamp(num(p, 1, 0), 0, LIGHTS.length - 1)
        robotPu.setAmbienceLight(LIGHTS[i], clamp(num(p, 2, 0), 0, 255), clamp(num(p, 3, 0), 0, 255), clamp(num(p, 4, 0), 0, 255))
    } else if (c == "I") {
        const n = num(p, 1, -1)
        if (n < 0 || n >= ICONS.length) basic.clearScreen()
        else basic.showIcon(ICONS[n], 0)
    } else if (c == "P") {
        send("K")
    }
}

serial.redirect(TX_PIN, RX_PIN, BaudRate.BaudRate115200)
serial.setRxBufferSize(250)
serial.setTxBufferSize(128)
robotPu.setWalkSpeedRange(2, 2)
robotPu.executeAction(robotPu.Action.Rest)
basic.showIcon(IconNames.Happy)

input.onButtonPressed(Button.A, function () { send("B,A") })
input.onButtonPressed(Button.B, function () { send("B,B") })
input.onButtonPressed(Button.AB, function () { send("B,AB") })
input.onLogoEvent(TouchButtonEvent.Pressed, function () { send("B,LOGO") })
input.onLogoEvent(TouchButtonEvent.LongPressed, function () { send("B,LOGOL") })
input.onGesture(Gesture.Shake, function () { send("B,SHAKE") })

control.inBackground(function () {
    while (true) {
        rx += serial.readString()
        let i = rx.indexOf("\n")
        while (i >= 0) {
            const line = rx.substr(0, i).trim()
            rx = rx.substr(i + 1)
            if (line.length > 0) handle(line)
            i = rx.indexOf("\n")
        }
        if (rx.length > 120) rx = ""
        while (outbox.length > 0) serial.writeLine(outbox.shift())
        basic.pause(10)
    }
})

control.inBackground(function () {
    while (true) {
        if (headOn && !walking) {
            if (curYaw != tYaw) {
                curYaw = toward(curYaw, tYaw, tStep)
                robotPu.setServoAngle(robotPu.ServoJoint.HeadOffset, curYaw)
            }
            if (curPitch != tPitch) {
                curPitch = toward(curPitch, tPitch, tStep)
                robotPu.setServoAngle(robotPu.ServoJoint.HeadPitch, curPitch)
            }
        }
        basic.pause(50)
    }
})

send("R")

basic.forever(function () {
    measure()
    const r = Math.round(robotPu.bodyRoll())
    const pt = Math.round(robotPu.bodyPitch())
    const s = input.soundLevel()
    const t = Math.round(robotPu.musicTempo())
    if (outbox.length < 4) send("T," + dist + "," + r + "," + pt + "," + s + "," + t + "," + (walking ? 1 : 0))
    basic.pause(200)
})
