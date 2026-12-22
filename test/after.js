const identifier = 'to.holepunch.bare.native.test'

// The run force-stops the app, so the runtime is never torn down under test.
// This launches the app again, closes it as a user would and fails unless the
// process exited by itself.
module.exports = async function after({ device, app }) {
  const process = await device.launch(app)

  await new Promise((resolve) => {
    process.on('stdout', (line) => {
      if (/^1\.\.\d+/.test(line)) resolve()
    })
  })

  const pid = (await device.shell('pidof', [identifier])).trim()

  await device.shell('input', ['keyevent', 'KEYCODE_BACK'])

  await process.exited

  const reason = await exit(device, pid)

  if (reason !== 'EXIT_SELF') throw new Error(`The app did not tear down cleanly: ${reason}`)
}

// Android records how a process ended a moment after it is gone, and a crash
// takes longer than a clean exit.
async function exit(device, pid) {
  const entry = new RegExp(`\\bpid=${pid}\\b[^]*?reason=\\d+ \\((.+)\\) subreason=`)

  for (let i = 0; i < 40; i++) {
    const info = await device.shell('dumpsys', ['activity', 'exit-info', identifier])

    const match = entry.exec(info)

    if (match) return match[1]

    await new Promise((resolve) => setTimeout(resolve, 500))
  }

  throw new Error(`Android did not record how process ${pid} ended`)
}
