using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace BankAccountApp
{
    internal class BankAccountList
    {
        private BindingList<BankAccount> bankAccounts = [];

        public void add(BankAccount account)
        {
            bankAccounts.Add(account);
        }

        public void remove(BankAccount account)
        {
            bankAccounts.Remove(account);
        }

        public BindingList<BankAccount> getDataSource() => bankAccounts;

        public BankAccount getAccount(int index) => bankAccounts[index]; 
    }
}
