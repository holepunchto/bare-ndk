import NDKObject = require('./object')

interface NDKFile extends NDKObject {
  getAbsolutePath(): string
}

declare class NDKFile {
  protected constructor()
}

export = NDKFile
