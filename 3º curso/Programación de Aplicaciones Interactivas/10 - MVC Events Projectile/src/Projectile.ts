/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Programación de Aplicaciones Interactivas
 *
 * @author Adrián Castro Rodríguez
 * @since Apr 14 2026
 * @desc Projectile
 */

export type Point2D = { x: number; y: number };

/** @classdesc Represents a projectile launched */
export class Projectile {
  private static readonly GRAVITY = 9.81;

  private readonly path: Point2D[] = [];
  private readonly velocity: Point2D;

  private time: number = 0;
  private position: Point2D;
  private maxHeight: number;
  private finished: boolean = false;

  /**
   * @desc Creates a projectile
   * @param initialHeight Initial height in metres (y₀ ≥ 0)
   * @param initialSpeed Launch speed in m/s (v₀ > 0)
   * @param angleDegrees Launch angle in degrees above horizontal (0–90)
   */
  constructor(
    private readonly initialHeight: number,
    initialSpeed: number,
    angleDegrees: number
  ) {
    const rad = (angleDegrees * Math.PI) / 180;
    const velocityX = initialSpeed * Math.cos(rad);
    const velocityY = initialSpeed * Math.sin(rad);
    this.velocity = { x: velocityX, y: velocityY };
    this.position = { x: 0, y: initialHeight };
    this.maxHeight = initialHeight;
    this.path.push({ ...this.position });
  }

  /** @desc Current position in metres */
  getPosition(): Point2D { return { ...this.position }; }
  /** @desc Elapsed time in seconds */
  getTime(): number { return this.time; }
  /** @desc Horizontal distance travelled in metres */
  getRange(): number { return this.position.x; }
  /** @desc Maximum height reached in metres */
  getMaxHeight(): number { return this.maxHeight; }
  /** @desc Whether the projectile has hit the ground */
  isFinished(): boolean { return this.finished; }
  /** @desc Full path array in metres */
  getPath(): Point2D[] { return this.path; }

  /** @desc Theoretical max range for auto-scaling */
  getTheoreticalRange(): number {
    const discriminant = this.velocity.y * this.velocity.y + 2 * Projectile.GRAVITY * this.initialHeight;
    return (this.velocity.x / Projectile.GRAVITY) * (this.velocity.y + Math.sqrt(discriminant));
  }

  /** @desc Theoretical max heigh */
  getTheoreticalMaxHeight(): number {
    return this.initialHeight + (this.velocity.y * this.velocity.y) / (2 * Projectile.GRAVITY);
  }

  /**
   * @desc Update the projectile position
   * @param deltaSec elapsed time in seconds
   * @returns true while the projectile is still in the air
   */
  update(deltaSec: number): boolean {
    if (this.finished) return false;
    this.time += deltaSec;
    const newX = this.velocity.x * this.time;
    const newY = this.initialHeight + this.velocity.y * this.time -
                 0.5 * Projectile.GRAVITY * this.time * this.time;
    if (newY <= 0) {
      const prevT = this.time - deltaSec;
      const prevY = this.initialHeight + this.velocity.y * prevT -
                    0.5 * Projectile.GRAVITY * prevT * prevT;
      const fraction = prevY / (prevY - newY);
      const landX = this.velocity.x * (prevT + fraction * deltaSec);
      this.position = { x: landX, y: 0 };
      this.path.push({ ...this.position });
      this.finished = true;
      return false;
    }
    this.position = { x: newX, y: newY };
    if (newY > this.maxHeight) this.maxHeight = newY;
    this.path.push({ ...this.position });
    return true;
  }
}
