# Introduction to Object Modelling

| **Year**       | 3rd · Winter semester · 2025/2026 · Erasmus+ at UHK |
| -------------- | --------------------------------------------------- |
| **Credits**    | 5 ECTS · KIT/AUOMO                                  |
| **Department** | Department of Information Technologies (KIT)        |

Course taken during my Erasmus+ exchange at the **University of Hradec Králové** (Czech Republic), taught entirely in English. It introduces the **object-oriented way of thinking** and the pre-implementation phases of the software development life cycle: identifying classes in a problem domain and modelling the requirements, structure and behaviour of a system with **UML** in **Enterprise Architect**.

## Syllabus

| Lectures | Seminars |
|----------|----------|
| Modelling. Objects, classes and relationships | Introduction to the tools |
| Requirements modelling | Modelling common situations |
| **Use case** modelling (internal and external model) | Identifying user goals. Use cases and scenarios |
| Structure modelling: the **class model** | **Analytical class model** |
| Levels of class modelling (presentation, application and data classes) | **Design class model**. Packages and presentation logic |
| Behaviour modelling: the dynamics of the system | |
| Object interaction modelling: **sequence diagrams** | Analysis and design sequence diagrams |
| Software development life cycle. Estimation in software projects | Document and source code generation |

## Project: BookBase

📁 [`BookBase/`](BookBase) · 📄 [Requirements](BookBase/Project%20Requirements.pdf)

Object model of **BookBase**, a simple library management system with two kinds of users: **librarians**, who manage the catalogue and the members, and **members**, who borrow and return books. The system supports twenty operations, such as adding, editing, searching and sorting books, borrowing and returning them, viewing overdue loans, sending reminders, generating reports and backing up the database.

The model is in [`BookBase.qea`](BookBase/BookBase.qea), an Enterprise Architect repository, and is organised as the assignment requires:

- **Analytical class model**: the domain classes `Book`, `Member`, `Loan`, `Librarian`, `Administrator` and `LoanManager`, with the operations of the application logic and the roles and multiplicities of their relationships.
- **Design class model**: the analytical model refined with **typed attributes** and **operation signatures**. The associations are refined into **aggregations** with collections (`List<Book>`, `List<Loan>`, `List<Member>`).
- **Helper classes**: `Name` and `Date`, which replace plain strings and integers for the names of people and authors and for the loan dates (borrow, due and return).

| Class | Responsibility |
|-------|----------------|
| `Book` | Catalogue data (ISBN, author, genre, year) and availability. |
| `Member` | Personal and login data, and their loans. |
| `Loan` | Links a book with a member, with its dates. Knows whether it is overdue. |
| `Librarian` | Adds, edits, deletes, searches and sorts books. |
| `LoanManager` | Borrowing, returns, reminders and lists of borrowed and overdue books. |
| `Administrator` | Member management, reports, dashboard, export, backup and restore. |

The repository opens with [Sparx Enterprise Architect](https://sparxsystems.com/).

**Technologies:** UML · Enterprise Architect
