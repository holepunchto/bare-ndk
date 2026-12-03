import NDKConfiguration = require('./configuration')
import NDKDisplayMetrics = require('./display-metrics')
import NDKObject = require('./object')

/** The resources of the app, as an `android.content.res.Resources`. */
interface NDKResources extends NDKObject {
  getDisplayMetrics(): NDKDisplayMetrics

  getConfiguration(): NDKConfiguration
}

declare class NDKResources {
  protected constructor()
}

export = NDKResources
