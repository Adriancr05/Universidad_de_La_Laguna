using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BankAccountApp
{
    internal class Deposit : Transaction
    {
        public override string addTransaction(BankAccount account, int amount, string record)
        {
            string transaction = $"Deposit - {account.name} has made a deposit of {amount}€.\n";
            return record + transaction;
        }
    }
}
