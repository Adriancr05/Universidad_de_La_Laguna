using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BankAccountApp
{
    internal class Transfer(BankAccount destinationAccount) : Transaction
    {
        public override string addTransaction(BankAccount account, int amount, string record)
        {
            string transaction = $"Transfer - {account.name} has transferred {amount}€ to {destinationAccount.name}.\n";
            return record + transaction;
        }
    }
}
