import NDKObject = require('./object')

/** A path to a file or directory, as a `java.io.File`. */
interface NDKFile extends NDKObject {
  getAbsolutePath(): string
}

declare class NDKFile {
  protected constructor()
}

export = NDKFile
