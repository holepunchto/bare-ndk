import NDKObject = require('./object')
import NDKFile = require('./file')

interface NDKContext<M extends Record<keyof M, unknown[]> = {}> extends NDKObject<M> {
  getFilesDir(): NDKFile
}

declare class NDKContext<M extends Record<keyof M, unknown[]> = {}> {
  protected constructor()
}

export = NDKContext
