using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BankAccountApp
{
    internal abstract class Transaction
    {
        public abstract string addTransaction(BankAccount account, int amount, String record);
    }
}
