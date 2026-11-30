using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BankAccountApp
{
    internal class Withdrawal : Transaction
    {
        public override string addTransaction(BankAccount account, int amount, string record)
        {
            string transaction = $"Withdrawal - {account.name} has made a withdrawal of {amount}€.\n";
            return record + transaction;
        }
    }
}
