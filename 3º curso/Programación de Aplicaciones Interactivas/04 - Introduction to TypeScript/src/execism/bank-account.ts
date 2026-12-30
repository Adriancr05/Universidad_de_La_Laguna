//
// This is only a SKELETON file for the 'Bank Account' exercise. It's been provided as a
// convenience to get you started writing code faster.
//

export class ValueError extends Error {
  constructor() {
    super('Bank account error')
  }
}

export class BankAccount {
  private isOpen: boolean = false;

  constructor(private money: number = 0) {}

  open(): void {
    if (this.isOpen) throw new ValueError;
    this.money = 0;
    this.isOpen = true;
  }

  close(): void {
    if (!this.isOpen) throw new ValueError;
    this.isOpen = false;
  }

  deposit(amount: number): void {
    if (!this.isOpen) throw new ValueError;
    if (amount < 0) throw new ValueError;
    this.money += amount;
  }

  withdraw(amount: number): void {
    if (!this.isOpen) throw new ValueError;
    if (amount < 0) throw new ValueError;
    if (amount > this.money) throw new ValueError;
    this.money -= amount;
  }

  get balance(): unknown {
    if (!this.isOpen) throw new ValueError;
    return this.money;
  }
}
