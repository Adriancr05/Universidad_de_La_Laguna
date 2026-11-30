export class InvalidInputError extends Error {
  constructor(message: string) {
    super();
    this.message = message || 'Invalid Input';
  }
}

type Direction = 'north' | 'east' | 'south' | 'west';
type Coordinates = [number, number];

export class Robot {
  private robotBearing: Direction = 'north';
  private robotCoordinates: Coordinates = [0, 0];

  get bearing(): Direction {
    return this.robotBearing;
  }

  get coordinates(): Coordinates {
    return this.robotCoordinates;
  }

  place({ x, y, direction}: { x: number; y: number; direction: string }): void {
    let robotDirection: Direction;
    switch (direction) {
      case 'north': robotDirection = 'north'; break;
      case 'east': robotDirection = 'east'; break;
      case 'south': robotDirection = 'south'; break;
      case 'west': robotDirection = 'west'; break;
      default: throw new InvalidInputError('invalid robot bearing');
    }
    this.robotBearing = robotDirection;
    this.robotCoordinates = [x, y];
  }

  evaluate(instructions: string): void {
    for (let instruction of instructions) {
      switch(instruction) {
        case 'R':
          switch (this.robotBearing) {
            case 'north': this.robotBearing = 'east'; break;
            case 'east': this.robotBearing = 'south'; break;
            case 'south': this.robotBearing = 'west'; break;
            default: this.robotBearing = 'north';
          }
          break;
        case 'L':
          switch (this.robotBearing) {
            case 'north': this.robotBearing = 'west'; break;
            case 'east': this.robotBearing = 'north'; break;
            case 'south': this.robotBearing = 'east'; break;
            default: this.robotBearing = 'south';
          }
          break;
        case 'A':
          switch (this.robotBearing) {
            case 'north': this.coordinates[1]++; break;
            case 'east': this.coordinates[0]++; break;
            case 'south': this.coordinates[1]--; break;
            default: this.coordinates[0]--;
          }
          break;
        default: throw new InvalidInputError('invalid robot instruction');
      }
    }
  }
}
