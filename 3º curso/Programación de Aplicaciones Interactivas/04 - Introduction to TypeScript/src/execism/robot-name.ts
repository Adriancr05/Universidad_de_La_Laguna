export class Robot {
  private robotName: string;
  private static usedNames: string[] = [];
  private readonly alphabet: string = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

  private generateNumber(min: number, max: number): number {
    return Math.floor(Math.random() * (max - min + 1)) + min;
  }

  private generateName(): string {
    const firstLetter: string = this.alphabet[this.generateNumber(0, 25)];
    const secondLetter: string = this.alphabet[this.generateNumber(0, 25)];
    const number: number = this.generateNumber(0, 999);
    let numberString: string = String(number);
    if (number < 100) numberString = '0' + numberString;
    if (number < 10) numberString = '0' + numberString;
    return firstLetter + secondLetter + numberString;
  }

  constructor() {
    do {
      this.robotName = this.generateName();
    } while (Robot.usedNames.includes(this.name))
    Robot.usedNames.push(this.name);
  }

  public get name(): string {
    return this.robotName;
  }

  public resetName(): void {
    do {
      this.robotName = this.generateName();
    } while (Robot.usedNames.includes(this.name))
    Robot.usedNames.push(this.name);
  }

  public static releaseNames(): void {
    Robot.usedNames = [];
  }
}
