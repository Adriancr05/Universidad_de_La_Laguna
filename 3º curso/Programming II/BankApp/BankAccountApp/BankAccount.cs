using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BankAccountApp
{
    internal class BankAccount(string bankAccountName = "", int initialBalance = 0)
    {
        public string name { get; set; } = bankAccountName;
        public int balance { get; private set; } = initialBalance;

        public int deposit(int amount)
        {
            balance += amount;
            return balance;
        }

        public int withdraw(int amount)
        {
            balance -= amount;
            return balance;
        }

        public int transfer(BankAccount account, int amount)
        {
            withdraw(amount);
            account.deposit(amount);
            return balance;
        }

        public override string ToString()
        {
            return $"{name}: {balance}€";
        }
    }
}
