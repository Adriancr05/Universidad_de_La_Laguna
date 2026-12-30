/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 7 2026
 * @desc President
 */

/** @desc Singleton class representing the UE's president. */
export class President {
  private static instance: President;
  private name: string;

  /** @desc Private constructor to prevent direct instantiation from outside the class. */
  private constructor() {
    this.name = 'Pedro Sánchez';
  }

  /**
  * @desc Global access point to the singleton instance. Implements Lazy Initialization.
  * @return The single instance of the President.
  */
  static getPresident(): President {
    if (!President.instance) {
      President.instance = new President();
    }
    return President.instance;
  }

  /** @desc Returns the president's name. */
  getName(): string {
    return this.name;
  }
}