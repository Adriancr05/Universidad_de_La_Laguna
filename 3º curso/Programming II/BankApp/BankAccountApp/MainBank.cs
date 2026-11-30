using System;

namespace BankAccountApp
{
    public partial class MainBank : Form
    {
        private BankAccountList bankAccountList = new();
        private BankAccount account;
        private string record = "";

        public MainBank()
        {
            InitializeComponent();
            lsbAccounts.DataSource = bankAccountList.getDataSource();
            bankAccountList.add(new BankAccount("Adrián", 33));
            bankAccountList.add(new BankAccount("Román", 14));
        }

        private void lsbAccounts_SelectedIndexChanged(object sender, EventArgs e)
        {
            int index = lsbAccounts.SelectedIndex;
            if (index > -1)
            {
                account = bankAccountList.getAccount(index);
                lblAccountName.Text = account.name;
            }
        }

        private void btnRemoveAccount_Click(object sender, EventArgs e)
        {
            bankAccountList.remove(bankAccountList.getAccount(lsbAccounts.SelectedIndex));
        }

        private void btnAddAccount_Click(object sender, EventArgs e)
        {
            string name = Microsoft.VisualBasic.Interaction.InputBox("Enter account holder name:", "Add New Account", "");
            bankAccountList.add(new BankAccount(name, 0));
            lsbAccounts.DataSource = bankAccountList.getDataSource();
        }

        private void btnDeposit_Click(object sender, EventArgs e)
        {
            int amount = Convert.ToInt32(nudAmount.Value);
            account?.deposit(amount);
            bankAccountList.getDataSource().ResetItem(lsbAccounts.SelectedIndex);
            Deposit deposit = new Deposit();
            record = deposit.addTransaction(account, amount, record);
        }

        private void btnWithdraw_Click(object sender, EventArgs e)
        {
            int amount = Convert.ToInt32(nudAmount.Value);
            account?.withdraw(amount);
            bankAccountList.getDataSource().ResetItem(lsbAccounts.SelectedIndex);
            Withdrawal withdrawal = new Withdrawal();
            record = withdrawal.addTransaction(account, amount, record);
        }

        private void btnTransfer_Click(object sender, EventArgs e)
        {
            if (account == null) return;
            BankAccount sourceAccount = account;
            int amount = Convert.ToInt32(nudAmount.Value);
            lsbAccounts.SelectedIndexChanged += TransferToDestination;
            void TransferToDestination(object s, EventArgs args)
            {
                lsbAccounts.SelectedIndexChanged -= TransferToDestination;
                if (lsbAccounts.SelectedIndex > -1)
                {
                    BankAccount destinationAccount = account;
                    sourceAccount.transfer(destinationAccount, amount);
                    bankAccountList.getDataSource().ResetBindings();
                    Transfer transfer = new Transfer(destinationAccount);
                    record = transfer.addTransaction(account, amount, record);
                }
            }
        }

        private void btnPrintRecord_Click(object sender, EventArgs e)
        {
            MessageBox.Show(record, "Record");
        }
    }
}
