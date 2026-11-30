# Programming II

| **Year**       | 3rd · Winter semester · 2025/2026 · Erasmus+ at UHK       |
| -------------- | --------------------------------------------------------- |
| **Credits**    | 6 ECTS · KIKM/APRO2                                       |
| **Department** | Department of Informatics and Quantitative Methods (KIKM) |

Course taken during my Erasmus+ exchange at the **University of Hradec Králové** (Czech Republic), taught entirely in English. It continues object-oriented programming with **graphical user interfaces** and the **event-driven** programming model, and introduces data persistence, generics and concurrency. The weekly labs were done in **C#** with **Windows Forms**: each week extended the applications of the previous one, and the final versions are the two projects below.

## Syllabus

| Topic | Content |
|-------|---------|
| 1. GUI principles | Inner classes. Principles of GUIs, layouts and event listeners. |
| 2. Basic components | Buttons, text fields, labels... |
| 3. XML processing | Parsers, SAX and DOM. |
| 4. Components with a model | Design and implementation of components backed by a data model. |
| 5. Input and output | Advanced techniques for data input and output. |
| 6. Database connectivity | Connecting applications to a database. |
| 7. CRUD | The **DAO** (Data Access Object) design pattern. |
| 8. Generics | Generic types and collections. |
| 9. Concurrency | Threads and synchronisation. |
| 10. Network programming | Principles of network applications. |
| 11. Web programming | Introduction to web applications on the server side. |

## Projects

Each project contains only the files needed to rebuild it: the solution (`.sln`), the project (`.csproj`), the source code and the form designer files (`.Designer.cs` and `.resx`).

### 🎨 ShapesApp

📁 [`ShapesApp/`](ShapesApp)

A small drawing application. The user picks a shape, a colour and a line thickness on the toolbar and draws it by **dragging the mouse** over the window:

- An abstract class `Shape` holds the position, size, colour and direction of movement. `Rectangle`, `Ellipse` and `Triangle` override `draw()` with **polymorphism**, and `ShapeList` draws them all.
- **Move** and **Animate**: the shapes move across the window and bounce off its edges. The animation uses a timer that moves them every 200 ms.
- **Save** and **Load**: the drawing is serialised to **JSON** with `System.Text.Json`. The type of each shape is stored as a discriminator (`[JsonDerivedType]`), and custom converters store colours as HTML codes.

### 🏦 BankApp

📁 [`BankApp/`](BankApp)

A bank account manager. The accounts are shown in a list bound to a `BindingList`, so the interface updates itself when they change:

- Create and delete accounts, and make **deposits**, **withdrawals** and **transfers**. To transfer, the user selects the source account, presses *Transfer* and then clicks the destination account.
- Every operation is recorded through a hierarchy of transactions: an abstract class `Transaction` with the subclasses `Deposit`, `Withdrawal` and `Transfer`. The record can be shown at any time.

## Build and run

Both projects target **.NET 9** and Windows Forms, so they need **Windows** and [Visual Studio](https://visualstudio.microsoft.com/) with the *.NET desktop development* workload. Open `ShapesApp/ShapesApp.sln` or `BankApp/BankApp.sln` and press **F5**, or build from the command line:

```bash
cd ShapesApp
dotnet run --project ShapesApp
```

**Technologies:** C# · .NET 9 · Windows Forms · System.Text.Json · Visual Studio
